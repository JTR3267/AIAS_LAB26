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

/**
 * @struct MatMulShape
 * @brief Represents the shape dimensions for matrix multiplication operations.
 *
 * This structure defines the dimensions (m, n, k) used in matrix multiplication,
 * where m is the number of rows in the first matrix, n is the number of columns
 * in the second matrix, and k is the common dimension (columns of the first matrix
 * and rows of the second matrix).
 */
struct MatMulShape {
	size_t m_ = 0;  ///< Number of rows in the first matrix (height of output matrix).
	size_t n_ = 0;  ///< Number of columns in the second matrix (width of output matrix).
	size_t k_ = 0;  ///< Number of columns in the first matrix / rows in the second matrix.

	/**
	 * @brief Converts the shape dimensions to a string representation.
	 * @return A string in the format "{M=m, N=n, K=k}" representing the dimensions.
	 */
	std::string toString() const;
};

/**
 * @class MatMulKernelBase
 * @brief Pure virtual base class for matrix multiplication kernel implementations.
 *
 * This class serves as an abstract interface for all matrix multiplication kernel
 * implementations (e.g., MatMulKernel). It defines the essential methods required
 * for initializing memory, launching kernels, managing sub-tiles, handling tensor
 * I/O, executing computations, and verifying results. Derived classes must
 * provide concrete implementations for all pure virtual methods.
 *
 * @note This is a pure abstract class and cannot be instantiated directly.
 */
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

	virtual size_t getGlobalMemSize() const = 0;
	virtual size_t getTileMemSize() const   = 0;
};

/**
 * @class MatMulKernel
 * @brief Template class for performing matrix multiplication kernel operations.
 *
 * This class provides functionality for matrix multiplication using tiled and
 * sub-tiled approaches. It inherits from MatMulKernelBase and supports different
 * element types for the input matrices (A and B) and output matrix (C).
 *
 * @tparam TAElem Type of elements in the first input matrix (A).
 * @tparam TBElem Type of elements in the second input matrix (B).
 * @tparam TCElem Type of elements in the output matrix (C).
 */
template <typename TAElem, typename TBElem, typename TCElem>
class MatMulKernel : public MatMulKernelBase {
public:
	/**
	 * @brief Constructs a MatMulKernel with a single memory address for all matrices.
	 * @param _addr Base address in global memory for matrices A, B, and C.
	 * @param _problem_shape Shape of the entire matrix multiplication problem.
	 * @param _tile_shape Shape of a single tile within the problem.
	 * @param _subtile_shape Shape of a single sub-tile within a tile.
	 */
	MatMulKernel(const MatMulKernelBase::addr_t& _addr,
	             const MatMulShape&              _problem_shape,
	             const MatMulShape&              _tile_shape,
	             const MatMulShape&              _subtile_shape);

	/**
	 * @brief Constructs a MatMulKernel with separate memory addresses for matrices.
	 * @param _mat_a_addr Address of the first input matrix (A) in global memory.
	 * @param _mat_b_addr Address of the second input matrix (B) in global memory.
	 * @param _mat_c_addr Address of the output matrix (C) in global memory.
	 * @param _problem_shape Shape of the entire matrix multiplication problem.
	 * @param _tile_shape Shape of a single tile within the problem.
	 * @param _subtile_shape Shape of a single sub-tile within a tile.
	 */
	MatMulKernel(const MatMulKernelBase::addr_t& _mat_a_addr,
	             const MatMulKernelBase::addr_t& _mat_b_addr,
	             const MatMulKernelBase::addr_t& _mat_c_addr,
	             const MatMulShape&              _problem_shape,
	             const MatMulShape&              _tile_shape,
	             const MatMulShape&              _subtile_shape);

	/**
	 * @brief Virtual destructor for proper cleanup.
	 */
	virtual ~MatMulKernel() = default;

	/**
	 * @brief Initializes global memory for the kernel.
	 * @param _mem Shared pointer to the global memory buffer.
	 */
	void initGlobalMem(std::shared_ptr<uint8_t[]> _mem) const override;

	/**
	 * @brief Retrieves launch information for tiles.
	 * @param _tile_m_dim Number of tiles along the m dimension.
	 * @param _tile_n_dim Number of tiles along the n dimension.
	 * @return A queue of launch information for kernel execution.
	 */
	std::queue<std::shared_ptr<MatMulKernelLaunchInfo>> getLaunchInfos(size_t _tile_m_dim,
	                                                                   size_t _tile_n_dim) const override;

	/**
	 * @brief Generates sub-tile indices for a given tile.
	 * @param _tile_idx Index of the tile.
	 * @param _queue Queue to store the sub-tile indices.
	 */
	void getSubTileIndices(const MatMulShape& _tile_idx, std::queue<MatMulShape>& _queue) const override;

	/**
	 * @brief Loads input tensors into local memory for a tile.
	 * @param _tile_idx Index of the tile.
	 * @param _gmem_line_size Size of a line in global memory.
	 * @param _local_mem Pointer to local memory.
	 * @param _master_name Name of the master entity requesting the load.
	 * @param _pkt_queue Queue for memory request packets.
	 */
	void loadInputTensors(const MatMulShape&         _tile_idx,
	                      size_t                     _gmem_line_size,
	                      uint8_t*                   _local_mem,
	                      const std::string&         _master_name,
	                      std::queue<MemReqPacket*>& _pkt_queue) const override;

	/**
	 * @brief Stores output tensors from local memory to global memory.
	 * @param _tile_idx Index of the tile.
	 * @param _gmem_line_size Size of a line in global memory.
	 * @param _local_mem Pointer to local memory.
	 * @param _master_name Name of the master entity requesting the store.
	 * @param _pkt_queue Queue for memory request packets.
	 */
	void storeOutputTensors(const MatMulShape&         _tile_idx,
	                        size_t                     _gmem_line_size,
	                        uint8_t*                   _local_mem,
	                        const std::string&         _master_name,
	                        std::queue<MemReqPacket*>& _pkt_queue) const override;

	/**
	 * @brief Executes matrix multiplication for a sub-tile.
	 * @param _subtile_idx Index of the sub-tile.
	 * @param _local_mem Pointer to local memory.
	 */
	void execSubTile(const MatMulShape& _subtile_idx, uint8_t* _local_mem) const override;

	/**
	 * @brief Verifies the result of the matrix multiplication.
	 * @param _gmem Shared pointer to the global memory buffer.
	 * @return True if the result is correct, false otherwise.
	 */
	bool verifyResult(std::shared_ptr<uint8_t[]> _gmem) const override;

	/**
	 * @brief Calculates the global memory size required for the complete problem.
	 * @return Size of memory required for the complete problem in bytes.
	 */
	size_t getGlobalMemSize() const override;

	/**
	 * @brief Calculates the memory size required for a tile.
	 * @return Size of memory required for a tile in bytes.
	 */
	size_t getTileMemSize() const override;

protected:
	/**
	 * @brief Generates global memory requests for loading or storing a tensor.
	 * @param _addr Global memory address.
	 * @param _elem_size Size of each element in bytes.
	 * @param _tile_h_idx Height index of the tile.
	 * @param _tile_w_idx Width index of the tile.
	 * @param _tile_h_size Height of the tile.
	 * @param _tile_w_size Width of the tile.
	 * @param _tensor_h_size Height of the tensor.
	 * @param _tensor_w_size Width of the tensor.
	 * @param _local_tile_mem Pointer to tile memory in local space.
	 * @param _gmem_line_size Size of a line in global memory.
	 * @param _gmem_op Memory operation mode (e.g., read or write).
	 * @param _master_name Name of the master entity.
	 * @param _pkt_queue Queue for memory request packets.
	 */
	static void genTensorMemReq(addr_t                     _addr,
	                            size_t                     _elem_size,
	                            size_t                     _tile_h_idx,
	                            size_t                     _tile_w_idx,
	                            size_t                     _tile_h_size,
	                            size_t                     _tile_w_size,
	                            size_t                     _tensor_h_size,
	                            size_t                     _tensor_w_size,
	                            uint8_t*                   _local_tile_mem,
	                            size_t                     _gmem_line_size,
	                            MemReqPacket::Mode         _gmem_op,
	                            const std::string&         _master_name,
	                            std::queue<MemReqPacket*>& _pkt_queue);

private:
	addr_t mat_a_addr_ = 0;  ///< Address of matrix A in global memory.
	addr_t mat_b_addr_ = 0;  ///< Address of matrix B in global memory.
	addr_t mat_c_addr_ = 0;  ///< Address of matrix C in global memory.

	MatMulShape problem_shape_;  ///< Shape of the entire matrix multiplication problem.
	MatMulShape tile_shape_;     ///< Shape of a single tile.
	MatMulShape subtile_shape_;  ///< Shape of a single sub-tile.
};

/**
 * @struct MatMulKernelLaunchInfo
 * @brief Structure containing launch information for matrix multiplication kernels.
 *
 * This struct holds the necessary information to launch a matrix multiplication kernel
 * for specific tiles. It includes a pointer to the kernel implementation and a queue
 * of tile indices to process. Instances of this struct are sent to PEs for execution
 * of the matrix multiplication operations.
 */
struct MatMulKernelLaunchInfo {
	MatMulKernelBase const* kernel_ = nullptr;  ///< Pointer to the kernel implementation to be executed.
	std::queue<MatMulShape> tile_idx_queue_;    ///< Queue of tile indices to be processed by the kernel.
};

/**
 * @class MatMulKernelLaunchPacket
 * @brief Packet class for delivering MatMulKernelLaunchInfo to PEs.
 *
 * This class encapsulates the launch information for matrix multiplication kernels
 * and serves as the transport mechanism to deliver MatMulKernelLaunchInfo to PEs
 * for execution. It inherits from acalsim::SimPacket to integrate with the simulation
 * framework, providing methods to renew the packet's data and access the contained
 * launch information.
 */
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
