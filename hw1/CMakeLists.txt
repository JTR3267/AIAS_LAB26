add_library(
    hw1-components
    libs/AXI4Bus.cc
    libs/BaseMemory.cc
    libs/CPU.cc
    libs/DataMemory.cc
    libs/DMA.cc
    libs/Emulator.cc
    libs/MemPacket.cc
    libs/event/DMAEndEvent.cc
    libs/event/DMAReqDoneEvent.cc
    libs/event/DMAReqEvent.cc
    libs/event/DMAStartEvent.cc
    libs/event/ExecOneInstrEvent.cc
    libs/event/MemReadRespEvent.cc
    libs/event/MemReqDoneEvent.cc
)
target_include_directories(
    hw1-components
    PUBLIC "${CMAKE_CURRENT_SOURCE_DIR}/include"
)
target_link_libraries(hw1-components PUBLIC ACALSim::acalsim)

add_executable(hw1 main.cc)
target_link_libraries(hw1 PUBLIC hw1-components)
