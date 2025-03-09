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

#ifndef LAB26_2_EVENTS_HH_
#define LAB26_2_EVENTS_HH_

#include <functional>
#include <iostream>
#include <string>

#include "ACALSim.hh"

using namespace acalsim;

#include "CPU.hh"
#include "MatMulAccelerator.hh"
#include "Packets.hh"

class ComputationEvent : public SimEvent {
public:
	ComputationEvent() {}
	ComputationEvent(SimBase* _sim, int _cmd_id, int _src_id)
	    : SimEvent(), sim_(_sim), cmd_id_(_cmd_id), src_id_(_src_id) {
		this->clearFlags(Managed);
	}
	~ComputationEvent() {}

	void process() override;

	void renew(SimBase* _sim, int _cmd_id, int _src_id) {
		this->sim_    = _sim;
		this->cmd_id_ = _cmd_id;
		this->src_id_ = _src_id;
	}

private:
	SimBase* sim_;
	int      cmd_id_;
	int      src_id_;
};

class SendCommandEvent : public SimEvent {
public:
	SendCommandEvent() {}
	SendCommandEvent(SimBase* _sim) : SimEvent(), sim_(_sim) { this->clearFlags(Managed); }

	void process() override;

	void renew(SimBase* _sim) { this->sim_ = _sim; }

private:
	SimBase* sim_;
};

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

#endif
