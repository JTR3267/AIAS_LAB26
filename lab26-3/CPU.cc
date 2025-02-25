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

#include "Accelerator.hh"
#include "Common.hh"
#include "InjectRequestEvent.hh"
#include "SendCommandEvent.hh"
#include "TestSystemTop.hh"

void CPU::init() {
	static unsigned int r_seed  = 1028;
	Tick                tick    = 0;
	int                 cmd_num = top->getParameter<int>("System Config", "cpu_cmd_num");
	this->comp_record_          = std::vector<bool>(cmd_num, false);
	for (int i = 0; i < cmd_num; i++) {
		uint32_t addr_a = (rand_r(&r_seed) >> 2) << 2;
		uint32_t addr_b = (rand_r(&r_seed) >> 2) << 2;
		uint32_t addr_c = (rand_r(&r_seed) >> 2) << 2;

		uint32_t m = (rand_r(&r_seed) % 8) * 2 + 2;
		uint32_t k = (rand_r(&r_seed) % 8) * 2 + 2;
		uint32_t n = (rand_r(&r_seed) % 8) * 2 + 2;

		CLASS_INFO << "Init command | id = " << i;

		Command cmd = {.matrix_a_addr_ = addr_a,
		               .matrix_a_size_ = {m, k},
		               .matrix_b_addr_ = addr_b,
		               .matrix_b_size_ = {k, n},
		               .matrix_c_addr_ = addr_c,
		               .matrix_c_size_ = {m, n}};
		cmd_queue_.push(i);
		tick += top->getParameter<acalsim::Tick>("System Config", "cpu_cmd_gen_freq");
		InjectRequestEvent* send_cmd_event = new InjectRequestEvent(this, cmd);
		this->schedule(send_cmd_event, top->getGlobalTick() + tick);
	}
	CLASS_INFO << "command queue size = " << std::to_string(this->cmd_queue_.size());
}

void CPU::cleanup() {
	bool correct = true;

	for (int i = 0; i < this->comp_record_.size(); i++) { correct |= this->comp_record_.at(i); }

	if (correct) {
		CLASS_INFO << "All response is received. Simulation is correct";
	} else {
		CLASS_ERROR << "There is some response missed. Simulation is wrong";
	}
}

void CPU::issueCommand(const Command& _cmd) {
	uint32_t cmd_id = cmd_queue_.front();
	LABELED_INFO("Cmd-" + std::to_string(cmd_id))
	    << "[CPU] Sends a request to Accelerator: Creates a SendCommandEvent and sends to Accelerator.";

	auto cmd_queue_ptr = std::dynamic_pointer_cast<TestSystemTop>(top)->getCommandQueuePtr();
	cmd_queue_ptr->run(0, &CommandQueue::push, _cmd);
	// Create a SendCommandEvent & EventPacket
	auto event = acalsim::top->getRecycleContainer()->acquire<SendCommandEvent>();
	auto accl  = (Accelerator*)this->getDownStream("DSAccelerator");
	event->renew(accl, cmd_id);
	// Setting local delay & remote delay
	Tick local_delay  = 0;
	Tick remote_delay = 0;
	// Push the SendCommandEvent packet to the SimChannel sender port
	auto eventPkt = new EventPacket(event, top->getGlobalTick() + 1);
	this->sendPacketViaChannel("DSAccelerator", local_delay, remote_delay, eventPkt);

	this->cmd_queue_.pop();
}

void CPU::receiveCompletion(int _cmd_id) {
	LABELED_INFO("Cmd-" + std::to_string(_cmd_id)) << "[CPU] Receives the completion response from Accelerator.";
	this->comp_record_[_cmd_id] = true;
}
