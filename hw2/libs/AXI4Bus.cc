#include "AXI4Bus.hh"

#include "CPU.hh"
#include "DMA.hh"
#include "DataMemory.hh"
#include "MemPacket.hh"

AXI4Bus::AXI4Bus(std::string _name, size_t _busWidth, BurstMode _burstMode)
    : acalsim::CPPSimBase(_name), busWidth(_busWidth), burstMode(_burstMode) {
	this->cpuWriteData = nullptr;
	this->cpuWriteDest = "";

	this->addSlavePort("cpu2bus-rr-s", 1);
	this->addSlavePort("cpu2bus-wr-s", 1);
	this->addSlavePort("cpu2bus-wd-s", 1);
	this->addMasterPort("cpu2bus-rsp-m");

	this->addMasterPort("bus2dmem-rr-m");
	this->addMasterPort("bus2dmem-wr-m");
	this->addMasterPort("bus2dmem-wd-m");
	this->addSlavePort("bus2dmem-rsp-s", 1);

	this->addSlavePort("dma2bus-rr-s", 1);
	this->addSlavePort("dma2bus-wr-s", 1);
	this->addSlavePort("dma2bus-wd-s", 1);
	this->addMasterPort("dma2bus-rsp-m");

	this->addMasterPort("bus2dma-rr-m");
	this->addMasterPort("bus2dma-wr-m");
	this->addMasterPort("bus2dma-wd-m");
	this->addSlavePort("bus2dma-rsp-s", 1);
}

void AXI4Bus::step() {
	for (auto s_port : this->s_ports_) {
		if (s_port.first.find("wr") != std::string::npos) {
			if (s_port.second->isPopValid()) {
				std::string sender = s_port.first.substr(0, 3);
				auto        packet = s_port.second->pop();
				this->axi4BusWriteReqHandler(acalsim::top->getGlobalTick(), static_cast<MemWriteReqPacket*>(packet),
				                             sender);
			}
		} else if (s_port.first.find("wd") != std::string::npos) {
			if (s_port.second->isPopValid()) {
				std::string sender = s_port.first.substr(0, 3);
				auto        packet = s_port.second->pop();
				this->axi4BusWriteDataHandler(acalsim::top->getGlobalTick(), static_cast<MemWriteDataPacket*>(packet),
				                              sender);
			}
		} else {
			if (s_port.second->isPopValid()) {
				auto packet = s_port.second->pop();
				this->accept(acalsim::top->getGlobalTick(), *packet);
			}
		}
	}
}

bool AXI4Bus::axi4BusReadReqHandler(acalsim::Tick _when, MemReadReqPacket* _memReadReqPkt) {
	int burstSize = _memReadReqPkt->getBurstSize();
	if ((this->burstMode == BurstMode::FIXED && burstSize > 1) ||
	    (this->burstMode == BurstMode::INCR && burstSize != 1 && burstSize != 2 && burstSize != 4)) {
		CLASS_ERROR << "Wrong burst size!";
	}

	auto        adr          = _memReadReqPkt->getAddr();
	auto        dma_base_adr = static_cast<DMA*>(this->getUpStream("USDMA"))->getBaseAddr();
	std::string dest         = adr >= dma_base_adr ? "dma" : "dmem";

	auto m_port = this->getMasterPort("bus2" + dest + "-rr-m");
	if (m_port->isPushReady()) {
		m_port->push(_memReadReqPkt);
	} else {
		CLASS_ERROR << "Cant push read request from bus to " << dest;
	}

	return false;
}

bool AXI4Bus::axi4BusWriteReqHandler(acalsim::Tick _when, MemWriteReqPacket* _memWriteReqPkt, std::string _sender) {
	int burstSize = _memWriteReqPkt->getBurstSize();
	if ((this->burstMode == BurstMode::FIXED && burstSize > 1) ||
	    (this->burstMode == BurstMode::INCR && burstSize != 1 && burstSize != 2 && burstSize != 4)) {
		CLASS_ERROR << "Wrong burst size!";
	}

	auto        adr          = _memWriteReqPkt->getAddr();
	auto        dma_base_adr = static_cast<DMA*>(this->getUpStream("USDMA"))->getBaseAddr();
	std::string dest         = adr >= dma_base_adr ? "dma" : "dmem";

	if (_sender == "cpu") {
		if (this->cpuWriteData != nullptr) {
			auto data_m_port = this->getMasterPort("bus2" + dest + "-wd-m");
			if (data_m_port->isPushReady()) {
				data_m_port->push(this->cpuWriteData);
				this->cpuWriteData = nullptr;
			} else {
				CLASS_ERROR << "Cant push write data from bus to " << dest;
			}
		} else {
			this->cpuWriteDest = dest;
		}
	}

	auto m_port = this->getMasterPort("bus2" + dest + "-wr-m");
	if (m_port->isPushReady()) {
		m_port->push(_memWriteReqPkt);
	} else {
		CLASS_ERROR << "Cant push write request from bus to " << dest;
	}

	return false;
}

bool AXI4Bus::axi4BusWriteDataHandler(acalsim::Tick _when, MemWriteDataPacket* _memWriteDataPkt, std::string _sender) {
	if (_sender == "cpu") {
		if (this->cpuWriteDest != "") {
			auto data_m_port = this->getMasterPort("bus2" + this->cpuWriteDest + "-wd-m");
			if (data_m_port->isPushReady()) {
				data_m_port->push(_memWriteDataPkt);
				this->cpuWriteDest = "";
			} else {
				CLASS_ERROR << "Cant push write data from bus to " << this->cpuWriteDest;
			}
		} else {
			this->cpuWriteData = _memWriteDataPkt;
		}
	} else {
		auto data_m_port = this->getMasterPort("bus2dmem-wd-m");
		if (data_m_port->isPushReady()) {
			data_m_port->push(_memWriteDataPkt);
		} else {
			CLASS_ERROR << "Cant push write data from bus to dmem";
		}
	}

	return false;
}

bool AXI4Bus::axi4BusReadRespHandler(acalsim::Tick _when, MemReadRespPacket* _memReadRespPkt) {
	std::string receiver = dynamic_cast<DMA*>(_memReadRespPkt->getReceiver()) ? "dma" : "cpu";

	auto m_port = this->getMasterPort(receiver + "2bus-rsp-m");
	if (m_port->isPushReady()) {
		m_port->push(_memReadRespPkt);
	} else {
		CLASS_ERROR << "Cant push read response from bus to " << receiver;
	}

	return false;
}
