# base/CMakeLists.txt

# Define a library target `base_components`:
# - Source files: CPU.cc, Accelerator.cc CommandPacket.cc CompletionPacket.cc ComputationEvent.cc SendCommandEvent.cc
# - Include directories: Current source directory
# - Linked libraries: ACALSim::acalsim
add_library(
    base_components
    CPU.cc
    Accelerator.cc
    CommandPacket.cc
    CompletionPacket.cc
    ComputationEvent.cc
    SendCommandEvent.cc
)
target_include_directories(base_components PUBLIC ${CMAKE_CURRENT_SOURCE_DIR})
target_link_libraries(base_components PUBLIC ACALSim::acalsim)

# Define an executable target `base`:
# - Source file: main.cc
# - Linked library: base_components
add_executable(base main.cc)
target_link_libraries(base PUBLIC base_components)
