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
	CPU(std::string name_ = "CPU") : CPPSimBase(name_) { CLASS_INFO << "Constructing CPU"; }
	~CPU() {}

	void          init();
	void          cleanup();
	void          handler(CompletionPacket* _comp_pkt);
	void          issueCommand();
	void          receiveCompletion(int _cmd_id);
	acalsim::Tick update_latency_ = 2;  // The CPU requires two cycles to update its internal state after receiving a
	                                    // response (or notification) from the MatMul accelerator.

private:
	std::queue<Command> cmd_queue_;
	std::vector<bool>   comp_record_;
	int                 cmd_num_ = 5;
};

#endif  // SRC_BASE_INCLUDE_CPU_HH_
