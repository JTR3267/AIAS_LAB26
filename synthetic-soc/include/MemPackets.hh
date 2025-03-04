#ifndef SYNTHETIC_SOC_INCLUDE_MEMPACKETS_HH_
#define SYNTHETIC_SOC_INCLUDE_MEMPACKETS_HH_

#include <atomic>
#include <cstdint>
#include <cstdlib>

#include "ACALSim.hh"

class MemReqPacket : public acalsim::SimPacket {
public:
	enum class Mode { UNDEFINED, READ, WRITE };

public:
	MemReqPacket() = default;

	void renew(uint32_t _addr, size_t _size, Mode _mode, uint8_t* _data_ptr, std::string _master_name);

	const acalsim::system_id_t& getTid() const { return this->tid_; }
	const uint32_t&             getAddr() const { return this->addr_; }
	const size_t&               getSize() const { return this->size_; }
	const Mode&                 getMode() const { return this->mode_; }
	uint8_t* const&             getDataPtr() const { return this->data_ptr_; }
	const std::string&          getMasterName() const { return this->master_name_; }

	void visit(acalsim::Tick _when, acalsim::SimBase& _simulator) override;
	void visit(acalsim::Tick _when, acalsim::SimModule& _module) override {}

private:
	acalsim::system_id_t tid_      = -1;
	uint32_t             addr_     = 0;
	size_t               size_     = 0;
	Mode                 mode_     = Mode::UNDEFINED;
	uint8_t*             data_ptr_ = nullptr;
	std::string          master_name_;

	inline static std::atomic<acalsim::system_id_t> next_tid = 0;
};

class MemReadRespPacket : public acalsim::SimPacket {
public:
	MemReadRespPacket() = default;

	void renew(acalsim::system_id_t _tid, uint8_t* _data_ptr);

	const acalsim::system_id_t& getTid() const { return this->tid_; }
	uint8_t* const&             getDataPtr() const { return this->data_ptr_; }

	void visit(acalsim::Tick _when, acalsim::SimBase& _simulator) override;
	void visit(acalsim::Tick _when, acalsim::SimModule& _module) override {}

private:
	acalsim::system_id_t tid_      = -1;
	uint8_t*             data_ptr_ = nullptr;
};

#endif  // SYNTHETIC_SOC_INCLUDE_MEMPACKETS_HH_
