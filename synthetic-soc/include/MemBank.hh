#ifndef SYNTHETIC_SOC_INCLUDE_MEMBANK_HH_
#define SYNTHETIC_SOC_INCLUDE_MEMBANK_HH_

#include <cstdint>
#include <functional>
#include <memory>
#include <string>

#include "ACALSim.hh"

class MemReqPacket;

class MemBank : public acalsim::CPPSimBase {
public:
	using addr_t = uint32_t;

public:
	MemBank(const std::string&            _name,
	        std::shared_ptr<uint8_t[]>    _mem_ptr,
	        addr_t                        _base_addr,
	        size_t                        _mem_size,
	        size_t                        _line_size,
	        std::function<addr_t(addr_t)> _addr_legalizer);

	void handlePkt(MemReqPacket* _pkt);

	static std::string getStandardizedName(size_t _idx) { return "MemBank-" + std::to_string(_idx); }

protected:
	void memRead(uint8_t* _dest_ptr, addr_t _addr, size_t _size) const;
	void memWrite(uint8_t* _src_ptr, addr_t _addr, size_t _size);
	bool checkBoundary(addr_t _addr, size_t _size) const;

private:
	std::shared_ptr<uint8_t[]> mem_ptr_   = nullptr;
	addr_t                     base_addr_ = 0;
	size_t                     mem_size_  = 0;
	size_t                     line_size_ = 0;

	std::function<addr_t(addr_t)> addr_legalizer_ = nullptr;
};

#endif  // SYNTHETIC_SOC_INCLUDE_MEMBANK_HH_
