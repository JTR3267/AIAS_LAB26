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

#include "Events.hh"

#include "CPU.hh"
#include "MatMulAccelerator.hh"

InjectRequestEvent::InjectRequestEvent() : acalsim::SimEvent("InjectRequestEvent") {}

void InjectRequestEvent::renew(CPU* _cpu, std::shared_ptr<MatMulCommand> _cmd) {
	this->acalsim::SimEvent::renew("InjectRequestEvent");
	this->cpu_ = _cpu;
	this->cmd_ = _cmd;
}

void InjectRequestEvent::process() { this->cpu_->issueCmd(this->cmd_); }

SendCmdEvent::SendCmdEvent() : acalsim::SimEvent("SendCmdEvent") {}

void SendCmdEvent::renew(MatMulAccelerator* _mm_accel, std::shared_ptr<MatMulCommand> _cmd) {
	this->acalsim::SimEvent::renew("SendCmdEvent");
	this->mm_accel_ = _mm_accel;
	this->cmd_      = _cmd;
}

void SendCmdEvent::process() { this->mm_accel_->recvCmd(this->cmd_); }

SendRespEvent::SendRespEvent() : acalsim::SimEvent("SendRespEvent") {}

void SendRespEvent::renew(CPU* _cpu, size_t _id) {
	this->acalsim::SimEvent::renew("SendRespEvent");
	this->cpu_ = _cpu;
	this->id_  = _id;
}

void SendRespEvent::process() { this->cpu_->processResp(this->id_); }

ProcessCmdEvent::ProcessCmdEvent() : acalsim::SimEvent("ProcessCmdEvent") {}

void ProcessCmdEvent::renew(MatMulAccelerator* _mm_accel) {
	this->acalsim::SimEvent::renew("ProcessCmdEvent");
	this->mm_accel_ = _mm_accel;
}

void ProcessCmdEvent::process() { this->mm_accel_->triggerNextCmd(); }

HandleRespEvent::HandleRespEvent() : acalsim::SimEvent("HandleRespEvent") {}

void HandleRespEvent::renew(CPU* _cpu, size_t _id) {
	this->acalsim::SimEvent::renew("HandleRespEvent");
	this->cpu_ = _cpu;
	this->id_  = _id;
}

void HandleRespEvent::process() { this->cpu_->completeResp(this->id_); }
