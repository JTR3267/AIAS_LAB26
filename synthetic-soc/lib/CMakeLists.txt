# // clang-format off

get_filename_component(
    INCLUDE_DIR
    "${CMAKE_CURRENT_SOURCE_DIR}/../include"
    REALPATH
)

set(LIB_NAME synthetic_soc_lib)

set(LIB_SRCS
    SyntheticSimTop.cc
    PE.cc
    MemBank.cc
    MemPackets.cc
    Events.cc
    MatMulKernel.cc
    SystemConfig.cc
)

if(BUILD_SHARED_LIBS)
    add_library(${LIB_NAME} SHARED ${LIB_SRCS})
else()
    add_library(${LIB_NAME} STATIC ${LIB_SRCS})
endif()

set_property(TARGET ${LIB_NAME} PROPERTY CXX_STANDARD 20)
target_link_libraries(${LIB_NAME} PUBLIC ACALSim::acalsim)
target_include_directories(${LIB_NAME} PUBLIC ${INCLUDE_DIR})
