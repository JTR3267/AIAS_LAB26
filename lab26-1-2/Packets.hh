/*
 * Copyright 2025 Playlab/ACAL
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

#ifndef LAB26_1_2_PACKETS_HH_
#define LAB26_1_2_PACKETS_HH_

#include <cstddef>
#include <memory>

#include "ACALSim.hh"

class MatMulCommand;

class CmdPacket : public acalsim::SimPacket {
public:
	CmdPacket()          = default;
	virtual ~CmdPacket() = default;

	void renew(std::shared_ptr<MatMulCommand> _cmd);

	void visit(acalsim::Tick _when, acalsim::SimModule& _module) {}
	void visit(acalsim::Tick _when, acalsim::SimBase& _sim);

private:
	std::shared_ptr<MatMulCommand> cmd_ = nullptr;
};

class RespPacket : public acalsim::SimPacket {
public:
	RespPacket()          = default;
	virtual ~RespPacket() = default;

	void renew(size_t _cmd_id);

	void visit(acalsim::Tick _when, acalsim::SimModule& _module) {}
	void visit(acalsim::Tick _when, acalsim::SimBase& _sim);

private:
	size_t cmd_id_ = 0;
};

#endif  // LAB26_1_2_PACKETS_HH_
