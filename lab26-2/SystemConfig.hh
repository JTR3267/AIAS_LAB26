/*
 * Copyright 2025 Playlab/ACAL
 *
 * Licensed under the Apache License, Version 2.0 (the "License");
 * you may not use this file except in compliance with the License.
 * You may obtain a copy of the License at
 *
 * http://www.apache.org/licenses/LICENSE-2.0
 *
 * Unless required by applicable law or agreed to in writing, software
 * distributed under the License is distributed on an "AS IS" BASIS,
 * WITHOUT WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied.
 * See the License for the specific language governing permissions and
 * limitations under the License.
 */

#ifndef LAB26_2_SYSTEMCONFIG_HH_
#define LAB26_2_SYSTEMCONFIG_HH_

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

#endif