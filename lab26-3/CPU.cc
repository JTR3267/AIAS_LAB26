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

#include "CPU.hh"

#include "Events.hh"
#include "MatMulAccelerator.hh"
#include "SoCSimTop.hh"

void CPU::init() {
	auto cmd          = CPU::genCmd();
	cmd->sender_name_ = this->getName();

	// Schedule InjectRequestEvent to trigger a command sending procedure during simulation
	auto event =
	    acalsim::top->getRecycleContainer()->acquire<InjectRequestEvent>(&InjectRequestEvent::renew, this, cmd);
	this->scheduleEvent(event, 0);
}

void CPU::cleanup() { CLASS_ASSERT(this->outstanding_id_set_.empty()); }

void CPU::issueCmd(std::shared_ptr<MatMulCommand> _cmd) {
	MatMulAccelerator* mm_accel          = static_cast<MatMulAccelerator*>(this->getDownStream("DSMatMulAccelerator"));
	acalsim::Tick      mmaccel_recv_tick = acalsim::top->getGlobalTick() + 5;

	// Push the Command to the shared command queue
	auto cmd_queue_ptr = std::dynamic_pointer_cast<SoCSimTop>(top)->getCmdQueuePtr();
	cmd_queue_ptr->run(0, &CmdQueue::push, _cmd);

	// Schedule SendCmdEvent into MatMulAccelerator to simulate receiving a notification
	auto event = acalsim::top->getRecycleContainer()->acquire<SendCmdEvent>(&SendCmdEvent::renew, mm_accel, _cmd->id_);
	auto event_pkt = acalsim::top->getRecycleContainer()->acquire<acalsim::ChannelEventPacket>(
	    &acalsim::ChannelEventPacket::renew, event, mmaccel_recv_tick);
	this->pushToMasterChannelPort("MatMulAccelerator", event_pkt);

	// Insert the command id into the outstanding set for completion check in the future
	this->outstanding_id_set_.insert(_cmd->id_);

	LABELED_INFO(this->getName()) << "[Cmd-" << _cmd->id_ << "] Sends a " << _cmd->toString()
	                              << " to MatMulAccelerator. Schedules a SendCmdEvent at Tick " << mmaccel_recv_tick
	                              << ".";
}

void CPU::processResp(size_t _id) {
	// Schedule a HandleRespEvent to model a two-cycle response processing delay
	auto event = acalsim::top->getRecycleContainer()->acquire<HandleRespEvent>(&HandleRespEvent::renew, this, _id);
	this->scheduleEvent(event, acalsim::top->getGlobalTick() + 2);

	LABELED_INFO(this->getName()) << "[Cmd-" << _id << "] Starts processing response.";
}

void CPU::completeResp(size_t _id) {
	CLASS_ASSERT(this->outstanding_id_set_.contains(_id));

	this->outstanding_id_set_.erase(_id);

	LABELED_INFO(this->getName()) << "[Cmd-" << _id << "] Response processing completed.";
}

std::shared_ptr<MatMulCommand> CPU::genCmd() {
	static unsigned int id_cnt = 0;
	static unsigned int r_seed = 1028;

	return std::make_shared<MatMulCommand>(MatMulCommand{.id_ = id_cnt++,
	                                                     .m_  = (size_t)1 << ((rand_r(&r_seed) % (unsigned int)4) + 3),
	                                                     .n_  = (size_t)1 << ((rand_r(&r_seed) % (unsigned int)4) + 3),
	                                                     .k_ = (size_t)1 << ((rand_r(&r_seed) % (unsigned int)4) + 3)});
}
