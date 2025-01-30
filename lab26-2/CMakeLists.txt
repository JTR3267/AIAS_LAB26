# base/CMakeLists.txt

# Define a library target `lab26_2_components`:
# - Source files: CPU.cc, Accelerator.cc CommandPacket.cc CompletionPacket.cc ComputationEvent.cc SendCommandEvent.cc
# - Include directories: Current source directory
# - Linked libraries: ACALSim::acalsim
add_library(
    lab26_2_components
    CPU.cc
    Accelerator.cc
    CommandPacket.cc
    CompletionPacket.cc
    ComputationEvent.cc
    SendCommandEvent.cc
    ReceiveCompletionEvent.cc
)
target_include_directories(
    lab26_2_components
    PUBLIC ${CMAKE_CURRENT_SOURCE_DIR}
)
target_link_libraries(lab26_2_components PUBLIC ACALSim::acalsim)

# Define an executable target `base`:
# - Source file: main.cc
# - Linked library: lab26_2_components
add_executable(lab26-2 main.cc)
target_link_libraries(lab26-2 PUBLIC lab26_2_components)
