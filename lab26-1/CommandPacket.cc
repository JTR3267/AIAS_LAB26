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

#include "CommandPacket.hh"

#include "Accelerator.hh"

void CommandPacket::visit(Tick when, SimModule& module) {
	CLASS_ERROR << "void CommandPacket::visit(SimModule& module)is not implemented yet!";
}

void CommandPacket::visit(Tick when, SimBase& simulator) {
	LABELED_INFO("Req-0") << "[CommandPacket] visit() invokes Accelerator::handler(CommandPacket*).";

	// Generator handler()";
	dynamic_cast<Accelerator*>(&simulator)->handler(this);
}

Command* CommandPacket::getCommend() { return this->command; }
