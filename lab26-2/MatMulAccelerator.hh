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

#ifndef LAB26_2_MATMULACCELERATOR_HH_
#define LAB26_2_MATMULACCELERATOR_HH_

#include <queue>
#include <string>

#include "ACALSim.hh"
using namespace acalsim;

#include "Events.hh"
#include "Packets.hh"

enum class Status { IDLE, BUSY };

class MatMulAccelerator : public CPPSimBase {
public:
	MatMulAccelerator(std::string _name = "MatMulAccelerator") : CPPSimBase(_name) {
		CLASS_INFO << "Constructing MatMulAccelerator...";

		for (int i = 0; i < 4; i++) { this->addMasterPort("MatMulAccelerator-" + std::to_string(i) + "-m"); }

		this->addSlavePort("MatMulAccelerator-s", 1);

		this->status_ = Status::IDLE;
	}
	~MatMulAccelerator() {}

	void step() final;

	void handler(CommandPacket* _cmd_pkt);
	void resetStatus() { this->status_ = Status::IDLE; }

	uint32_t getMatrixMulLatency(uint32_t _m, uint32_t _k, uint32_t _n) {
		uint64_t temp = static_cast<uint64_t>(2) * _m * _k * _n;
		temp /= top->getParameter<int>("System Config", "accelerator_throughput");
		return static_cast<uint32_t>(temp);
	}

private:
	Status status_;
};

#endif
