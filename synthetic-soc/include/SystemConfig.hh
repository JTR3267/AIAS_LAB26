#ifndef SYNTHETIC_SOC_INCLUDE_SYSTEMCONFIG_HH_
#define SYNTHETIC_SOC_INCLUDE_SYSTEMCONFIG_HH_

#include "ACALSim.hh"

class SoCConfig : public acalsim::SimConfig {
public:
	SoCConfig(const std::string& _name);
};

class WorkloadConfig : public acalsim::SimConfig {
public:
	WorkloadConfig(const std::string& _name);
};

#endif  // SYNTHETIC_SOC_INCLUDE_SYSTEMCONFIG_HH_
