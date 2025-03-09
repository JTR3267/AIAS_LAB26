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

#ifndef LAB26_3_SOCSIMTOP_HH_
#define LAB26_3_SOCSIMTOP_HH_

#include "ACALSim.hh"
using namespace acalsim;

// Step 1 include header files of the simulator classes
#include "MatMulAccelerator.hh"

class CmdQueue {
public:
	CmdQueue() {}
	~CmdQueue() {}

	std::shared_ptr<MatMulCommand> front() { return this->cmd_queue_.front(); }

	int push(const std::shared_ptr<MatMulCommand>& _cmd) {
		this->cmd_queue_.push(_cmd);
		return 0;
	}

	int pop() {
		this->cmd_queue_.pop();
		return 0;
	}

private:
	std::queue<std::shared_ptr<MatMulCommand>> cmd_queue_;
};

// Step 2. Inherit SimTop to create your own top-level simulation class
class SoCSimTop : public acalsim::SimTop {
public:
	SoCSimTop()          = default;
	virtual ~SoCSimTop() = default;

	void                                                preSimInitSetup() override;
	void                                                registerSimulators() override;
	std::shared_ptr<acalsim::SharedContainer<CmdQueue>> getCmdQueuePtr();

private:
	std::shared_ptr<acalsim::SharedContainer<CmdQueue>> cmdQueuePtr;
};

#endif  // LAB26_3_SOCSIMTOP_HH_
