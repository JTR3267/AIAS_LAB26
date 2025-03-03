#include "MatMulKernel.hh"

#include <sstream>

#include "PE.hh"

std::string MatMulShape::toString() const {
	std::stringstream ss;
	ss << "{M=" << this->m_ << ", N=" << this->n_ << ", K=" << this->k_ << "}";
	return ss.str();
}

void MatMulKernelLaunchPacket::renew(std::shared_ptr<MatMulKernelLaunchInfo> _info) {
	this->acalsim::SimPacket::renew();
	this->info_ = _info;
}

void MatMulKernelLaunchPacket::visit(acalsim::Tick _when, acalsim::SimBase& _simulator) {
	if (auto pe = dynamic_cast<PE*>(&_simulator)) { pe->handlePkt(this); }

	acalsim::top->getRecycleContainer()->recycle(this);
}
