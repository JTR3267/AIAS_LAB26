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

/* --------------------------------------------------------------------------------------
 *  A test template to demonstrate how to create your own simulation using this framework
 *  Step 1. Inherit SimBase to create your own simulator classes
 *  Step 2. Inherit SimTop to create your own top-level simulation class
 *          Add all the simulators one by one using the SimTop::addSimulation() API
 *  Step 3. instantiate a top-level simulation instance and call the following APIs in turn
 *          1) SimTop::init(); //Pre-Simulation Initialization
 *          2) SimTop::run();  //Simulation main loop
 *          3) SimTop::finish(); // Post-Simulation cleanup
 * --------------------------------------------------------------------------------------*/

#include "ACALSim.hh"
using namespace acalsim;

#include "SoCSimTop.hh"

int main(int argc, char** argv) {
	// Step 3. Instantiate a top-level simulation instance
	acalsim::top = std::make_shared<SoCSimTop>();
	acalsim::top->init(argc, argv);
	acalsim::top->run();
	acalsim::top->finish();
	return 0;
}
