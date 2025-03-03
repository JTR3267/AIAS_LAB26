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

class PE : public acalsim::CPPSimBase {
	friend class PEMatMulSubTileEvent;

public:
	PE(const std::string& _name);

	void handlePkt(MatMulKernelLaunchPacket* _pkt);
	void handlePkt(MemReadRespPacket* _pkt);
	void handlePkt(MemWriteRespPacket* _pkt);

	static std::string getStandardizedName(size_t _idx) { return "PE-" + std::to_string(_idx); }

protected:
	void launchMatMulKernelTile();
	void completeMatMulKernelTile();

	void startReadInputs();
	void startComputation();
	void startWriteOutputs();

private:
	uint8_t* local_mem_      = nullptr;
	size_t   local_mem_size_ = 0;

	std::shared_ptr<MatMulKernelLaunchInfo>  matmul_kernel_launch_info_ = nullptr;
	std::queue<MatMulShape>                  matmul_sub_tile_queue_;
	std::queue<MemReqPacket*>                mem_req_queue_;
	std::unordered_set<acalsim::system_id_t> outstanding_mem_req_table_;
};

#endif  // SYNTHETIC_SOC_INCLUDE_PE_HH_
