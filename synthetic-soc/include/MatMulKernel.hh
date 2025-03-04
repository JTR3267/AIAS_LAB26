#ifndef SYNTHETIC_SOC_INCLUDE_MATMULKERNEL_HH_
#define SYNTHETIC_SOC_INCLUDE_MATMULKERNEL_HH_

#include <cstdint>
#include <cstdlib>
#include <memory>
#include <queue>

#include "ACALSim.hh"
#include "MemPackets.hh"

class MemReqPacket;
struct MatMulKernelLaunchInfo;

struct MatMulShape {
	size_t m_ = 0;
	size_t n_ = 0;
	size_t k_ = 0;

	std::string toString() const;
};

class MatMulKernelBase : virtual public acalsim::HashableType {
public:
	using addr_t = uint32_t;

public:
	MatMulKernelBase()          = default;
	virtual ~MatMulKernelBase() = default;

	virtual void initGlobalMem(std::shared_ptr<uint8_t[]> _mem) const = 0;

	virtual std::queue<std::shared_ptr<MatMulKernelLaunchInfo>> getLaunchInfos(size_t _tile_m_dim,
	                                                                           size_t _tile_n_dim) const = 0;

	virtual void getSubTileIndices(const MatMulShape& _tile_idx, std::queue<MatMulShape>& _queue) const = 0;

	virtual void loadInputTensors(const MatMulShape&         _tile_idx,
	                              size_t                     _gmem_line_size,
	                              uint8_t*                   _local_mem,
	                              const std::string&         _master_name,
	                              std::queue<MemReqPacket*>& _pkt_queue) const = 0;

	virtual void storeOutputTensors(const MatMulShape&         _tile_idx,
	                                size_t                     _gmem_line_size,
	                                uint8_t*                   _local_mem,
	                                const std::string&         _master_name,
	                                std::queue<MemReqPacket*>& _pkt_queue) const = 0;

	virtual void execSubTile(const MatMulShape& _subtile_idx, uint8_t* _local_mem) const = 0;

	virtual bool verifyResult(std::shared_ptr<uint8_t[]> _mem) const = 0;

	virtual size_t getTileMemSize() const = 0;
};

template <typename TAElem, typename TBElem, typename TCElem>
class MatMulKernel : public MatMulKernelBase {
public:
	MatMulKernel(const MatMulKernelBase::addr_t& _addr,
	             const MatMulShape&              _problem_shape,
	             const MatMulShape&              _tile_shape,
	             const MatMulShape&              _subtile_shape);

	MatMulKernel(const MatMulKernelBase::addr_t& _mat_a_addr,
	             const MatMulKernelBase::addr_t& _mat_b_addr,
	             const MatMulKernelBase::addr_t& _mat_c_addr,
	             const MatMulShape&              _problem_shape,
	             const MatMulShape&              _tile_shape,
	             const MatMulShape&              _subtile_shape);

	virtual ~MatMulKernel() = default;

	void initGlobalMem(std::shared_ptr<uint8_t[]> _mem) const override;

	std::queue<std::shared_ptr<MatMulKernelLaunchInfo>> getLaunchInfos(size_t _tile_m_dim,
	                                                                   size_t _tile_n_dim) const override;

	void getSubTileIndices(const MatMulShape& _tile_idx, std::queue<MatMulShape>& _queue) const override;

	void loadInputTensors(const MatMulShape&         _tile_idx,
	                      size_t                     _gmem_line_size,
	                      uint8_t*                   _local_mem,
	                      const std::string&         _master_name,
	                      std::queue<MemReqPacket*>& _pkt_queue) const override;

	void storeOutputTensors(const MatMulShape&         _tile_idx,
	                        size_t                     _gmem_line_size,
	                        uint8_t*                   _local_mem,
	                        const std::string&         _master_name,
	                        std::queue<MemReqPacket*>& _pkt_queue) const override;

	void execSubTile(const MatMulShape& _subtile_idx, uint8_t* _local_mem) const override;

	bool verifyResult(std::shared_ptr<uint8_t[]> _mem) const override;

	size_t getTileMemSize() const override;

protected:
	void genTensorMemReq(addr_t                     _addr,            // global memory address
	                     size_t                     _elem_size,       // bytes per element
	                     size_t                     _tile_h_idx,      // height indices of the tile
	                     size_t                     _tile_w_idx,      // width indices of the tile
	                     size_t                     _tile_h_size,     // height of the tile
	                     size_t                     _tile_w_size,     // width of the tile
	                     size_t                     _tensor_h_size,   // height of the tensor
	                     size_t                     _tensor_w_size,   // width of the tensor
	                     uint8_t*                   _local_tile_mem,  // tile pointer in local memory
	                     size_t                     _gmem_line_size,  // global memory line size
	                     MemReqPacket::Mode         _gmem_op,
	                     const std::string&         _master_name,
	                     std::queue<MemReqPacket*>& _pkt_queue) const;

private:
	addr_t mat_a_addr_ = 0;
	addr_t mat_b_addr_ = 0;
	addr_t mat_c_addr_ = 0;

	MatMulShape problem_shape_;  // MxN + MxK + KxN elements in the MatMul problem
	MatMulShape tile_shape_;     // MxN + MxK + KxN elements in a tile
	MatMulShape subtile_shape_;  // MxN + MxK + KxN elements in a sub-tile
};

struct MatMulKernelLaunchInfo {
	MatMulKernelBase const* kernel_ = nullptr;
	std::queue<MatMulShape> tile_idx_queue_;
};

class MatMulKernelLaunchPacket : public acalsim::SimPacket {
public:
	MatMulKernelLaunchPacket() = default;

	void renew(std::shared_ptr<MatMulKernelLaunchInfo> _info);

	std::shared_ptr<MatMulKernelLaunchInfo> getInfo() const { return this->info_; }

	void visit(acalsim::Tick _when, acalsim::SimBase& _simulator) override;
	void visit(acalsim::Tick _when, acalsim::SimModule& _module) override {}

private:
	std::shared_ptr<MatMulKernelLaunchInfo> info_ = nullptr;
};

#include "MatMulKernel.inl"

#endif  // SYNTHETIC_SOC_INCLUDE_MATMULKERNEL_HH_
