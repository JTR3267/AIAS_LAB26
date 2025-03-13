#include "event/DMAReqEvent.hh"

#include "DMA.hh"

DMAReqEvent::DMAReqEvent(DMA* _callee, acalsim::SimPacket* _memReqPkt)
    : acalsim::SimEvent("MemReqDoneEvent"), callee(_callee), memReqPkt(_memReqPkt) {}

void DMAReqEvent::renew(DMA* _callee, acalsim::SimPacket* _memReqPkt) {
	this->acalsim::SimEvent::renew();
	this->callee    = _callee;
	this->memReqPkt = _memReqPkt;
}

void DMAReqEvent::process() {
	if (auto pkt = dynamic_cast<MemReadReqPacket*>(this->memReqPkt)) {
		this->callee->sendReadReq(pkt);
	} else if (auto pkt = dynamic_cast<MemWriteDataPacket*>(this->memReqPkt)) {
		this->callee->sendWriteData(pkt);
	} else if (auto pkt = dynamic_cast<MemReadRespPacket*>(this->memReqPkt)) {
		this->callee->sendReadResp(pkt);
	}
}
