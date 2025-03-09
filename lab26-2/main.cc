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

#include "ACALSim.hh"
using namespace acalsim;

#include "CPU.hh"
#include "MatMulAccelerator.hh"
#include "SystemConfig.hh"

class TestSystemTop : public SimTop {
public:
	TestSystemTop() : SimTop() {}
	void registerSimulators() override {
		// Create simulators
		std::vector<acalsim::CPPSimBase*> cpu_vec;
		for (int i = 0; i < 4; ++i) { cpu_vec.push_back(new CPU("CPU-" + std::to_string(i), i)); }

		SimBase* accelerator = (SimBase*)new MatMulAccelerator("MatMulAccelerator");

		// register Simulators
		for (auto& cpu : cpu_vec) { this->addSimulator(cpu); }
		this->addSimulator(accelerator);

		for (size_t i = 0; i < cpu_vec.size(); ++i) {
			// connect SimPort
			acalsim::SimPortManager::ConnectPort(cpu_vec[i], accelerator, cpu_vec[i]->getName() + "-m",
			                                     accelerator->getName() + "-s");
			acalsim::SimPortManager::ConnectPort(accelerator, cpu_vec[i],
			                                     accelerator->getName() + "-" + std::to_string(i) + "-m",
			                                     cpu_vec[i]->getName() + "-s");
		}

		auto sys_config = new SystemConfig("System configuration");
		this->addConfig("System Config", sys_config);
	}
};

int main(int argc, char** argv) {
	top = std::make_shared<TestSystemTop>();
	top->init(argc, argv);
	top->run();
	top->finish();

	return 0;
}
