add_library(
    hw2-components
    libs/AXI4Bus.cc
    libs/BaseMemory.cc
    libs/CFU.cc
    libs/CFUPacket.cc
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
    hw2-components
    PUBLIC "${CMAKE_CURRENT_SOURCE_DIR}/include"
)
target_link_libraries(hw2-components PUBLIC ACALSim::acalsim)

add_executable(hw2 main.cc)
target_link_libraries(hw2 PUBLIC hw2-components)
