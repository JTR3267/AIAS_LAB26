
#ifndef SRC_BASE_INCLUDE_COMMON_HH_
#define SRC_BASE_INCLUDE_COMMON_HH_
#include "ACALSim.hh"

static acalsim::Tick transmissionLatency = 1;

struct matDim {
	uint32_t height;
	uint32_t width;
};

struct Command {
	uint32_t matrixA_addr;
	matDim   matrixA_size;
	uint32_t matrixB_addr;
	matDim   matrixB_size;
	uint32_t matrixC_addr;
	matDim   matrixC_size;
};

class CommandQueue {
public:
	CommandQueue() {}
	~CommandQueue() {}

	Command front() { return this->cmd_queue.front(); }

	int push(const Command& _cmd) {
		this->cmd_queue.push(_cmd);
		return 0;
	}

	int pop() {
		this->cmd_queue.pop();
		return 0;
	}

private:
	std::queue<Command> cmd_queue;
};

#endif  // SRC_BASE_INCLUDE_COMMON_HH_
