#include "SyntheticSimTop.hh"

#include <string>

#include "PE.hh"
#include "SystemConfig.hh"

SyntheticSimTop::~SyntheticSimTop() {
	if (this->matmul_kernel_) { delete this->matmul_kernel_; }
}

void SyntheticSimTop::registerSimulators() {
	size_t n_pes = acalsim::top->getParameter<int>("SoCConfig", "n_pes");

	for (size_t i = 0; i < n_pes; ++i) { this->addSimulator(new PE(PE::getStandardizedName(i))); }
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

	auto kernel_launch_info_queue = this->matmul_kernel_->getLaunchInfos(os_output_tiling_m, os_output_tiling_n);

	CLASS_ASSERT(kernel_launch_info_queue.size() == n_pes);

	for (size_t i = 0; i < n_pes; ++i) {
		auto pkt = acalsim::top->getRecycleContainer()->acquire<MatMulKernelLaunchPacket>();
		pkt->renew(kernel_launch_info_queue.front());
		kernel_launch_info_queue.pop();
		this->pushToMasterChannelPort(PE::getStandardizedName(i), pkt);
	}
}
