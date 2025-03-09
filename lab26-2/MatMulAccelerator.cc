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

#include "MatMulAccelerator.hh"

void MatMulAccelerator::step() {
	for (auto s_port : this->s_ports_) {
		if (s_port.second->isPopValid() && this->status_ == Status::IDLE) {
			auto packet = s_port.second->pop();
			this->accept(acalsim::top->getGlobalTick(), *packet);
			this->status_ = Status::BUSY;
		}
	}
}

void MatMulAccelerator::handler(CommandPacket* _cmd_pkt) {
	Command& cmd = _cmd_pkt->getCmd();
	LABELED_INFO("Cmd-" + std::to_string(cmd.id_)) << "[MatMulAccelerator] receives CommandPacket from CPU.";
	LABELED_INFO("Cmd-" + std::to_string(cmd.id_)) << "[MatMulAccelerator] process the command.";
	uint32_t latency =
	    this->getMatrixMulLatency(cmd.matrix_a_size_.height_, cmd.matrix_b_size_.height_, cmd.matrix_b_size_.width_);

	auto              rc = top->getRecycleContainer();
	ComputationEvent* compu_event =
	    rc->acquire<ComputationEvent>(&ComputationEvent::renew, this, cmd.id_, _cmd_pkt->getSrcId());

	this->schedule(compu_event, top->getGlobalTick() + latency);
	LABELED_INFO("Cmd-" + std::to_string(cmd.id_)) << "[MatMulAccelerator] schedules the ComputationEvent at Tick = "
	                                               << std::to_string(top->getGlobalTick() + latency) << ".";
	rc->recycle(_cmd_pkt);
}
