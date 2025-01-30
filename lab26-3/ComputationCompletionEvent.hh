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

#ifndef SRC_BASE_INCLUDE_COMPUTATIONEVENT_HH_
#define SRC_BASE_INCLUDE_COMPUTATIONEVENT_HH_

#include <functional>
#include <iostream>
#include <string>

#include "ACALSim.hh"
#include "Accelerator.hh"

using namespace acalsim;

class ComputationCompletionEvent : public SimEvent {
public:
	ComputationCompletionEvent() : SimEvent() {}
	~ComputationCompletionEvent() {}

	void process() override;
	void renew(Accelerator* _accl, uint32_t _cmd_id) {
		this->accl_  = _accl;
		this->cmd_id_ = _cmd_id;
	};
	uint32_t getCommandID() { return this->cmd_id_; };

private:
	Accelerator* accl_;
	uint32_t     cmd_id_;
};

#endif  // SRC_BASE_INCLUDE_COMPUTATIONEVENT_HH_
