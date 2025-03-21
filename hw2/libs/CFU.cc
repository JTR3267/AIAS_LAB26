#include "CFU.hh"

CFU::CFU(std::string _name) : acalsim::CPPSimBase(_name) {
	this->addMasterPort("cfu2cpu-m");
	this->addSlavePort("cpu2cfu-s", 1);
}

void CFU::step() {
	for (auto s_port : this->s_ports_) {
		if (s_port.second->isPopValid()) {
			auto packet = s_port.second->pop();
			this->accept(acalsim::top->getGlobalTick(), *packet);
		}
	}
}

void CFU::cfuProcessInstr(acalsim::Tick _when, CPU2CFUPacket* packet) {
	instr      ins = packet->getInstr();
	instr_type op  = packet->getOp();
	uint32_t   rs1 = packet->getRs1();
	uint32_t   rs2 = packet->getRs2();
	operand    a1  = packet->getA1();
	auto       rc  = acalsim::top->getRecycleContainer();

	uint32_t result = 0;
	int      i;
	switch (op) {
		case SADDI8I8S_VV:
			for (i = 3; i >= 0; i--) {
				result = result << 8 | static_cast<uint8_t>(((rs1 >> 8 * i) & 0xff) + ((rs2 >> 8 * i)) & 0xff);
			}
			break;
		case SADDI16I16S_VV:
			result = 0;
			for (i = 1; i >= 0; i--) {
				result = result << 16 | static_cast<uint16_t>(((rs1 >> 16 * i) & 0xffff) + ((rs2 >> 16 * i) & 0xffff));
			}
			break;
		case SSUBI8I8S_VV:
			result = 0;
			for (i = 3; i >= 0; i--) {
				result = result << 8 | static_cast<uint8_t>(((rs1 >> 8 * i) & 0xff) - ((rs2 >> 8 * i)) & 0xff);
			}
			break;
		case SSUBI16I16S_VV:
			result = 0;
			for (i = 1; i >= 0; i--) {
				result = result << 16 | static_cast<uint16_t>(((rs1 >> 16 * i) & 0xffff) - ((rs2 >> 16 * i) & 0xffff));
			}
			break;
		case SPMULI8I16S_VV_L:
			result = 0;
			for (i = 1; i >= 0; i--) {
				result = result << 16 | static_cast<uint16_t>(((rs1 >> 8 * i) & 0xff) * ((rs2 >> 8 * i) & 0xff));
			}
			break;
		case SPMULI8I16S_VV_H:
			result = 0;
			for (i = 3; i >= 2; i--) {
				result = result << 16 | static_cast<uint16_t>(((rs1 >> 8 * i) & 0xff) * ((rs2 >> 8 * i) & 0xff));
			}
			break;
		case SAMULI8I8S_VV_NQ:
			result = 0;
			for (i = 3; i >= 0; i--) {
				result = result << 8 | static_cast<uint8_t>((((rs1 >> 8 * i) & 0xff) * ((rs2 >> 8 * i) & 0xff)) >> 8);
			}
			break;
		default: CLASS_INFO << "CFU reached an unimplemented instruction!"; break;
	}

	CFU2CPUPacket* pkt    = rc->acquire<CFU2CPUPacket>(&CFU2CPUPacket::renew, ins, result, a1);
	auto           m_port = this->getMasterPort("cfu2cpu-m");
	if (m_port->isPushReady()) {
		m_port->push(pkt);
	} else {
		CLASS_ERROR << "Cant push result from cfu to cpu";
	}

	rc->recycle(packet);
}