#ifndef LAB26_HW2_CFU_HH_
#define LAB26_HW2_CFU_HH_

#include <string>

#include "ACALSim.hh"
#include "CFUPacket.hh"

class CFU : public acalsim::CPPSimBase {
public:
	CFU(std::string _name);

	virtual ~CFU() {}

	void cfuProcessInstr(acalsim::Tick _when, CPU2CFUPacket* packet);

	void step() final;
};

#endif
