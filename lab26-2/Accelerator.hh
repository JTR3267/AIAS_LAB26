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

#include <queue>
#include <string>

#include "ACALSim.hh"
using namespace acalsim;

#include "CommandPacket.hh"
#include "ComputationEvent.hh"

enum class Status { IDLE, BUSY };

class Accelerator : public CPPSimBase {
public:
	Accelerator(std::string _name = "Accelerator") : CPPSimBase(_name) {
		CLASS_INFO << "Constructing Accelerator...";
		this->m_port_ = this->addMasterPort("accelerator-m");
		this->s_port_ = this->addSlavePort("accelerator-s", 1);

		this->status_ = Status::IDLE;
	}
	~Accelerator() {}

	void step() final;

	void handler(CommandPacket* _cmd_pkt);
	void resetStatus() { this->status_ = Status::IDLE; }

	uint32_t getMatrixMulLatency(uint32_t _m, uint32_t _k, uint32_t _n) {
		uint64_t temp = static_cast<uint64_t>(2) * _m * _k * _n;
		temp /= top->getParameter<int>("System Config", "accelerator_throughput");
		return static_cast<uint32_t>(temp);
	}

private:
	// Hardware Connection
	acalsim::MasterPort* m_port_;
	acalsim::SlavePort*  s_port_;

	Status status_;
};

#endif  // SRC_BASE_INCLUDE_ACCELERATOR_HH_
