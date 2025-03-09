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

#include "SoCSimTop.hh"

#include "CPU.hh"
#include "MatMulAccelerator.hh"

void SoCSimTop::preSimInitSetup() {
	this->cmdQueuePtr = std::make_shared<acalsim::SharedContainer<CmdQueue>>();
	this->cmdQueuePtr->add();
}

std::shared_ptr<acalsim::SharedContainer<CmdQueue>> SoCSimTop::getCmdQueuePtr() { return this->cmdQueuePtr; }

void SoCSimTop::registerSimulators() {
	std::vector<acalsim::CPPSimBase*> cpu_vec;

	// Create components
	for (size_t i = 0; i < 4; ++i) { cpu_vec.push_back(new CPU("CPU-" + std::to_string(i))); }
	acalsim::CPPSimBase* accelerator = new MatMulAccelerator("MatMulAccelerator");

	// Register components
	for (auto& cpu : cpu_vec) { this->addSimulator(cpu); }
	this->addSimulator(accelerator);

	// Register upstream/downstream
	for (auto& cpu : cpu_vec) {
		cpu->addDownStream(/* mate */ accelerator, /* downstreamName */ "DS" + accelerator->getName());
		accelerator->addUpStream(/* mate */ cpu, /* upstreamName */ "US" + cpu->getName());
	}

	// Connect CPUs and MatMulAccelerator with SimChannel
	for (auto& cpu : cpu_vec) {
		ChannelPortManager::ConnectPort(cpu, accelerator, accelerator->getName(), cpu->getName());
		ChannelPortManager::ConnectPort(accelerator, cpu, cpu->getName(), accelerator->getName());
	}
}
