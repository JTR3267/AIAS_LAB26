#include "MemPackets.hh"

#include "MemBank.hh"
#include "PE.hh"

void MemReqPacket::renew(uint32_t _addr, size_t _size, Mode _mode, uint8_t* _data_ptr, std::string _master_name) {
	this->acalsim::SimPacket::renew();
	this->tid_         = MemReqPacket::next_tid++;
	this->addr_        = _addr;
	this->size_        = _size;
	this->mode_        = _mode;
	this->data_ptr_    = _data_ptr;
	this->master_name_ = _master_name;
}

void MemReqPacket::visit(acalsim::Tick _when, acalsim::SimBase& _simulator) {
	if (auto mem_bank = dynamic_cast<MemBank*>(&_simulator)) { mem_bank->handlePkt(this); }
	acalsim::top->getRecycleContainer()->recycle(this);
}

void MemReadRespPacket::renew(acalsim::system_id_t _tid, uint8_t* _data_ptr) {
	this->acalsim::SimPacket::renew();
	this->tid_      = _tid;
	this->data_ptr_ = _data_ptr;
}

void MemReadRespPacket::visit(acalsim::Tick _when, acalsim::SimBase& _simulator) {
	if (auto pe = dynamic_cast<PE*>(&_simulator)) { pe->handlePkt(this); }
	acalsim::top->getRecycleContainer()->recycle(this);
}
