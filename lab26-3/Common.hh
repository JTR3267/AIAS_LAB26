
#ifndef SRC_BASE_INCLUDE_COMMON_HH_
#define SRC_BASE_INCLUDE_COMMON_HH_
#include "ACALSim.hh"
#include "Command.hh"

static acalsim::Tick transmissionLatency = 1;

class CommandQueue {
public:
	CommandQueue() {}
	~CommandQueue() {}

	Command front() { return this->cmd_queue_.front(); }

	int push(const Command& _cmd) {
		this->cmd_queue_.push(_cmd);
		return 0;
	}

	int pop() {
		this->cmd_queue_.pop();
		return 0;
	}

private:
	std::queue<Command> cmd_queue_;
};

#endif  // SRC_BASE_INCLUDE_COMMON_HH_
