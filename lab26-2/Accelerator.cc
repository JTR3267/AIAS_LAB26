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

#include "Accelerator.hh"

void Accelerator::step() {
	if (this->s_port->isPopValid() && this->status == Status::IDLE) {
		auto packet = this->s_port->pop();
		this->accept(acalsim::top->getGlobalTick(), *packet);
		this->status = Status::BUSY;
	}
}

void Accelerator::handler(CommandPacket* cmdPkt) {
	Command& cmd = cmdPkt->getCmd();
	LABELED_INFO("Cmd-" + std::to_string(cmd.id)) << "[Accelerator] receives CommandPacket from CPU.";
	LABELED_INFO("Cmd-" + std::to_string(cmd.id)) << "[Accelerator] process the command.";
	uint32_t latency =
	    this->getMatrixMulLatency(cmd.matrixA_size.hight, cmd.matrixB_size.hight, cmd.matrixB_size.width);

	auto              rc         = top->getRecycleContainer();
	ComputationEvent* compuEvent = rc->acquire<ComputationEvent>(&ComputationEvent::renew, this, cmd.id);

	this->schedule(compuEvent, top->getGlobalTick() + latency);
	LABELED_INFO("Cmd-" + std::to_string(cmd.id))
	    << "[Accelerator] schedules the ComputationEvent at Tick = " << std::to_string(top->getGlobalTick() + latency)
	    << ".";
	rc->recycle(cmdPkt);
}
