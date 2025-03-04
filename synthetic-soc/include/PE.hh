#ifndef SYNTHETIC_SOC_INCLUDE_PE_HH_
#define SYNTHETIC_SOC_INCLUDE_PE_HH_

#include <cstdint>
#include <cstdlib>
#include <memory>
#include <queue>
#include <string>
#include <unordered_set>

#include "ACALSim.hh"
#include "MatMulKernel.hh"

class MemReqPacket;
class MemReadRespPacket;
class MemWriteRespPacket;

/**
 * @class PE
 * @brief Model of a Processing Element (PE) for matrix multiplication tasks.
 *
 * This class represents a Processing Element (PE) in the synthetic simulator,
 * designed to execute matrix multiplication kernels. It manages local memory,
 * kernel launch information, and memory request handling.
 */
class PE : public acalsim::CPPSimBase {
	friend class PEMatMulSubTileEvent;
	friend class PEWriteCompletionEvent;

public:
	PE(const std::string& _name);

	void handlePkt(MatMulKernelLaunchPacket* _pkt);
	void handlePkt(MemReadRespPacket* _pkt);

	static std::string getStandardizedName(size_t _idx) { return "PE-" + std::to_string(_idx); }

protected:
	/**
	 * @brief Launches the matrix multiplication kernel for a tile.
	 */
	void launchMatMulKernelTile();

	/**
	 * @brief Completes the matrix multiplication kernel for a tile.
	 */
	void completeMatMulKernelTile();

	/**
	 * @brief Initiates reading input tensors into local memory.
	 */
	void startReadInputs();

	/**
	 * @brief Starts the computation of all sub-tiles for the matrix multiplication.
	 */
	void startComputation();

	/**
	 * @brief Initiates writing output tensors from local memory.
	 */
	void startWriteOutputs();

private:
	uint8_t* local_mem_      = nullptr;  ///< Pointer to local memory owned by the PE.
	size_t   local_mem_size_ = 0;        ///< Size of the local memory in bytes.

	std::shared_ptr<MatMulKernelLaunchInfo> matmul_kernel_launch_info_ =
	    nullptr;                                                      ///< Current launch info for the MatMul kernel.
	std::queue<MatMulShape>                  matmul_sub_tile_queue_;  ///< Queue of sub-tile indices to process.
	std::queue<MemReqPacket*>                mem_req_queue_;          ///< Queue of memory request packets.
	std::unordered_set<acalsim::system_id_t> outstanding_mem_req_table_;  ///< Set of outstanding memory request IDs.
};

#endif  // SYNTHETIC_SOC_INCLUDE_PE_HH_
