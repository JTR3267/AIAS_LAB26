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

/* @file
 * TrafficEvent Interface
 */

#ifndef SRC_BASE_INCLUDE_SENDCOMMANDEVENT_HH_
#define SRC_BASE_INCLUDE_SENDCOMMANDEVENT_HH_

#include <functional>
#include <iostream>
#include <string>

#include "ACALSim.hh"
using namespace acalsim;

#include "CPU.hh"
<<<<<<<< HEAD:lab26-1/SendCommandEvent.hh

class SendCommandEvent : public SimEvent {
public:
	SendCommandEvent(SimBase* _sim) : SimEvent(), sim_(_sim) {}
========
#include "common.hh"

class SendCommandEvent : public SimEvent {
public:
	SendCommandEvent(SimBase* _sim, Command _cmd) : SimEvent(), sim(_sim), cmd(_cmd) {}
>>>>>>>> 67df5df (feat: merge lab26-3):lab26-3/SendCommandEvent.hh

	void process() override;

private:
<<<<<<<< HEAD:lab26-1/SendCommandEvent.hh
	SimBase* sim_;
========
	SimBase* sim;
	Command  cmd;
>>>>>>>> 67df5df (feat: merge lab26-3):lab26-3/SendCommandEvent.hh
};

#endif  // SRC_BASE_INCLUDE_SENDCOMMANDEVENT_HH_
