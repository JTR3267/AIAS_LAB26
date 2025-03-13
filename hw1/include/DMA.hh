#ifndef LAB26_HW1_DMA_HH_
#define LAB26_HW1_DMA_HH_

#include <queue>
#include <string>

#include "ACALSim.hh"
#include "MemPacket.hh"

typedef struct DMAInfo {
	MemReadReqPacket* memReadReqPkt;
	int               bytes;
	int               burstSize;
	uint32_t          destAddr;
} DMAInfo;

typedef struct DMAReqInfo {
	MemReqPacket* memReqPkt;
	uint32_t      data;
} DMAReqInfo;

class DMA : public acalsim::CPPSimBase {
public:
	DMA(std::string _name, int _base_addr, int _size);

	virtual ~DMA() {}

	void dmaReqHandler(acalsim::Tick _when, acalsim::SimPacket* _memReqPkt);

	void triggerNextReq();

	void dmaReadReqHandler(MemReadReqPacket* _memReadReqPkt);

	void dmaWriteReqHandler(MemWriteReqPacket* _memWriteReqPkt, uint32_t data);

	void dmaReadRespHandler(acalsim::Tick _when, MemReadRespPacket* _memReadRespPkt);

	void dmaStart();

	void triggerNextDMA(int _latency);

	void dmaEnd();

	const int getBaseAddr() { return this->base_addr; };

	void sendReadReq(MemReadReqPacket* _memReadReqPkt);

	void sendWriteData(MemWriteDataPacket* _memWriteDataPkt);

	void sendReadResp(MemReadRespPacket* _memReadRespPkt);

	void step() final;

private:
	int                             base_addr;
	int                             size;
	uint32_t                        rf[6];
	std::queue<DMAReqInfo>          pending_req_queue;
	std::queue<DMAInfo>             dma_info_queue;
	bool                            is_idle = true;
	uint32_t                        curDestAddr;
	int                             curBytes;
	int                             curBurstCount;
	int                             curBurstSize;
	MemWriteReqPacket*              dma_write_req_packet;
	std::queue<MemWriteDataPacket*> dma_write_data_packet;
	MemWriteReqPacket*              unmatchWriteReq;
	MemWriteDataPacket*             unmatchWriteData;
};

#endif
