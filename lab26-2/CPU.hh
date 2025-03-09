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

#ifndef LAB26_2_CPU_HH_
#define LAB26_2_CPU_HH_

#include <string>

#include "ACALSim.hh"
using namespace acalsim;

#include <unordered_map>

#include "Events.hh"
#include "Packets.hh"

class CPU : public CPPSimBase {
public:
	CPU(std::string name, int index) : CPPSimBase(name), index_(index) {
		CLASS_INFO << "Constructing CPU";

		this->addMasterPort(name + "-m");
		this->addSlavePort(name + "-s", 1);
	}
	~CPU() {}

	void handler(CompletionPacket* compPkt);
	void issueCommand();
	void receiveCompletion(int cmd_id);

	void init() final;
	void step() final;
	void cleanup() final;

	void masterPortRetry(const std::string& portName) final;

private:
	std::queue<Command>           cmd_queue_;
	std::unordered_map<int, bool> completion_table_;
	int                           index_;
};

#endif
