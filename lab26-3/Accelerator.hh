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
using namespace acalsim;

#include "CommandPacket.hh"

enum class Status { IDLE, BUSY };

class Accelerator : public CPPSimBase {
public:
	Accelerator(std::string _name = "Accelerator") : CPPSimBase(_name) { CLASS_INFO << "Constructing Accelerator..."; }
	~Accelerator() {}

	void     handler(CommandPacket* _cmd_pkt);
	void     tryProcessingCommand(uint32_t _cmd_id);
	void     processCommand(uint32_t _cmd_id);
	void     completeCommand(uint32_t _cmd_id);
	uint32_t getMatrixMulLatency(uint32_t _m, uint32_t _k, uint32_t _n);

private:
	int                  throughput_ = 16;  // The throughput of the MatMul accelerator is 16 MACs/cycle.
	std::queue<uint32_t> notification_queue_;
	Status               status_ = Status::IDLE;
};

#endif  // SRC_BASE_INCLUDE_ACCELERATOR_HH_
