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

#include "CommandPacket.hh"
#include "CompletionPacket.hh"
#include "SendCommandEvent.hh"

class CPU : public CPPSimBase {
public:
	CPU(std::string _name = "CPU", int _cmd_num = 5) : CPPSimBase(_name), cmd_num(_cmd_num) {
		CLASS_INFO << "Constructing CPU";
		this->m_port = this->addMasterPort("cpu-m");
		this->s_port = this->addSlavePort("cpu-s", 1);
	}
	~CPU() {}

	void handler(CompletionPacket* compPkt);
	void issueCommand();
	void sendCommandToInterface(Command cmd);

	void init() final;
	void step() final;
	void cleanup() final;

	void masterPortRetry(const std::string& portName) final;

private:
	// Hardware Connection
	acalsim::MasterPort* m_port;
	acalsim::SlavePort*  s_port;

	std::queue<Command>         cmd_queue;
	std::queue<Command>         if_queue;
	UnorderedRequestQueue<bool> comp_queue;

	int cmd_num;
};

#endif  // SRC_BASE_INCLUDE_CPU_HH_
