#include "MemBank.hh"

#include <cstring>

#include "MemPackets.hh"

MemBank::MemBank(const std::string&            _name,
                 std::shared_ptr<uint8_t[]>    _mem_ptr,
                 MemBank::addr_t               _base_addr,
                 size_t                        _mem_size,
                 size_t                        _line_size,
                 std::function<addr_t(addr_t)> _addr_legalizer)
    : acalsim::CPPSimBase(_name),
      mem_ptr_(_mem_ptr),
      base_addr_(_base_addr),
      mem_size_(_mem_size),
      line_size_(_line_size),
      addr_legalizer_(_addr_legalizer) {}

void MemBank::handlePkt(MemReqPacket* _pkt) {
	LABELED_ASSERT(this->checkBoundary(_pkt->getAddr(), _pkt->getSize()), this->getName());

	auto rc = acalsim::top->getRecycleContainer();

	switch (_pkt->getMode()) {
		case MemReqPacket::Mode::READ: {
			this->memRead(_pkt->getDataPtr(), _pkt->getAddr(), _pkt->getSize());

			auto resp_pkt =
			    rc->acquire<MemReadRespPacket>(&MemReadRespPacket::renew, _pkt->getTid(), _pkt->getDataPtr());
			this->pushToMasterChannelPort(_pkt->getMasterName() + "-M", resp_pkt);
		} break;

		case MemReqPacket::Mode::WRITE: {
			this->memWrite(_pkt->getDataPtr(), _pkt->getAddr(), _pkt->getSize());
		} break;

		default: break;
	}
}

void MemBank::memRead(uint8_t* _dest_ptr, MemBank::addr_t _addr, size_t _size) const {
	std::memcpy(_dest_ptr, this->mem_ptr_.get() + (_addr - this->base_addr_), _size);
}

void MemBank::memWrite(uint8_t* _src_ptr, addr_t _addr, size_t _size) {
	std::memcpy(this->mem_ptr_.get() + (_addr - this->base_addr_), _src_ptr, _size);
}

bool MemBank::checkBoundary(addr_t _addr, size_t _size) const {
	addr_t aligned_addr = this->addr_legalizer_(_addr);
	bool   gmem_check   = this->base_addr_ <= _addr && (_addr + _size - this->base_addr_) <= this->mem_size_;
	bool   bank_check   = aligned_addr <= _addr && _addr + _size <= aligned_addr + this->line_size_;
	return gmem_check && bank_check;
}
