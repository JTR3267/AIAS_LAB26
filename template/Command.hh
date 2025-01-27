#ifndef SRC_BASE_INCLUDE_COMMAND_HH_
#define SRC_BASE_INCLUDE_COMMAND_HH_

#include "ACALSim.hh"

struct matDim {
	uint32_t height_;
	uint32_t width_;
};

struct Command {
	int      id_;
	uint32_t matrix_a_addr_;
	matDim   matrix_a_size_;
	uint32_t matrix_b_addr_;
	matDim   matrix_b_size_;
	uint32_t matrix_c_addr_;
	matDim   matrix_c_size_;
};

#endif  // SRC_BASE_INCLUDE_COMMAND_HH_
