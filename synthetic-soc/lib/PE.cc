#include "PE.hh"

#include <algorithm>

#include "Events.hh"
#include "MemPackets.hh"
#include "SyntheticSimTop.hh"

PE::PE(const std::string& _name) : acalsim::CPPSimBase(_name) {
	this->local_mem_size_ = acalsim::top->getParameter<int>("SoCConfig", "pe_mem_size");
	this->local_mem_      = new uint8_t[this->local_mem_size_];
}

void PE::handlePkt(MatMulKernelLaunchPacket* _pkt) {
	LABELED_INFO(this->getName()) << "Receives a MatMulKernelLaunchPacket.";

	CLASS_ASSERT(this->matmul_kernel_launch_info_ == nullptr);
	CLASS_ASSERT(_pkt->getInfo()->kernel_->getTileMemSize() <= this->local_mem_size_);
	this->matmul_kernel_launch_info_ = _pkt->getInfo();
	this->launchMatMulKernelTile();
}

void PE::handlePkt(MemReadRespPacket* _pkt) {
	CLASS_ASSERT(this->outstanding_mem_req_table_.contains(_pkt->getTid()));
	this->outstanding_mem_req_table_.erase(_pkt->getTid());

	if (this->outstanding_mem_req_table_.empty()) {
		LABELED_INFO(this->getName()) << "Receives all MemReadRespPacket objects.";
		this->startComputation();
	}
}

void PE::launchMatMulKernelTile() {
	LABELED_INFO(this->getName()) << "Launches MatMul Kernel Tile "
	                              << this->matmul_kernel_launch_info_->tile_idx_queue_.front().toString() << ".";

	auto& kernel_launch_info = *this->matmul_kernel_launch_info_;
	auto& kernel             = *this->matmul_kernel_launch_info_->kernel_;

	kernel.getSubTileIndices(kernel_launch_info.tile_idx_queue_.front(), this->matmul_sub_tile_queue_);
	this->startReadInputs();
}

void PE::completeMatMulKernelTile() {
	LABELED_INFO(this->getName()) << "Completes MatMul Kernel Tile "
	                              << this->matmul_kernel_launch_info_->tile_idx_queue_.front().toString() << ".";

	this->matmul_kernel_launch_info_->tile_idx_queue_.pop();
	if (!this->matmul_kernel_launch_info_->tile_idx_queue_.empty()) { this->launchMatMulKernelTile(); }
}

void PE::startReadInputs() {
	LABELED_INFO(this->getName()) << "Starts reading intput tensors.";

	auto&  kernel          = *this->matmul_kernel_launch_info_->kernel_;
	auto&  tile_idx_queue  = this->matmul_kernel_launch_info_->tile_idx_queue_;
	size_t gmem_port_width = acalsim::top->getParameter<int>("SoCConfig", "gmem_port_width");

	kernel.loadInputTensors(tile_idx_queue.front(), gmem_port_width, this->local_mem_, this->getName(),
	                        this->mem_req_queue_);

	if (this->mem_req_queue_.empty()) [[unlikely]] {
		this->startComputation();
	} else {
		auto top = std::static_pointer_cast<SyntheticSimTop>(acalsim::top);

		while (!this->mem_req_queue_.empty()) {
			auto& pkt = this->mem_req_queue_.front();
			this->outstanding_mem_req_table_.insert(pkt->getTid());
			this->pushToMasterChannelPort(top->getMemBankName(pkt->getAddr()) + "-M", pkt);
			this->mem_req_queue_.pop();
		}
	}
}

void PE::startComputation() {
	LABELED_INFO(this->getName()) << "Starts computation.";

	if (!this->matmul_sub_tile_queue_.empty()) {
		auto rc                   = acalsim::top->getRecycleContainer();
		auto matmul_subtile_event = rc->acquire<PEMatMulSubTileEvent>(&PEMatMulSubTileEvent::renew, this);
		this->scheduleEvent(matmul_subtile_event, acalsim::top->getGlobalTick() + 1);
	} else {
		this->startWriteOutputs();
	}
}

void PE::startWriteOutputs() {
	LABELED_INFO(this->getName()) << "Starts writing output tensor.";

	auto&  kernel          = *this->matmul_kernel_launch_info_->kernel_;
	auto&  tile_idx_queue  = this->matmul_kernel_launch_info_->tile_idx_queue_;
	size_t gmem_port_width = acalsim::top->getParameter<int>("SoCConfig", "gmem_port_width");

	kernel.storeOutputTensors(tile_idx_queue.front(), gmem_port_width, this->local_mem_, this->getName(),
	                          this->mem_req_queue_);

	if (this->mem_req_queue_.empty()) [[unlikely]] {
		this->completeMatMulKernelTile();
	} else {
		auto top = std::static_pointer_cast<SyntheticSimTop>(acalsim::top);

		while (!this->mem_req_queue_.empty()) {
			auto& pkt = this->mem_req_queue_.front();
			this->pushToMasterChannelPort(top->getMemBankName(pkt->getAddr()) + "-M", pkt);
			this->mem_req_queue_.pop();
		}

		auto completion_event = acalsim::top->getRecycleContainer()->acquire<PEWriteCompletionEvent>();
		completion_event->renew(this);
		this->scheduleEvent(completion_event, acalsim::top->getGlobalTick() + 1);
	}
}
