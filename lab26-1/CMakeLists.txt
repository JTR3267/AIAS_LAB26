# base/CMakeLists.txt

# Define a library target `lab26-1_components`:
# - Source files: CPU.cc, Accelerator.cc CommandPacket.cc CompletionPacket.cc ComputationEvent.cc SendCommandEvent.cc
# - Include directories: Current source directory
# - Linked libraries: ACALSim::acalsim
add_library(
    lab26-1_components
    CPU.cc
    Accelerator.cc
    CommandPacket.cc
    CompletionPacket.cc
    ComputationCompletionEvent.cc
    SendCommandEvent.cc
)
target_include_directories(
    lab26-1_components
    PUBLIC ${CMAKE_CURRENT_SOURCE_DIR}
)
target_link_libraries(lab26-1_components PUBLIC ACALSim::acalsim)

# Define an executable target `base`:
# - Source file: main.cc
# - Linked library: lab26-1_components
add_executable(lab26-1 main.cc)
target_link_libraries(lab26-1 PUBLIC lab26-1_components)
