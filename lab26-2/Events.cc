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

#include "Events.hh"

void ComputationEvent::process() {
	LABELED_INFO("Cmd-" + std::to_string(this->cmd_id_)) << "[MatMulAccelerator] Computation is completed.";

	auto rc = top->getRecycleContainer();

	CompletionPacket*  comp_pkt    = rc->acquire<CompletionPacket>(&CompletionPacket::renew, this->cmd_id_);
	MatMulAccelerator* accelerator = dynamic_cast<MatMulAccelerator*>(this->sim_);

	std::string port_name = "MatMulAccelerator-" + std::to_string(this->src_id_) + "-m";

	if (accelerator->getMasterPort(port_name)->isPushReady()) {
		accelerator->getMasterPort(port_name)->push(comp_pkt);
		LABELED_INFO("Cmd-" + std::to_string(this->cmd_id_))
		    << "[MatMulAccelerator] Sends a response to CPU: Creates a CompletionPacket and sends to CPU.";
		accelerator->resetStatus();
	} else {
		LABELED_ERROR("MatMulAccelerator") << "MatMulAccelerator cannot push packet to cpu !";
	}
}

void ReceiveCompletionEvent::process() {
	CPU* cpu = dynamic_cast<CPU*>(this->sim_);
	cpu->receiveCompletion(this->cmd_id_);
}

void SendCommandEvent::process() { dynamic_cast<CPU*>(this->sim_)->issueCommand(); }