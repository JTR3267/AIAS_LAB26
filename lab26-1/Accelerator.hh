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

#ifndef SRC_BASE_INCLUDE_ACCELERATOR_HH_
#define SRC_BASE_INCLUDE_ACCELERATOR_HH_

#include <string>

#include "ACALSim.hh"
#include "CommandPacket.hh"

using namespace acalsim;

class Accelerator : public CPPSimBase {
public:
	Accelerator(std::string name = "Accelerator") : CPPSimBase(name) { CLASS_INFO << "Constructing Accelerator..."; }
	~Accelerator() {}

	void handler(CommandPacket* cmdPkt);
	void tryProcessingCommand(Command* _cmd);
	void processCommand(Command* _cmd);
	void completeCommand();
	int  getProcessLatency();

private:
	int                  throughput = 16;  // The throughput of the MatMul accelerator is 16 MACs/cycle.
	std::queue<Command*> command_queue_;
	bool                 is_busy = false;
};

#endif  // SRC_BASE_INCLUDE_ACCELERATOR_HH_
