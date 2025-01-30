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

#include "TestSystemTop.hh"

#include "Accelerator.hh"
#include "CPU.hh"

#include "SystemConfig.hh"

void TestSystemTop::preSimInitSetup() {
	this->commandQueuePtr = std::make_shared<acalsim::SharedContainer<CommandQueue>>();
	this->commandQueuePtr->add();
}

std::shared_ptr<acalsim::SharedContainer<CommandQueue>> TestSystemTop::getCommandQueuePtr() {
	return this->commandQueuePtr;
}

void TestSystemTop::registerSimulators() {
	// Create simulators
	SimBase* cpu         = (SimBase*)new CPU("CPU");
	SimBase* accelerator = (SimBase*)new Accelerator("Accelerator");

	// register Simulators
	this->addSimulator(cpu);
	this->addSimulator(accelerator);

	cpu->addDownStream(accelerator, "DSAccelerator");
	accelerator->addUpStream(cpu, "USCPU");

	// connect SimChannels
	/* simA -> simB */
	ChannelPortManager::ConnectPort(cpu, accelerator, "DSAccelerator", "USCPU");
	/* simB -> simA */
	ChannelPortManager::ConnectPort(accelerator, cpu, "USCPU", "DSAccelerator");

	auto sys_config = new SystemConfig("System configuration");
	this->addConfig("System Config", sys_config);
}
