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

#include "Command.hh"

void CPU::init() {
	static unsigned int r_seed      = 1028;
	int                 start_index = 5 * this->index_;
	for (int i = start_index; i < start_index + top->getParameter<int>("System Config", "cpu_cmd_num"); i++) {
		uint32_t addr_a = (rand_r(&r_seed) >> 2) << 2;
		uint32_t addr_b = (rand_r(&r_seed) >> 2) << 2;
		uint32_t addr_c = (rand_r(&r_seed) >> 2) << 2;

		uint32_t m = (rand_r(&r_seed) % 8) * 2 + 2;
		uint32_t k = (rand_r(&r_seed) % 8) * 2 + 2;
		uint32_t n = (rand_r(&r_seed) % 8) * 2 + 2;

		CLASS_INFO << "Init command | id = " << i;

		Command cmd = {.id_            = i,
		               .matrix_a_addr_ = addr_a,
		               .matrix_a_size_ = {m, k},
		               .matrix_b_addr_ = addr_b,
		               .matrix_b_size_ = {k, n},
		               .matrix_c_addr_ = addr_c,
		               .matrix_c_size_ = {m, n}};

		this->cmd_queue_.push(cmd);
	}
	CLASS_INFO << "command queue size = " << std::to_string(this->cmd_queue_.size());
	auto              rc             = top->getRecycleContainer();
	SendCommandEvent* send_cmd_event = rc->acquire<SendCommandEvent>(&SendCommandEvent::renew, this);
	this->scheduleEvent(send_cmd_event,
	                    top->getGlobalTick() + top->getParameter<acalsim::Tick>("System Config", "cpu_cmd_gen_freq"));
}

void CPU::step() {
	for (auto s_port : this->s_ports_) {
		if (s_port.second->isPopValid()) {
			auto packet = s_port.second->pop();
			this->accept(acalsim::top->getGlobalTick(), *packet);
		}
	}
}

void CPU::cleanup() {
	bool correct = true;
	int  cmd_num = top->getParameter<int>("System Config", "cpu_cmd_num");
	for (int i = 0; i < cmd_num; i++) { correct |= this->completion_table_[i]; }

	if (correct) {
		CLASS_INFO << "All response is received. Simulation is correct";
	} else {
		CLASS_ERROR << "There is some response missed. Simulation is wrong";
	}
}

void CPU::handler(CompletionPacket* _comp_pkt) {
	int id = _comp_pkt->getCmdID();

	auto                    rc = top->getRecycleContainer();
	ReceiveCompletionEvent* receive_comp_event =
	    rc->acquire<ReceiveCompletionEvent>(&ReceiveCompletionEvent::renew, this, id);
	this->scheduleEvent(receive_comp_event,
	                    top->getGlobalTick() + top->getParameter<acalsim::Tick>("System Config", "cpu_update_latency"));
	top->getRecycleContainer()->recycle(_comp_pkt);
}

void CPU::masterPortRetry(const std::string& port_name) {
	if (!this->cmd_queue_.empty()) {
		if (!this->cmd_queue_.empty()) {
			auto              rc             = top->getRecycleContainer();
			SendCommandEvent* send_cmd_event = rc->acquire<SendCommandEvent>(&SendCommandEvent::renew, this);
			this->scheduleEvent(send_cmd_event, top->getGlobalTick() + top->getParameter<acalsim::Tick>(
			                                                               "System Config", "cpu_cmd_gen_freq"));
		}
	}
}

void CPU::issueCommand() {
	auto rc = top->getRecycleContainer();

	Command        cmd     = this->cmd_queue_.front();
	CommandPacket* cmd_pkt = rc->acquire<CommandPacket>(&CommandPacket::renew, cmd, this->index_);

	LABELED_INFO("Cmd-" + std::to_string(cmd_pkt->getCmd().id_))
	    << "[CPU] Sends a request to MatMulAccelerator: Creates a CommandPacket and sends to MatMulAccelerator.";

	auto m_port = this->getMasterPort(this->getName() + "-m");
	if (m_port->isPushReady()) {
		m_port->push(cmd_pkt);
		LABELED_INFO("Cmd-" + std::to_string(cmd_pkt->getCmd().id_))
		    << "[CPU] Successfully push the CommandPacket into MasterPort";
		this->completion_table_.insert(std::pair<int, bool>(cmd_pkt->getCmd().id_, false));
		this->cmd_queue_.pop();
	} else {
		LABELED_INFO("Cmd-" + std::to_string(cmd_pkt->getCmd().id_))
		    << "[CPU] Failed to push the CommandPacket into MasterPort";
	}
}

void CPU::receiveCompletion(int _cmd_id) {
	LABELED_INFO("Cmd-" + std::to_string(_cmd_id)) << "[CPU] Receives the completion response from MatMulAccelerator.";

	auto it = this->completion_table_.find(_cmd_id);
	if (it != this->completion_table_.end()) {
		bool is_already_resp = it->second;
		if (is_already_resp) {
			CLASS_ERROR << "There is duplicate response! | command id = " << std::to_string(_cmd_id);
		} else {
			it->second = true;
		}
	} else {
		CLASS_ERROR << "There is no corresponding request! | command id = " << std::to_string(_cmd_id);
	}
}