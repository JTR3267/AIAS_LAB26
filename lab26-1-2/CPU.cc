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
#include "Packets.hh"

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
	// Send a CmdPacket to MatMulAccelerator with a 4-cycle command generation delay in CPU
	auto pkt = acalsim::top->getRecycleContainer()->acquire<CmdPacket>(&CmdPacket::renew, _cmd);
	this->sendPacketViaChannel("MatMulAccelerator", 4, 0, pkt);

	// Insert the command id into the outstanding set for completion check in the future
	this->outstanding_id_set_.insert(_cmd->id_);

	LABELED_INFO(this->getName()) << "[Cmd-" << _cmd->id_ << "] Sends a CmdPacket with " << _cmd->toString()
	                              << " to MatMulAccelerator.";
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
