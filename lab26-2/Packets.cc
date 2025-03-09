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

#include "Packets.hh"

#include "MatMulAccelerator.hh"

void CommandPacket::visit(Tick _when, SimModule& _module) {
	CLASS_ERROR << "void CommandPacket::visit(SimModule& module)is not implemented yet!";
}

void CommandPacket::visit(Tick _when, SimBase& _simulator) {
	if (auto accelerator = dynamic_cast<MatMulAccelerator*>(&_simulator)) {
		LABELED_INFO("Cmd-" + std::to_string(this->getCmd().id_))
		    << "[CommandPacket] visit() invokes MatMulAccelerator::handler(CommandPacket*).";
		accelerator->handler(this);
	}
}

void CompletionPacket::visit(Tick _when, SimModule& _module) {
	CLASS_ERROR << "void CompletionPacket::visit(SimModule& module)is not implemented yet!";
}

void CompletionPacket::visit(Tick _when, SimBase& _simulator) {
	if (auto cpu = dynamic_cast<CPU*>(&_simulator)) {
		LABELED_INFO("Cmd-" + std::to_string(this->cmd_id_))
		    << "[CompletionPacket] visit() invokes CPU::handler(CompletionPacket*).";
		cpu->handler(this);
	}
}
