#ifndef LAB26_HW1_AXI4BUS_HH_
#define LAB26_HW1_AXI4BUS_HH_

#include <string>

#include "ACALSim.hh"
#include "MemPacket.hh"

enum BurstMode { FIXED, INCR };

class AXI4Bus : public acalsim::CPPSimBase {
public:
	AXI4Bus(std::string _name, size_t _busWidth, BurstMode _burstMode);

	virtual ~AXI4Bus() {}

	bool axi4BusReadReqHandler(acalsim::Tick _when, MemReadReqPacket* _memReadReqPkt);

	bool axi4BusWriteReqHandler(acalsim::Tick _when, MemWriteReqPacket* _memWriteReqPkt, std::string _sender);

	bool axi4BusWriteDataHandler(acalsim::Tick _when, MemWriteDataPacket* _memWriteDataPkt, std::string _sender);

	bool axi4BusReadRespHandler(acalsim::Tick _when, MemReadRespPacket* _memReadRespPkt);

	BurstMode getBurstMode() { return this->burstMode; }

	void step() final;

private:
	size_t              busWidth;
	BurstMode           burstMode;
	std::string         cpuWriteDest;
	MemWriteDataPacket* cpuWriteData;
};

#endif
