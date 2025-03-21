#include "CFUPacket.hh"

#include "CFU.hh"
#include "CPU.hh"

void CPU2CFUPacket::renew(const instr& _i, instr_type _op, uint32_t _rs1, uint32_t _rs2, operand _a1) {
	this->acalsim::SimPacket::renew();
	this->i   = _i;
	this->op  = _op;
	this->rs1 = _rs1;
	this->rs2 = _rs2;
	this->a1  = _a1;
}

void CPU2CFUPacket::visit(acalsim::Tick _when, acalsim::SimModule& _module) {
	CLASS_ERROR << "void CPU2CFUPacket::visit (SimModule& module) is not implemented yet!";
}

void CPU2CFUPacket::visit(acalsim::Tick _when, acalsim::SimBase& _simulator) {
	if (auto cfu = dynamic_cast<CFU*>(&_simulator)) {
		cfu->cfuProcessInstr(_when, this);
	} else {
		CLASS_ERROR << "Invalid simulator type!";
	}
}

void CFU2CPUPacket::renew(const instr& _i, uint32_t _data, operand _a1) {
	this->acalsim::SimPacket::renew();
	this->i    = _i;
	this->data = _data;
	this->a1   = _a1;
}

void CFU2CPUPacket::visit(acalsim::Tick _when, acalsim::SimModule& _module) {
	CLASS_ERROR << "void CFU2CPUPacket::visit (SimModule& module) is not implemented yet!";
}

void CFU2CPUPacket::visit(acalsim::Tick _when, acalsim::SimBase& _simulator) {
	if (auto cpu = dynamic_cast<CPU*>(&_simulator)) {
		cpu->cfuRespHandler(_when, this);
	} else {
		CLASS_ERROR << "Invalid simulator type!";
	}
}
