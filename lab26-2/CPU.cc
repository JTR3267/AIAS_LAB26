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

#include "CPU.hh"

#include <cstdlib>

void CPU::init() {
	static unsigned int r_seed = 1028;

	for (int i = 0; i < this->cmd_num; i++) {
		uint32_t addrA = (rand_r(&r_seed) >> 2) << 2;
		uint32_t addrB = (rand_r(&r_seed) >> 2) << 2;
		uint32_t addrC = (rand_r(&r_seed) >> 2) << 2;

		uint32_t M = (rand_r(&r_seed) % 8) * 2 + 2;
		uint32_t K = (rand_r(&r_seed) % 8) * 2 + 2;
		uint32_t N = (rand_r(&r_seed) % 8) * 2 + 2;

		CLASS_INFO << "Init command | id = " << i;

		Command cmd = {.id           = i,
		               .matrixA_addr = addrA,
		               .matrixA_size = {M, K},
		               .matrixB_addr = addrB,
		               .matrixB_size = {K, N},
		               .matrixC_addr = addrC,
		               .matrixC_size = {M, N}};

		cmd_queue.push(cmd);
	}
	CLASS_INFO << "command queue size = " << std::to_string(this->cmd_queue.size());
	Command cmd = this->cmd_queue.front();
	this->cmd_queue.pop();
	SendCommandEvent* sendCmdEvent = new SendCommandEvent(this, cmd);
	this->scheduleEvent(sendCmdEvent, top->getGlobalTick() + 4);
}

void CPU::step() {
	if (this->s_port->isPopValid()) {
		auto packet = this->s_port->pop();
		this->accept(acalsim::top->getGlobalTick(), *packet);
	}
}

void CPU::cleanup() {
	bool correct = true;

	for (int i = 0; i < this->cmd_num; i++) { correct |= this->comp_queue.get(i); }

	if (correct) {
		CLASS_INFO << "All response is received. Simulation is correct";
	} else {
		CLASS_ERROR << "There is some response missed. Simulation is wrong";
	}
}

void CPU::sendCommandToInterface(Command cmd) { this->if_queue.push(cmd); }

void CPU::handler(CompletionPacket* compPkt) {
	int id = compPkt->getCommandID();

	LABELED_INFO("Cmd-" + std::to_string(id)) << "[CPU] Receives the completion response from Accelerator.";

	if (this->comp_queue.contains(id)) {
		bool isAlreadyResp = this->comp_queue.get(id);
		if (isAlreadyResp) {
			CLASS_ERROR << "There is duplicate response! | command id = " << std::to_string(id);
		} else {
			this->comp_queue.remove(id);
			this->comp_queue.add(id, true);
		}
	} else {
		CLASS_ERROR << "There is no corresponding request! | command id = " << std::to_string(id);
	}
}

void CPU::masterPortRetry(const std::string& portName) {
	if (!this->if_queue.empty()) { this->issueCommand(); }
}

void CPU::issueCommand() {
	if (!this->if_queue.empty()) {
		Command        if_cmd = this->if_queue.front();
		CommandPacket* cmdPkt = new CommandPacket(if_cmd);

		LABELED_INFO("Cmd-" + std::to_string(cmdPkt->getCmd().id))
		    << "[CPU] Sends a request to Accelerator: Creates a CommandPacket and sends to Accelerator.";

		if (this->m_port->isPushReady()) {
			LABELED_ASSERT_MSG(this->m_port->push(cmdPkt), this->getName(),
			                   "Failed to push the CommandPacket to the OutPort.");
			LABELED_INFO("Cmd-" + std::to_string(cmdPkt->getCmd().id))
			    << "[CPU] Successfully push the CommandPacket into MasterPort";
			this->comp_queue.add(cmdPkt->getCmd().id, false);
			this->if_queue.pop();
			if (!this->cmd_queue.empty()) {
				Command cmd = this->cmd_queue.front();
				this->cmd_queue.pop();
				SendCommandEvent* sendCmdEvent = new SendCommandEvent(this, cmd);
				this->scheduleEvent(sendCmdEvent, top->getGlobalTick() + 4);
			}
		} else {
			LABELED_INFO("Cmd-" + std::to_string(cmdPkt->getCmd().id))
			    << "[CPU] Failed to push the CommandPacket into MasterPort";
		}
	}
}
