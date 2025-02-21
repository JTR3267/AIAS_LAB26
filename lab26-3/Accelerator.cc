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
#include "CompletionEvent.hh"
#include "ComputationCompletionEvent.hh"
#include "TestSystemTop.hh"

void Accelerator::tryProcessingCommand(uint32_t _cmd_id) {
	if (this->status_ == Status::IDLE) {
		LABELED_INFO("Cmd-" + std::to_string(_cmd_id)) << "[" << this->getName() << "] tries to process the command.";
		this->processCommand(_cmd_id);

	} else if (this->status_ == Status::BUSY) {
		LABELED_INFO("Cmd-" + std::to_string(_cmd_id))
		    << "[" << this->getName() << "] tries to process the command. Failed => Pushes to command Queue.";
		this->notification_queue_.push(_cmd_id);
	} else {
		CLASS_ERROR << "Accelerator status is not define!";
	}
}

void Accelerator::processCommand(uint32_t _cmd_id) {
	LABELED_INFO("Cmd-" + std::to_string(_cmd_id)) << "[Accelerator] process the command";
	this->status_          = Status::BUSY;
	auto command_queue_ptr = std::dynamic_pointer_cast<TestSystemTop>(top)->getCommandQueuePtr();
	auto [command, _]      = command_queue_ptr->atomic_run(0, &CommandQueue::front, &CommandQueue::pop);

	uint32_t process_latency = this->getMatrixMulLatency(command.matrix_a_size_.height_, command.matrix_b_size_.height_,
	                                                     command.matrix_b_size_.width_);

	auto computeEvent = acalsim::top->getRecycleContainer()->acquire<ComputationCompletionEvent>();
	computeEvent->renew(this, _cmd_id);
	LABELED_INFO("Cmd-" + std::to_string(_cmd_id))
	    << "[" << this->getName() << "] Schedules ComputationCompletionEvent at Tick "
	    << acalsim::top->getGlobalTick() + process_latency << ".";
	this->scheduleEvent((acalsim::SimEvent*)computeEvent, acalsim::top->getGlobalTick() + process_latency);

	// Create a CompletionEvent & EventPacket
	auto completeEvent = acalsim::top->getRecycleContainer()->acquire<CompletionEvent>();
	auto cpu           = (CPU*)this->getUpStream("USCPU");
	completeEvent->renew(cpu, _cmd_id);
	// Setting local delay & remote delay
	Tick local_delay  = process_latency;
	Tick remote_delay = top->getParameter<acalsim::Tick>("System Config", "cpu_update_latency");
	// Push the CompletionEvent packet to the SimChannel sender port
	auto eventPkt = new EventPacket(completeEvent, top->getGlobalTick() + local_delay + remote_delay + 1);
	this->sendPacketViaChannel("USCPU", 0, 0, (SimPacket*)eventPkt);
}

void Accelerator::completeCommand(uint32_t _cmd_id) {
	LABELED_INFO("Cmd-" + std::to_string(_cmd_id))
	    << "[Accelerator] Sends a response to CPU: Creates a CompletionEvent and sends to CPU.";

	if (this->notification_queue_.empty()) {
		this->status_ == Status::IDLE;
	} else {
		uint32_t cmd_id = this->notification_queue_.front();
		this->notification_queue_.pop();
		this->processCommand(cmd_id);
	}
}

uint32_t Accelerator::getMatrixMulLatency(uint32_t _m, uint32_t _k, uint32_t _n) {
	uint64_t temp = static_cast<uint64_t>(2) * _m * _k * _n;
	temp /= top->getParameter<int>("System Config", "accelerator_throughput");
	return static_cast<uint32_t>(temp);
}
