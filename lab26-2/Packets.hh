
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

#ifndef LAB26_2_PACKETS_HH_
#define LAB26_2_PACKETS_HH_

#include "ACALSim.hh"
using namespace acalsim;
#include "Command.hh"

class CommandPacket : public SimPacket {
public:
	CommandPacket() {}
	CommandPacket(Command _command, int _src_id) : SimPacket(), command_(_command), src_id_(_src_id) {}
	~CommandPacket() {}

	void visit(Tick _when, SimModule& _module) override;
	void visit(Tick _when, SimBase& _simulator) override;

	Command& getCmd() { return this->command_; }
	int&     getSrcId() { return this->src_id_; }

	void renew(Command _command, int _src_id) {
		this->command_ = _command;
		this->src_id_  = _src_id;
	}

private:
	Command command_;
	int     src_id_;
};

class CompletionPacket : public SimPacket {
public:
	CompletionPacket() {}
	CompletionPacket(int _cmd_id) : SimPacket(), cmd_id_(_cmd_id) {}

	void visit(Tick _when, SimModule& _module) override;
	void visit(Tick _when, SimBase& _simulator) override;

	int getCmdID() { return this->cmd_id_; }

	void renew(int _cmd_id) { this->cmd_id_ = _cmd_id; }

private:
	uint32_t cmd_id_;
};

#endif
