/*
 * Copyright 2025 Playlab/ACAL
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

#include <sstream>

#include "CPU.hh"
#include "Events.hh"
#include "Packets.hh"

void MatMulAccelerator::recvCmd(std::shared_ptr<MatMulCommand> _cmd) {
	if (!this->busy_) {
		LABELED_INFO(this->getName()) << "[Cmd-" << _cmd->id_ << "] Receives the command and invokes processCmd().";
		this->processCmd(_cmd);
	} else {
		LABELED_INFO(this->getName()) << "[Cmd-" << _cmd->id_
		                              << "] Receives the command and pushes to pending_cmd_queue_.";

		// No event is scheduled for this command
		// A future operation should make this command continue to be processed
		this->pending_cmd_queue_.push(_cmd);
	}
}

void MatMulAccelerator::processCmd(std::shared_ptr<MatMulCommand> _cmd) {
	this->busy_ = true;

	acalsim::Tick matmul_delay = this->getMatMulLat(_cmd->m_, _cmd->n_, _cmd->k_);
	acalsim::Tick matmul_comp  = acalsim::top->getGlobalTick() + matmul_delay;

	LABELED_INFO(this->getName()) << "[Cmd-" << _cmd->id_ << "] Start processing for " << matmul_delay
	                              << " cycles. Schedules a ProcessCmdEvent at Tick " << matmul_comp
	                              << ". Sends a RespPacket with local-delay = " << matmul_delay
	                              << " and remote-delay = 2.";

	// Schedule a ProcessCmdEvent to update the state of MatMulAccelerator and start processing a pending command
	auto mmaccel_event = acalsim::top->getRecycleContainer()->acquire<ProcessCmdEvent>(&ProcessCmdEvent::renew, this);
	this->scheduleEvent(mmaccel_event, matmul_comp);

	// Send a RespPacket to CPU with a N-cycle matmul computation delay in MatMulAccelerator and a 2-cycle response
	// handling delay in CPU
	auto pkt = acalsim::top->getRecycleContainer()->acquire<RespPacket>(&RespPacket::renew, _cmd->id_);
	this->sendPacketViaChannel(_cmd->sender_name_, matmul_delay, 2, pkt);
}

void MatMulAccelerator::triggerNextCmd() {
	if (this->pending_cmd_queue_.empty()) {
		this->busy_ = false;
	} else {
		// Continue the execution flow of a pending command
		auto cmd = this->pending_cmd_queue_.front();
		this->pending_cmd_queue_.pop();
		this->processCmd(cmd);
	}
}

acalsim::Tick MatMulAccelerator::getMatMulLat(uint32_t _m, uint32_t _n, uint32_t _k) const {
	auto ceil_devide = [](uint64_t _a, uint32_t _b) { return (_a + _b - 1) / _b; };
	return ceil_devide(static_cast<uint64_t>(_k) * _m * _n, this->throughput_);
}

std::string MatMulCommand::toString() const {
	std::stringstream ss;
	ss << "MatMulCommand {ID=" << this->id_ << ", M=" << this->m_ << ", N=" << this->n_ << ", K=" << this->k_ << "}";
	return ss.str();
}
