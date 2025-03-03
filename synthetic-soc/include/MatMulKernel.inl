#include <algorithm>

template <typename TAElem, typename TBElem, typename TCElem>
MatMulKernel<TAElem, TBElem, TCElem>::MatMulKernel(const MatMulKernelBase::addr_t& _addr,
                                                   const MatMulShape&              _problem_shape,
                                                   const MatMulShape&              _tile_shape,
                                                   const MatMulShape&              _subtile_shape)
    : mat_a_addr_(_addr),
      mat_b_addr_(sizeof(TAElem) * (_problem_shape.m_ * _problem_shape.k_)),
      mat_c_addr_(sizeof(TAElem) * (_problem_shape.m_ * _problem_shape.k_) +
                  sizeof(TBElem) * (_problem_shape.k_ * _problem_shape.n_)),
      problem_shape_(_problem_shape),
      tile_shape_(_tile_shape),
      subtile_shape_(_subtile_shape) {}

template <typename TAElem, typename TBElem, typename TCElem>
MatMulKernel<TAElem, TBElem, TCElem>::MatMulKernel(const MatMulKernelBase::addr_t& _mat_a_addr,
                                                   const MatMulKernelBase::addr_t& _mat_b_addr,
                                                   const MatMulKernelBase::addr_t& _mat_c_addr,
                                                   const MatMulShape&              _problem_shape,
                                                   const MatMulShape&              _tile_shape,
                                                   const MatMulShape&              _subtile_shape)
    : mat_a_addr_(_mat_a_addr),
      mat_b_addr_(_mat_b_addr),
      mat_c_addr_(_mat_c_addr),
      problem_shape_(_problem_shape),
      tile_shape_(_tile_shape),
      subtile_shape_(_subtile_shape) {}

template <typename TAElem, typename TBElem, typename TCElem>
std::queue<std::shared_ptr<MatMulKernelLaunchInfo>> MatMulKernel<TAElem, TBElem, TCElem>::getLaunchInfos(
    size_t _tile_m_dim, size_t _tile_n_dim) const {
	auto ceil_divide = [](const size_t& _a, const size_t& _b) -> size_t { return (_a + _b - 1) / _b; };

	std::queue<std::shared_ptr<MatMulKernelLaunchInfo>> info_queue;

	size_t n_m_subtiles = ceil_divide(this->problem_shape_.m_, this->tile_shape_.m_);
	size_t n_n_subtiles = ceil_divide(this->problem_shape_.n_, this->tile_shape_.n_);
	size_t n_k_subtiles = ceil_divide(this->problem_shape_.k_, this->tile_shape_.k_);

	for (size_t m_idx = 0; m_idx < n_m_subtiles; ++m_idx) {
		for (size_t n_idx = 0; n_idx < n_n_subtiles; ++n_idx) {
			auto launch_info     = std::make_shared<MatMulKernelLaunchInfo>();
			launch_info->kernel_ = this;

			for (size_t k_idx = 0; k_idx < n_k_subtiles; ++k_idx) {
				launch_info->tile_idx_queue_.emplace(m_idx, n_idx, k_idx);
			}

			info_queue.push(launch_info);
		}
	}

	return info_queue;
}

template <typename TAElem, typename TBElem, typename TCElem>
void MatMulKernel<TAElem, TBElem, TCElem>::getSubTileIndices(const MatMulShape&       _tile_idx,
                                                             std::queue<MatMulShape>& _queue) const {
	auto ceil_divide = [](const size_t& _a, const size_t& _b) -> size_t { return (_a + _b - 1) / _b; };

	auto get_subtiles = [ceil_divide](const size_t& _problem_dim, const size_t& _tile_dim, const size_t& _subtile_dim,
	                                  const size_t& _tile_idx) {
		if (_tile_idx == ceil_divide(_problem_dim, _tile_dim) - 1) {
			return ceil_divide(_problem_dim - _tile_dim * _tile_idx, _subtile_dim);
		} else {
			return ceil_divide(_tile_dim, _subtile_dim);
		}
	};

	size_t n_m_subtiles =
	    get_subtiles(this->problem_shape_.m_, this->tile_shape_.m_, this->subtile_shape_.m_, _tile_idx.m_);
	size_t n_n_subtiles =
	    get_subtiles(this->problem_shape_.n_, this->tile_shape_.n_, this->subtile_shape_.n_, _tile_idx.n_);
	size_t n_k_subtiles =
	    get_subtiles(this->problem_shape_.k_, this->tile_shape_.k_, this->subtile_shape_.k_, _tile_idx.k_);

	for (size_t m_idx = 0; m_idx < n_m_subtiles; ++m_idx) {
		for (size_t n_idx = 0; n_idx < n_n_subtiles; ++n_idx) {
			for (size_t k_idx = 0; k_idx < n_k_subtiles; ++k_idx) { _queue.emplace(m_idx, n_idx, k_idx); }
		}
	}
}

template <typename TAElem, typename TBElem, typename TCElem>
void MatMulKernel<TAElem, TBElem, TCElem>::loadInputTensors(const MatMulShape&         _tile_idx,
                                                            size_t                     _gmem_line_size,
                                                            uint8_t*                   _local_mem,
                                                            size_t                     _local_mem_size,
                                                            std::queue<MemReqPacket*>& _pkt_queue) const {}

template <typename TAElem, typename TBElem, typename TCElem>
void MatMulKernel<TAElem, TBElem, TCElem>::storeOutputTensors(const MatMulShape&         _tile_idx,
                                                              size_t                     _gmem_line_size,
                                                              uint8_t*                   _local_mem,
                                                              std::queue<MemReqPacket*>& _pkt_queue) const {}

template <typename TAElem, typename TBElem, typename TCElem>
void MatMulKernel<TAElem, TBElem, TCElem>::execSubTile(const MatMulShape& _tile_idx,
                                                       const MatMulShape& _subtile_idx,
                                                       uint8_t*           _local_mem) const {
	size_t m_dim_begin = this->subtile_shape_.m_ * _subtile_idx.m_;
	size_t m_dim_end   = std::min(m_dim_begin + this->subtile_shape_.m_, this->tile_shape_.m_);
	size_t n_dim_begin = this->subtile_shape_.n_ * _subtile_idx.n_;
	size_t n_dim_end   = std::min(n_dim_begin + this->subtile_shape_.n_, this->tile_shape_.n_);
	size_t k_dim_begin = this->subtile_shape_.k_ * _subtile_idx.k_;
	size_t k_dim_end   = std::min(k_dim_begin + this->subtile_shape_.k_, this->tile_shape_.k_);

	TAElem* mat_a = reinterpret_cast<TAElem*>(_local_mem);
	TBElem* mat_b = reinterpret_cast<TBElem*>(mat_a + this->tile_shape_.m_ * this->tile_shape_.k_);
	TCElem* mat_c = reinterpret_cast<TCElem*>(mat_b + this->tile_shape_.k_ * this->tile_shape_.n_);

	for (size_t m = m_dim_begin; m < m_dim_end; ++m) {
		for (size_t n = n_dim_begin; n < n_dim_end; ++n) {
			for (size_t k = k_dim_begin; k < k_dim_end; ++k) {
				mat_c[m * this->tile_shape_.n_ + n] +=
				    mat_a[m * this->tile_shape_.k_ + k] * mat_b[k * this->tile_shape_.n_ + n];
			}
		}
	}
}
