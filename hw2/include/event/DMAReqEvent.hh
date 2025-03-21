#ifndef LAB26_HW2_EVENT_DMAREQEVENT_HH_
#define LAB26_HW2_EVENT_DMAREQEVENT_HH_

#include "ACALSim.hh"

class DMA;

class DMAReqEvent : public acalsim::SimEvent {
public:
	DMAReqEvent() = default;
	DMAReqEvent(DMA* _callee, acalsim::SimPacket* _memReqPkt);
	virtual ~DMAReqEvent() = default;

	void renew(DMA* _callee, acalsim::SimPacket* _memReqPkt);
	void process() override;

private:
	DMA*                callee;
	acalsim::SimPacket* memReqPkt;
};

#endif
