/*
 * Copyright 2023-2024 Playlab/ACAL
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

#ifndef SRC_BASE_INCLUDE_CPU_HH_
#define SRC_BASE_INCLUDE_CPU_HH_

#include <string>

#include "ACALSim.hh"
using namespace acalsim;

#include <unordered_map>

#include "CommandPacket.hh"
#include "CompletionPacket.hh"
#include "ReceiveCompletionEvent.hh"
#include "SendCommandEvent.hh"

class CPU : public CPPSimBase {
public:
	CPU(std::string _name = "CPU") : CPPSimBase(_name) {
		CLASS_INFO << "Constructing CPU";
		this->m_port_ = this->addMasterPort("cpu-m");
		this->s_port_ = this->addSlavePort("cpu-s", 1);
	}
	~CPU() {}

	void handler(CompletionPacket* compPkt);
	void issueCommand();
	void receiveCompletion(int _cmd_id);

	void init() final;
	void step() final;
	void cleanup() final;

	void masterPortRetry(const std::string& portName) final;

private:
	// Hardware Connection
	acalsim::MasterPort* m_port_;
	acalsim::SlavePort*  s_port_;

	std::queue<Command>           cmd_queue_;
	std::unordered_map<int, bool> completion_table_;
};

#endif  // SRC_BASE_INCLUDE_CPU_HH_
