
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

#ifndef SRC_BASE_INCLUDE_COMMANDPACKET_HH_
#define SRC_BASE_INCLUDE_COMMANDPACKET_HH_

#include "ACALSim.hh"
using namespace acalsim;
#include "Command.hh"

class CommandPacket : public SimPacket {
public:
	CommandPacket() {}
	CommandPacket(Command* _command) : SimPacket(), command_(_command) {}
	~CommandPacket() {}

	void     visit(Tick _when, SimModule& _module) override;
	void     visit(Tick _when, SimBase& _simulator) override;
	Command* getCmd() { return this->command_; }
	int      getCmdID() { return this->getCmd()->id_; }

	void renew(Command* _command) { this->command_ = _command; }

private:
	Command* command_;
};

#endif  // SRC_BASE_INCLUDE_COMMANDPACKET_HH_
