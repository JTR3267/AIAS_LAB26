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

#ifndef SRC_BASE_INCLUDE_COMPLETIONPACKET_HH_
#define SRC_BASE_INCLUDE_COMPLETIONPACKET_HH_

#include "ACALSim.hh"
using namespace acalsim;

class CompletionPacket : public SimPacket {
public:
<<<<<<<< HEAD:lab26-1/CompletionPacket.hh
	CompletionPacket(int _cmd_id) : SimPacket(), cmd_id_(_cmd_id) {}
========
	CompletionPacket(int _cmd_id) : SimPacket(), cmd_id(_cmd_id) {}
>>>>>>>> 67df5df (feat: merge lab26-3):lab26-3/CompletionPacket.hh

	void visit(Tick _when, SimModule& _module) override;
	void visit(Tick _when, SimBase& _simulator) override;

<<<<<<<< HEAD:lab26-1/CompletionPacket.hh
	int getCommandID() { return this->cmd_id_; }

private:
	int cmd_id_;
========
	uint32_t getCommandID() { return this->cmd_id; }

private:
	uint32_t cmd_id;
>>>>>>>> 67df5df (feat: merge lab26-3):lab26-3/CompletionPacket.hh
};

#endif  // SRC_BASE_INCLUDE_DATAREQ_HH_
