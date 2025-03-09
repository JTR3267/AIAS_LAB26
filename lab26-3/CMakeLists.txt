# Copyright 2025 Playlab/ACAL
#
# Licensed under the Apache License, Version 2.0 (the "License");
# you may not use this file except in compliance with the License.
# You may obtain a copy of the License at
#
# http://www.apache.org/licenses/LICENSE-2.0
#
# Unless required by applicable law or agreed to in writing, software
# distributed under the License is distributed on an "AS IS" BASIS,
# WITHOUT WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied.
# See the License for the specific language governing permissions and
# limitations under the License.

# Define a library target `lab26-3-components`:
# - Source files: CPU.cc, MatMulAccelerator.cc
# - Include directories: Current source directory
# - Linked libraries: ACALSim::acalsim
add_library(
    lab26-3-components
    SoCSimTop.cc
    CPU.cc
    MatMulAccelerator.cc
    Events.cc
)
target_include_directories(
    lab26-3-components
    PUBLIC ${CMAKE_CURRENT_SOURCE_DIR}
)
target_link_libraries(lab26-3-components PUBLIC ACALSim::acalsim)

# Define an executable target `lab26-3`:
# - Source file: main.cc
# - Linked library: lab26-3-components
add_executable(lab26-3 main.cc)
target_link_libraries(lab26-3 PUBLIC lab26-3-components)
