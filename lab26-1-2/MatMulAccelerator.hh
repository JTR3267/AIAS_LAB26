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

#ifndef LAB26_1_2_MATMULACCELERATOR_HH_
#define LAB26_1_2_MATMULACCELERATOR_HH_

#include <memory>
#include <queue>
#include <string>

#include "ACALSim.hh"

class CPU;

struct MatMulCommand {
	size_t id_;
	size_t m_ = 0;
	size_t n_ = 0;
	size_t k_ = 0;

	std::string sender_name_;

	std::string toString() const;
};

class MatMulAccelerator : public acalsim::CPPSimBase {
public:
	MatMulAccelerator(std::string _name) : acalsim::CPPSimBase(_name) {}
	virtual ~MatMulAccelerator() = default;

	void init() override {}
	void cleanup() override {}

	void recvCmd(std::shared_ptr<MatMulCommand> _cmd);
	void processCmd(std::shared_ptr<MatMulCommand> _cmd);
	void triggerNextCmd();

protected:
	acalsim::Tick getMatMulLat(uint32_t _m, uint32_t _n, uint32_t _k) const;

private:
	std::queue<std::shared_ptr<MatMulCommand>> pending_cmd_queue_;

	uint32_t throughput_ = 16;  // The throughput of the MatMul accelerator is 16 MACs/cycle.
	bool     busy_       = false;
};

#endif  // LAB26_1_2_MATMULACCELERATOR_HH_
