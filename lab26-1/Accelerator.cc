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

#include "CPU.hh"
#include "CompletionPacket.hh"
#include "ComputationCompletionEvent.hh"

void Accelerator::handler(CommandPacket* _cmd_pkt) {
	this->tryProcessingCommand(_cmd_pkt->getCmd());
	top->getRecycleContainer()->recycle(_cmd_pkt);
}

void Accelerator::tryProcessingCommand(Command* _cmd) {
	if (this->status_ == Status::IDLE) {
		LABELED_INFO("Cmd-" + std::to_string(_cmd->id_)) << "[" << this->getName() << "] tries to process the command.";
		this->processCommand(_cmd);

	} else if (this->status_ == Status::BUSY) {
		LABELED_INFO("Cmd-" + std::to_string(_cmd->id_))
		    << "[" << this->getName() << "] tries to process the command. Failed => Pushes to command Queue.";
		this->command_queue_.push(*_cmd);
	} else {
		CLASS_ERROR << "Accelerator status is not define!";
	}
}
void Accelerator::processCommand(Command* _cmd) {
	LABELED_INFO("Cmd-" + std::to_string(_cmd->id_)) << "[Accelerator] process the command";
	this->status_ = Status::BUSY;

	uint32_t process_latency = this->getMatrixMulLatency(_cmd->matrix_a_size_.height_, _cmd->matrix_b_size_.height_,
	                                                     _cmd->matrix_b_size_.width_);

	auto event = acalsim::top->getRecycleContainer()->acquire<ComputationCompletionEvent>();
	event->renew(this, _cmd);
	LABELED_INFO("Cmd-" + std::to_string(_cmd->id_))
	    << "[" << this->getName() << "] Schedules ComputationCompletionEvent at Tick "
	    << acalsim::top->getGlobalTick() + process_latency << ".";
	this->scheduleEvent((acalsim::SimEvent*)event, acalsim::top->getGlobalTick() + process_latency);

	// Create a packet;
	auto              rc       = top->getRecycleContainer();
	CompletionPacket* comp_pkt = rc->acquire<CompletionPacket>(&CompletionPacket::renew, _cmd->id_);

	// Setting local delay & remote delay
	Tick local_delay  = 0;
	Tick remote_delay = process_latency + top->getParameter<acalsim::Tick>("System Config", "cpu_update_latency");
	// Push the CommandPacket packet to the SimChannel sender port
	this->sendPacketViaChannel("USCPU", local_delay, remote_delay, (SimPacket*)comp_pkt);
}

void Accelerator::completeCommand(uint32_t _cmd_id) {
	LABELED_INFO("Cmd-" + std::to_string(_cmd_id))
	    << "[Accelerator] Sends a response to CPU: Creates a CompletionPacket and sends to CPU.";

	if (this->command_queue_.empty()) {
		this->status_ == Status::IDLE;
	} else {
		Command cmd = this->command_queue_.front();
		this->command_queue_.pop();
		this->processCommand(&cmd);
	}
}
