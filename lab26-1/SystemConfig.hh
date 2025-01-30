
#include "ACALSim.hh"

class SystemConfig : public SimConfig {
public:
	SystemConfig(const std::string& _name) : SimConfig(_name) {
		// Add Parameter in SimConfig via SimConfig::addParameter()
		this->addParameter<int>("cpu_cmd_num", 5, ParamType::INT);
		this->addParameter<acalsim::Tick>("cpu_cmd_gen_freq", 4, ParamType::TICK);
		this->addParameter<int>("accelerator_throughput", 16, ParamType::INT);
		// this->addParameter<acalsim::Tick>("transmission_latency", 1,ParamType::TICK); //use simchannel cost 1 tick
		this->addParameter<acalsim::Tick>("cpu_update_latency", 2, ParamType::TICK);
	}

	~SystemConfig() {}

	// Parse User Defined Parameter (ParamType::USER_DEFINED)
	void parseParametersUserDefined(const std::string& _param_name, const json& _param_value) override {}
};