#ifndef LAB26_HW2_EVENT_MEMREQDONEEVENT_HH_
#define LAB26_HW2_EVENT_MEMREQDONEEVENT_HH_

#include "ACALSim.hh"

class DataMemory;

class MemReqDoneEvent : public acalsim::SimEvent {
public:
	MemReqDoneEvent() = default;
	MemReqDoneEvent(DataMemory* _callee);
	virtual ~MemReqDoneEvent() = default;

	void renew(DataMemory* _callee);
	void process() override;

private:
	DataMemory* callee;
};

#endif
