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

#include "ComputationEvent.hh"

void ComputationEvent::process() {
	CLASS_INFO << "Computation is completed | command id = " << this->cmd_id;

	CompletionPacket* compPkt     = new CompletionPacket(this->cmd_id);
	Accelerator*      accelerator = dynamic_cast<Accelerator*>(this->sim);

	if (accelerator->getMasterPort("accelerator-m")->isPushReady()) {
		LABELED_ASSERT_MSG(accelerator->getMasterPort("accelerator-m")->push(compPkt), accelerator->getName(),
		                   "Failed to push the CompletionPacket to the OutPort.");
		CLASS_INFO << "Accelerator send completion packet to cpu | command id = " << this->cmd_id;
		accelerator->resetStatus();
	} else {
		LABELED_ERROR("Accelerator") << "Accelerator cannot push packet to cpu !";
	}
}
