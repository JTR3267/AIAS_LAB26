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

#include "CommandPacket.hh"
#include "SendCommandEvent.hh"
#include "TestSystemTop.hh"
#include "common.hh"

void CPU::init() {
	static unsigned int r_seed    = 1028;
	Tick                rand_tick = 0;
	this->comp_record             = std::vector<bool>(this->cmd_num, false);
	for (int i = 0; i < this->cmd_num; i++) {
		uint32_t addrA = (rand_r(&r_seed) >> 2) << 2;
		uint32_t addrB = (rand_r(&r_seed) >> 2) << 2;
		uint32_t addrC = (rand_r(&r_seed) >> 2) << 2;

		uint32_t M = (rand_r(&r_seed) % 8) * 2 + 2;
		uint32_t K = (rand_r(&r_seed) % 8) * 2 + 2;
		uint32_t N = (rand_r(&r_seed) % 8) * 2 + 2;

		CLASS_INFO << "Init command | id = " << i;

		Command cmd = {.matrixA_addr = addrA,
		               .matrixA_size = {M, K},
		               .matrixB_addr = addrB,
		               .matrixB_size = {K, N},
		               .matrixC_addr = addrC,
		               .matrixC_size = {M, N}};
		cmd_queue.push(i);
		rand_tick += 4;
		SendCommandEvent* sendCmdEvent = new SendCommandEvent(this, cmd);
		this->schedule(sendCmdEvent, top->getGlobalTick() + rand_tick);
	}
	CLASS_INFO << "command queue size = " << std::to_string(this->cmd_queue.size());
}

void CPU::cleanup() {
	bool correct = true;

	for (int i = 0; i < this->comp_record.size(); i++) { correct |= this->comp_record.at(i); }

	if (correct) {
		CLASS_INFO << "All response is received. Simulation is correct";
	} else {
		CLASS_ERROR << "There is some response missed. Simulation is wrong";
	}
}

void CPU::handler(CompletionPacket* _compPkt) { this->receiveCompletion(_compPkt->getCommandID()); }

void CPU::issueCommand(const Command& _cmd) {
	uint32_t cmd_id = cmd_queue.front();
	LABELED_INFO("Cmd-" + std::to_string(cmd_id))
	    << "[CPU] Sends a request to Accelerator: Creates a CommandPacket and sends to Accelerator.";

	auto commandQueuePtr = std::dynamic_pointer_cast<TestSystemTop>(top)->getCommandQueuePtr();
	commandQueuePtr->run(0, &CommandQueue::push, _cmd);
	// Create a packet;
	auto pkt = new CommandPacket(cmd_id);
	// Setting local delay & remote delay
	Tick local_delay  = 0;
	Tick remote_delay = 0;
	// Push the CommandPacket packet to the SimChannel sender port
	this->sendPacketViaChannel("DSAccelerator", local_delay, remote_delay, pkt);

	this->cmd_queue.pop();
}

void CPU::receiveCompletion(int _cmd_id) {
	LABELED_INFO("Cmd-" + std::to_string(_cmd_id)) << "[CPU] Receives the completion response from Accelerator.";
	this->comp_record[_cmd_id] = true;
}
