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
#include "TestSystemTop.hh"

void Accelerator::handler(CommandPacket* _cmdPkt) { this->tryProcessingCommand(_cmdPkt->getCommandID()); }

void Accelerator::tryProcessingCommand(uint32_t _cmd_id) {
	if (this->status == Status::IDLE) {
		LABELED_INFO("Cmd-" + std::to_string(_cmd_id)) << "[" << this->getName() << "] tries to process the command.";
		this->processCommand(_cmd_id);

	} else if (this->status == Status::BUSY) {
		LABELED_INFO("Cmd-" + std::to_string(_cmd_id))
		    << "[" << this->getName() << "] tries to process the command. Failed => Pushes to command Queue.";
		this->notification_queue.push(_cmd_id);
	} else {
		CLASS_ERROR << "Accelerator status is not define!";
	}
}

void Accelerator::processCommand(uint32_t _cmd_id) {
	LABELED_INFO("Cmd-" + std::to_string(_cmd_id)) << "[Accelerator] process the command";
	this->status         = Status::BUSY;
	auto commandQueuePtr = std::dynamic_pointer_cast<TestSystemTop>(top)->getCommandQueuePtr();
	auto [command, _]    = commandQueuePtr->atomic_run(0, &CommandQueue::front, &CommandQueue::pop);

	uint32_t processLatency =
	    this->getMatrixMulLatency(command.matrixA_size.height, command.matrixB_size.height, command.matrixB_size.width);

	auto event = acalsim::top->getRecycleContainer()->acquire<ComputationCompletionEvent>();
	event->renew(this, _cmd_id);
	LABELED_INFO("Cmd-" + std::to_string(_cmd_id))
	    << "[" << this->getName() << "] Schedules ComputationCompletionEvent at Tick "
	    << acalsim::top->getGlobalTick() + processLatency << ".";
	this->scheduleEvent((acalsim::SimEvent*)event, acalsim::top->getGlobalTick() + processLatency);

	// Create a packet;
	auto pkt = new CompletionPacket(_cmd_id);
	// Setting local delay & remote delay
	Tick local_delay  = 0;
	Tick remote_delay = processLatency + dynamic_cast<CPU*>(this->getUpStream("USCPU"))->updateLatency;
	// Push the CommandPacket packet to the SimChannel sender port
	this->sendPacketViaChannel("USCPU", local_delay, remote_delay, (SimPacket*)pkt);
}

void Accelerator::completeCommand(uint32_t _cmd_id) {
	LABELED_INFO("Cmd-" + std::to_string(_cmd_id))
	    << "[Accelerator] Sends a response to CPU: Creates a CompletionPacket and sends to CPU.";

	if (this->notification_queue.empty()) {
		this->status == Status::IDLE;
	} else {
		uint32_t cmd_id = this->notification_queue.front();
		this->notification_queue.pop();
		this->processCommand(cmd_id);
	}
}

uint32_t Accelerator::getMatrixMulLatency(uint32_t _M, uint32_t _K, uint32_t _N) {
	uint64_t temp = static_cast<uint64_t>(2) * _M * _K * _N;
	temp /= this->throughput;
	return static_cast<uint32_t>(temp);
}
