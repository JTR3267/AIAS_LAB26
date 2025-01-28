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

void CommandPacket::visit(Tick _when, SimModule& _module) {
	CLASS_ERROR << "void CommandPacket::visit(SimModule& module)is not implemented yet!";
}

<<<<<<<< HEAD:lab26-1/CommandPacket.cc
void CommandPacket::visit(Tick __acos, SimBase& _simulator) {
	LABELED_INFO("Cmd-" + std::to_string(this->command_.id_))
========
void CommandPacket::visit(Tick _when, SimBase& _simulator) {
	LABELED_INFO("Cmd-" + std::to_string(this->getCommandID()))
>>>>>>>> 67df5df (feat: merge lab26-3):lab26-3/CommandPacket.cc
	    << "[CommandPacket] visit() invokes Accelerator::handler(CommandPacket*).";

	// Generator handler()";
	dynamic_cast<Accelerator*>(&_simulator)->handler(this);
<<<<<<<< HEAD:lab26-1/CommandPacket.cc
}
========
}
>>>>>>>> 67df5df (feat: merge lab26-3):lab26-3/CommandPacket.cc
