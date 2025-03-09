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
void MatMulKernel<TAElem, TBElem, TCElem>::initGlobalMem(std::shared_ptr<uint8_t[]> _mem) const {
	unsigned int r_seed = time(0);

	TAElem* mat_a = reinterpret_cast<TAElem*>(_mem.get() + this->mat_a_addr_);
	TBElem* mat_b = reinterpret_cast<TBElem*>(_mem.get() + this->mat_b_addr_);
	TCElem* mat_c = reinterpret_cast<TCElem*>(_mem.get() + this->mat_c_addr_);

	// Initialize Matrix A
	for (size_t idx = 0; idx < this->problem_shape_.m_ * this->problem_shape_.k_; ++idx) {
		mat_a[idx] = rand_r(&r_seed);
	}

	// Initialize Matrix B
	for (size_t idx = 0; idx < this->problem_shape_.k_ * this->problem_shape_.n_; ++idx) {
		mat_b[idx] = rand_r(&r_seed);
	}

	// Reset Matrix C
	for (size_t idx = 0; idx < this->problem_shape_.m_ * this->problem_shape_.n_; ++idx) { mat_c[idx] = 0; }
}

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

	size_t num_m_subtiles =
	    get_subtiles(this->problem_shape_.m_, this->tile_shape_.m_, this->subtile_shape_.m_, _tile_idx.m_);
	size_t num_n_subtiles =
	    get_subtiles(this->problem_shape_.n_, this->tile_shape_.n_, this->subtile_shape_.n_, _tile_idx.n_);
	size_t num_k_subtiles =
	    get_subtiles(this->problem_shape_.k_, this->tile_shape_.k_, this->subtile_shape_.k_, _tile_idx.k_);

	for (size_t m_idx = 0; m_idx < num_m_subtiles; ++m_idx) {
		for (size_t n_idx = 0; n_idx < num_n_subtiles; ++n_idx) {
			for (size_t k_idx = 0; k_idx < num_k_subtiles; ++k_idx) { _queue.emplace(m_idx, n_idx, k_idx); }
		}
	}
}

template <typename TAElem, typename TBElem, typename TCElem>
void MatMulKernel<TAElem, TBElem, TCElem>::loadInputTensors(const MatMulShape&         _tile_idx,
                                                            size_t                     _gmem_line_size,
                                                            uint8_t*                   _local_mem,
                                                            const std::string&         _master_name,
                                                            std::queue<MemReqPacket*>& _pkt_queue) const {
	TAElem* local_tile_a = reinterpret_cast<TAElem*>(_local_mem);
	TBElem* local_tile_b = reinterpret_cast<TBElem*>(local_tile_a + this->tile_shape_.m_ * this->tile_shape_.k_);
	TCElem* local_tile_c = reinterpret_cast<TCElem*>(local_tile_b + this->tile_shape_.k_ * this->tile_shape_.n_);

	MatMulKernel::genTensorMemReq(/* addr */ this->mat_a_addr_,
	                              /* elem_size */ sizeof(TAElem),
	                              /* tile_h_idx */ _tile_idx.m_,
	                              /* tile_w_idx */ _tile_idx.k_,
	                              /* tile_h_size */ this->tile_shape_.m_,
	                              /* tile_w_size */ this->tile_shape_.k_,
	                              /* tensor_h_size */ this->problem_shape_.m_,
	                              /* tensor_w_size */ this->problem_shape_.k_,
	                              /* local_tile_mem */ reinterpret_cast<uint8_t*>(local_tile_a),
	                              /* gmem_line_size */ _gmem_line_size,
	                              /* gmem_op */ MemReqPacket::Mode::READ,
	                              /* master_name */ _master_name,
	                              /* pkt_queue */ _pkt_queue);

	MatMulKernel::genTensorMemReq(/* addr */ this->mat_b_addr_,
	                              /* elem_size */ sizeof(TBElem),
	                              /* tile_h_idx */ _tile_idx.k_,
	                              /* tile_w_idx */ _tile_idx.n_,
	                              /* tile_h_size */ this->tile_shape_.k_,
	                              /* tile_w_size */ this->tile_shape_.n_,
	                              /* tensor_h_size */ this->problem_shape_.k_,
	                              /* tensor_w_size */ this->problem_shape_.n_,
	                              /* local_tile_mem */ reinterpret_cast<uint8_t*>(local_tile_b),
	                              /* gmem_line_size */ _gmem_line_size,
	                              /* gmem_op */ MemReqPacket::Mode::READ,
	                              /* master_name */ _master_name,
	                              /* pkt_queue */ _pkt_queue);

	MatMulKernel::genTensorMemReq(/* addr */ this->mat_c_addr_,
	                              /* elem_size */ sizeof(TCElem),
	                              /* tile_h_idx */ _tile_idx.m_,
	                              /* tile_w_idx */ _tile_idx.n_,
	                              /* tile_h_size */ this->tile_shape_.m_,
	                              /* tile_w_size */ this->tile_shape_.n_,
	                              /* tensor_h_size */ this->problem_shape_.m_,
	                              /* tensor_w_size */ this->problem_shape_.n_,
	                              /* local_tile_mem */ reinterpret_cast<uint8_t*>(local_tile_c),
	                              /* gmem_line_size */ _gmem_line_size,
	                              /* gmem_op */ MemReqPacket::Mode::READ,
	                              /* master_name */ _master_name,
	                              /* pkt_queue */ _pkt_queue);
}

template <typename TAElem, typename TBElem, typename TCElem>
void MatMulKernel<TAElem, TBElem, TCElem>::storeOutputTensors(const MatMulShape&         _tile_idx,
                                                              size_t                     _gmem_line_size,
                                                              uint8_t*                   _local_mem,
                                                              const std::string&         _master_name,
                                                              std::queue<MemReqPacket*>& _pkt_queue) const {
	TAElem* local_tile_a = reinterpret_cast<TAElem*>(_local_mem);
	TBElem* local_tile_b = reinterpret_cast<TBElem*>(local_tile_a + this->tile_shape_.m_ * this->tile_shape_.k_);
	TCElem* local_tile_c = reinterpret_cast<TCElem*>(local_tile_b + this->tile_shape_.k_ * this->tile_shape_.n_);

	MatMulKernel::genTensorMemReq(/* addr */ this->mat_c_addr_,
	                              /* elem_size */ sizeof(TCElem),
	                              /* tile_h_idx */ _tile_idx.m_,
	                              /* tile_w_idx */ _tile_idx.n_,
	                              /* tile_h_size */ this->tile_shape_.m_,
	                              /* tile_w_size */ this->tile_shape_.n_,
	                              /* tensor_h_size */ this->problem_shape_.m_,
	                              /* tensor_w_size */ this->problem_shape_.n_,
	                              /* local_tile_mem */ reinterpret_cast<uint8_t*>(local_tile_c),
	                              /* gmem_line_size */ _gmem_line_size,
	                              /* gmem_op */ MemReqPacket::Mode::WRITE,
	                              /* master_name */ _master_name,
	                              /* pkt_queue */ _pkt_queue);
}

template <typename TAElem, typename TBElem, typename TCElem>
void MatMulKernel<TAElem, TBElem, TCElem>::execSubTile(const MatMulShape& _subtile_idx, uint8_t* _local_mem) const {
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
				    (TCElem)(mat_a[m * this->tile_shape_.k_ + k]) * mat_b[k * this->tile_shape_.n_ + n];
			}
		}
	}
}

template <typename TAElem, typename TBElem, typename TCElem>
bool MatMulKernel<TAElem, TBElem, TCElem>::verifyResult(std::shared_ptr<uint8_t[]> _gmem) const {
	TAElem* mat_a     = reinterpret_cast<TAElem*>(_gmem.get() + this->mat_a_addr_);
	TBElem* mat_b     = reinterpret_cast<TBElem*>(_gmem.get() + this->mat_b_addr_);
	TCElem* mat_c     = reinterpret_cast<TCElem*>(_gmem.get() + this->mat_c_addr_);
	TCElem* mat_c_tmp = new TCElem[this->problem_shape_.m_ * this->problem_shape_.n_];

	for (size_t idx = 0; idx < this->problem_shape_.m_ * this->problem_shape_.n_; ++idx) { mat_c_tmp[idx] = 0; }

	for (size_t m = 0; m < this->problem_shape_.m_; ++m) {
		for (size_t n = 0; n < this->problem_shape_.n_; ++n) {
			for (size_t k = 0; k < this->problem_shape_.k_; ++k) {
				mat_c_tmp[m * this->problem_shape_.n_ + n] +=
				    (TCElem)mat_a[m * this->problem_shape_.k_ + k] * mat_b[k * this->problem_shape_.n_ + n];
			}
		}
	}

	for (size_t idx = 0; idx < this->problem_shape_.m_ * this->problem_shape_.n_; ++idx) {
		if (mat_c_tmp[idx] != mat_c[idx]) return false;
	}

	return true;
}

template <typename TAElem, typename TBElem, typename TCElem>
size_t MatMulKernel<TAElem, TBElem, TCElem>::getGlobalMemSize() const {
	return sizeof(TAElem) * this->problem_shape_.m_ * this->problem_shape_.k_ +  // Tensor A
	       sizeof(TBElem) * this->problem_shape_.k_ * this->problem_shape_.n_ +  // Tensor B
	       sizeof(TCElem) * this->problem_shape_.m_ * this->problem_shape_.n_;   // Tensor C
}

template <typename TAElem, typename TBElem, typename TCElem>
size_t MatMulKernel<TAElem, TBElem, TCElem>::getTileMemSize() const {
	return sizeof(TAElem) * this->tile_shape_.m_ * this->tile_shape_.k_ +  // Tensor A
	       sizeof(TBElem) * this->tile_shape_.k_ * this->tile_shape_.n_ +  // Tensor B
	       sizeof(TCElem) * this->tile_shape_.m_ * this->tile_shape_.n_;   // Tensor C
}

template <typename TAElem, typename TBElem, typename TCElem>
void MatMulKernel<TAElem, TBElem, TCElem>::genTensorMemReq(addr_t   _addr,            // global memory address
                                                           size_t   _elem_size,       // bytes per element
                                                           size_t   _tile_h_idx,      // height indices of the tile
                                                           size_t   _tile_w_idx,      // width indices of the tile
                                                           size_t   _tile_h_size,     // height of the tile
                                                           size_t   _tile_w_size,     // width of the tile
                                                           size_t   _tensor_h_size,   // height of the tensor
                                                           size_t   _tensor_w_size,   // width of the tensor
                                                           uint8_t* _local_tile_mem,  // tile pointer in local memory
                                                           size_t   _gmem_line_size,  // global memory line size
                                                           MemReqPacket::Mode         _gmem_op,
                                                           const std::string&         _master_name,
                                                           std::queue<MemReqPacket*>& _pkt_queue) {
	auto rc = acalsim::top->getRecycleContainer();

	auto get_aligned_addr_end = [](addr_t _addr, size_t _line_size) -> addr_t {
		return _addr - (_addr % _line_size) + _line_size;
	};

	if (_tile_w_size != _tensor_w_size) {
		for (size_t elem_h_idx = 0; elem_h_idx < _tile_h_size; elem_h_idx += 1) {
			addr_t row_addr_begin =
			    ((_tile_h_idx * _tile_h_size + elem_h_idx) * _tensor_w_size +  // height offset in the tensor
			     _tile_w_idx * _tile_w_size                                    // width offset in the tensor
			     ) * _elem_size +
			    _addr;
			addr_t row_addr_end = row_addr_begin + _elem_size * _tile_w_size;

			for (size_t line_addr = row_addr_begin; line_addr < row_addr_end;
			     line_addr        = get_aligned_addr_end(line_addr, _gmem_line_size)) {
				auto mem_req_pkt = rc->acquire<MemReqPacket>();
				mem_req_pkt->renew(
				    /* addr */ line_addr,
				    /* size */ std::min(get_aligned_addr_end(line_addr, _gmem_line_size), row_addr_end) - line_addr,
				    /* mode */ _gmem_op,
				    /* data_ptr */ _local_tile_mem + _elem_size * (elem_h_idx * _tile_w_size) +
				        (line_addr - row_addr_begin),
				    /* master_name */ _master_name);
				_pkt_queue.push(mem_req_pkt);
			}
		}
	} else {
		addr_t addr_begin = ((_tile_h_idx * _tile_h_size) * _tensor_w_size) * _elem_size + _addr;
		addr_t addr_end   = (_tile_h_size * _tile_w_size) * _elem_size + addr_begin;

		for (size_t line_addr = addr_begin; line_addr < addr_end;
		     line_addr        = get_aligned_addr_end(line_addr, _gmem_line_size)) {
			auto mem_req_pkt = rc->acquire<MemReqPacket>();
			mem_req_pkt->renew(
			    /* addr */ line_addr,
			    /* size */ std::min(get_aligned_addr_end(line_addr, _gmem_line_size), addr_end) - line_addr,
			    /* mode */ _gmem_op,
			    /* data_ptr */ _local_tile_mem + _elem_size * (line_addr - addr_begin),
			    /* master_name */ _master_name);
			_pkt_queue.push(mem_req_pkt);
		}
	}
}
