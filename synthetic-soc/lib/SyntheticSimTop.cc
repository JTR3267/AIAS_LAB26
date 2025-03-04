#include "SyntheticSimTop.hh"

#include <cmath>
#include <limits>
#include <memory>
#include <string>

#include "MemBank.hh"
#include "PE.hh"
#include "SystemConfig.hh"

SyntheticSimTop::~SyntheticSimTop() {
	if (this->matmul_kernel_) {
		if (this->matmul_kernel_->verifyResult(this->gmem_)) {
			CLASS_INFO << "MatMulKernel verification passed!";
		} else {
			CLASS_ERROR << "MatMulKernel verification failed!";
		}

		delete this->matmul_kernel_;
	}
}

void SyntheticSimTop::registerSimulators() {
	size_t n_pes           = acalsim::top->getParameter<int>("SoCConfig", "n_pes");
	size_t gmem_size       = acalsim::top->getParameter<int>("SoCConfig", "gmem_size");
	size_t gmem_port_width = acalsim::top->getParameter<int>("SoCConfig", "gmem_port_width");

	this->gmem_ = std::shared_ptr<uint8_t[]>(new uint8_t[gmem_size]);

	for (size_t idx = 0; idx < n_pes; ++idx) { this->addSimulator(new PE(PE::getStandardizedName(idx))); }
	for (size_t idx = 0; idx < n_pes; ++idx) {
		auto legalizer = [n_pes, gmem_port_width, idx](MemBank::addr_t _addr) -> MemBank::addr_t {
			static size_t          line_size_offset  = std::log2(gmem_port_width);
			static size_t          bank_cnt_offset   = std::log2(n_pes);
			static MemBank::addr_t bank_idx_inv_mask = std::numeric_limits<MemBank::addr_t>::max() &
			                                           ~((static_cast<MemBank::addr_t>(1) << bank_cnt_offset) - 1);

			return (_addr & bank_idx_inv_mask) | (static_cast<MemBank::addr_t>(idx) << line_size_offset);
		};

		this->addSimulator(
		    new MemBank(MemBank::getStandardizedName(idx), this->gmem_, 0, gmem_size, gmem_port_width, legalizer));
	}

	// Bidirectionally connect PEs and MemBanks with SimChannel
	for (size_t pe_idx = 0; pe_idx < n_pes; ++pe_idx) {
		for (size_t mem_bank_idx = 0; mem_bank_idx < n_pes; ++mem_bank_idx) {
			ChannelPortManager::ConnectPort(
			    /* sender */ this->getSimulator(PE::getStandardizedName(pe_idx)),
			    /* receiver */ this->getSimulator(MemBank::getStandardizedName(mem_bank_idx)),
			    /* sender_port_name */ MemBank::getStandardizedName(mem_bank_idx) + "-M",
			    /* receiver_port_name */ PE::getStandardizedName(pe_idx) + "-S");

			ChannelPortManager::ConnectPort(
			    /* sender */ this->getSimulator(MemBank::getStandardizedName(mem_bank_idx)),
			    /* receiver */ this->getSimulator(PE::getStandardizedName(pe_idx)),
			    /* sender_port_name */ PE::getStandardizedName(pe_idx) + "-M",
			    /* receiver_port_name */ MemBank::getStandardizedName(mem_bank_idx) + "-S");
		}
	}
}

void SyntheticSimTop::registerConfigs() {
	this->addConfig("SoCConfig", new SoCConfig("SoCConfig"));
	this->addConfig("WorkloadConfig", new WorkloadConfig("WorkloadConfig"));
}

void SyntheticSimTop::postSimInitSetup() {
	size_t n_pes = acalsim::top->getParameter<int>("SoCConfig", "n_pes");

	size_t problem_size_m = acalsim::top->getParameter<int>("WorkloadConfig", "problem_size_m");
	size_t problem_size_n = acalsim::top->getParameter<int>("WorkloadConfig", "problem_size_n");
	size_t problem_size_k = acalsim::top->getParameter<int>("WorkloadConfig", "problem_size_k");
	size_t tile_size_m    = acalsim::top->getParameter<int>("WorkloadConfig", "tile_size_m");
	size_t tile_size_n    = acalsim::top->getParameter<int>("WorkloadConfig", "tile_size_n");
	size_t tile_size_k    = acalsim::top->getParameter<int>("WorkloadConfig", "tile_size_k");
	size_t subtile_size_m = acalsim::top->getParameter<int>("WorkloadConfig", "subtile_size_m");
	size_t subtile_size_n = acalsim::top->getParameter<int>("WorkloadConfig", "subtile_size_n");
	size_t subtile_size_k = acalsim::top->getParameter<int>("WorkloadConfig", "subtile_size_k");

	size_t os_output_tiling_m = acalsim::top->getParameter<int>("WorkloadConfig", "os_output_tiling_m");
	size_t os_output_tiling_n = acalsim::top->getParameter<int>("WorkloadConfig", "os_output_tiling_n");

	this->matmul_kernel_ = new MatMulKernelType(
	    /* _addr */ 0,
	    /* problem_shape */ MatMulShape{.m_ = problem_size_m, .n_ = problem_size_n, .k_ = problem_size_k},
	    /* tile_shape */ MatMulShape{.m_ = tile_size_m, .n_ = tile_size_n, .k_ = tile_size_k},
	    /* subtile_shape */ MatMulShape{.m_ = subtile_size_m, .n_ = subtile_size_n, .k_ = subtile_size_k});
	this->matmul_kernel_->initGlobalMem(this->gmem_);

	auto kernel_launch_info_queue = this->matmul_kernel_->getLaunchInfos(os_output_tiling_m, os_output_tiling_n);

	CLASS_ASSERT(kernel_launch_info_queue.size() == n_pes);

	for (size_t i = 0; i < n_pes; ++i) {
		auto pkt = acalsim::top->getRecycleContainer()->acquire<MatMulKernelLaunchPacket>();
		pkt->renew(kernel_launch_info_queue.front());
		kernel_launch_info_queue.pop();
		this->pushToMasterChannelPort(PE::getStandardizedName(i), pkt);
	}
}

std::string SyntheticSimTop::getMemBankName(MemBank::addr_t _addr) const {
	size_t n_pes           = acalsim::top->getParameter<int>("SoCConfig", "n_pes");
	size_t gmem_port_width = acalsim::top->getParameter<int>("SoCConfig", "gmem_port_width");

	static size_t          line_size_offset = std::log2(gmem_port_width);
	static size_t          bank_cnt_offset  = std::log2(n_pes);
	static MemBank::addr_t bank_cnt_mask    = (static_cast<MemBank::addr_t>(1) << bank_cnt_offset) - 1;

	return MemBank::getStandardizedName((_addr >> line_size_offset) & bank_cnt_mask);
}
