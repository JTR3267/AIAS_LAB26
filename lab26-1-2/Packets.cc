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

#include "Packets.hh"

#include "CPU.hh"
#include "MatMulAccelerator.hh"

void CmdPacket::renew(std::shared_ptr<MatMulCommand> _cmd) {
	this->acalsim::SimPacket::renew();
	this->cmd_ = _cmd;
}

void CmdPacket::visit(acalsim::Tick _when, acalsim::SimBase& _sim) {
	if (auto mm_accel = dynamic_cast<MatMulAccelerator*>(&_sim)) {
		LABELED_INFO("CmdPacket") << "[Cmd-" << this->cmd_->id_ << "] visit() invokes MatMulAccelerator::recvCmd().";
		mm_accel->recvCmd(this->cmd_);
	}
	acalsim::top->getRecycleContainer()->recycle(this);
}

void RespPacket::renew(size_t _cmd_id) {
	this->acalsim::SimPacket::renew();
	this->cmd_id_ = _cmd_id;
}

void RespPacket::visit(acalsim::Tick _when, acalsim::SimBase& _sim) {
	if (auto cpu = dynamic_cast<CPU*>(&_sim)) {
		LABELED_INFO("RespPacket") << "[Cmd-" << this->cmd_id_ << "] visit() invokes CPU::completeResp().";
		cpu->completeResp(this->cmd_id_);
	}
	acalsim::top->getRecycleContainer()->recycle(this);
}
