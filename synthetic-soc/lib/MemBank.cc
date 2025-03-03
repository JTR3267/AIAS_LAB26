#include "MemBank.hh"

#include <cstring>

MemBank::MemBank(const std::string&            _name,
                 uint8_t*                      _mem_ptr,
                 MemBank::addr_t               _base_addr,
                 size_t                        _mem_size,
                 std::function<addr_t(addr_t)> _addr_legalizer)
    : acalsim::CPPSimBase(_name),
      mem_ptr_(_mem_ptr),
      base_addr_(_base_addr),
      mem_size_(_mem_size),
      addr_legalizer_(_addr_legalizer) {}

void MemBank::memRead(uint8_t* _dest_ptr, MemBank::addr_t _addr, size_t _size) const {
	std::memcpy(_dest_ptr, this->mem_ptr_ + (_addr - this->base_addr_), _size);
}

void MemBank::memWrite(uint8_t* _src_ptr, addr_t _addr, size_t _size) {
	std::memcpy(this->mem_ptr_ + (_addr - this->base_addr_), _src_ptr, _size);
}

bool MemBank::checkBoundary(addr_t _addr, size_t _size) const {
	return this->base_addr_ <= _addr && (_addr + _size - this->base_addr_) < this->mem_size_;
}
