# base/CMakeLists.txt

# Define a library target `lab26-3_components`:
# - Source files: TestSystemTop.cc, CPU.cc, Accelerator.cc SendCommandEvent.cc CompletionEvent.cc ComputationEvent.cc InjectRequestEvent.cc
# - Include directories: Current source directory
# - Linked libraries: ACALSim::acalsim
add_library(
    lab26-3_components
    TestSystemTop.cc
    CPU.cc
    Accelerator.cc
    SendCommandEvent.cc
    CompletionEvent.cc
    ComputationCompletionEvent.cc
    InjectRequestEvent.cc
)
target_include_directories(
    lab26-3_components
    PUBLIC ${CMAKE_CURRENT_SOURCE_DIR}
)
target_link_libraries(lab26-3_components PUBLIC ACALSim::acalsim)

# Define an executable target `base`:
# - Source file: main.cc
# - Linked library: lab26-3_components
add_executable(lab26-3 main.cc)
target_link_libraries(lab26-3 PUBLIC lab26-3_components)
