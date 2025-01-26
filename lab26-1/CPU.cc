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

#include "CPU.hh"

#include "Accelerator.hh"

void CPU::handler(CompletionPacket* compPkt) { receiveCompletion(); }

void CPU::issueCommand() {
	LABELED_INFO("Req-0") << "[CPU] Sends a request to Accelerator: Creates a CommandPacket and sends to Accelerator.";

	// Create a packet;
	auto pkt = new CommandPacket();
	// Setting local delay & remote delay
	Tick local_delay  = 0;
	Tick remote_delay = 0;
	// Push the CommandPacket packet to the SimChannel sender port
	this->sendPacketViaChannel("DSAccelerator", local_delay, remote_delay, (SimPacket*)pkt);
}

void CPU::receiveCompletion() {}
