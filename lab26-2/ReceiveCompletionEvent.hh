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

#ifndef SRC_BASE_INCLUDE_RECEIVECOMPEVENT_HH_
#define SRC_BASE_INCLUDE_RECEIVECOMPEVENT_HH_

#include <functional>
#include <iostream>
#include <string>

#include "ACALSim.hh"

using namespace acalsim;

#include "CPU.hh"
#include "CompletionPacket.hh"

class ReceiveCompletionEvent : public SimEvent {
public:
	ReceiveCompletionEvent() {}
	ReceiveCompletionEvent(SimBase* _sim, int _cmd_id) : SimEvent(), sim_(_sim), cmd_id_(_cmd_id) {
		this->clearFlags(Managed);
	}
	~ReceiveCompletionEvent() {}

	void process() override;

	void renew(SimBase* _sim, int _cmd_id) {
		this->sim_    = _sim;
		this->cmd_id_ = _cmd_id;
	}

private:
	SimBase* sim_;
	int      cmd_id_;
};

#endif  // SRC_BASE_INCLUDE_RECEIVECOMPEVENT_HH_
