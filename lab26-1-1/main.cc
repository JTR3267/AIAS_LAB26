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

#include "ACALSim.hh"

// Step 1. Include header files of the SimBase component classes
#include "CPU.hh"
#include "MatMulAccelerator.hh"

// Step 2. Inherit SimTop to create your own top-level simulation class
class SoCSimTop : public acalsim::SimTop {
public:
	SoCSimTop()          = default;
	virtual ~SoCSimTop() = default;

	void registerSimulators() override {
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
};

int main(int argc, char** argv) {
	// Step 3. Instantiate a top-level simulation instance
	acalsim::top = std::make_shared<SoCSimTop>();
	acalsim::top->init(argc, argv);
	acalsim::top->run();
	acalsim::top->finish();
	return 0;
}
