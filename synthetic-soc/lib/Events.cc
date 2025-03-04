#include "Events.hh"

#include "PE.hh"

void PEMatMulSubTileEvent::renew(PE* _pe) {
	this->acalsim::SimEvent::renew("PEMatMulSubTileEvent");
	this->pe_ = _pe;
}

void PEMatMulSubTileEvent::process() {
	auto& kernel              = *this->pe_->matmul_kernel_launch_info_->kernel_;
	auto& matmul_sub_tile_idx = this->pe_->matmul_sub_tile_queue_.front();

	LABELED_INFO(this->pe_->getName()) << "Calculates MatMul Sub-Tile " << matmul_sub_tile_idx.toString() << ".";

	kernel.execSubTile(matmul_sub_tile_idx, this->pe_->local_mem_);
	this->pe_->matmul_sub_tile_queue_.pop();

	if (!this->pe_->matmul_sub_tile_queue_.empty()) {
		auto rc                   = acalsim::top->getRecycleContainer();
		auto matmul_subtile_event = rc->acquire<PEMatMulSubTileEvent>(&PEMatMulSubTileEvent::renew, this->pe_);
		this->pe_->scheduleEvent(matmul_subtile_event, acalsim::top->getGlobalTick() + 1);
	} else {
		this->pe_->startWriteOutputs();
	}
}

void PEWriteCompletionEvent::renew(PE* _pe) {
	this->acalsim::SimEvent::renew("PEWriteCompletionEvent");
	this->pe_ = _pe;
}

void PEWriteCompletionEvent::process() { this->pe_->completeMatMulKernelTile(); }
