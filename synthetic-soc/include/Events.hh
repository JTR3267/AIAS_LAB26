#ifndef SYNTHETIC_SOC_INCLUDE_EVENTS_HH_
#define SYNTHETIC_SOC_INCLUDE_EVENTS_HH_

#include "ACALSim.hh"

class PE;

class PEMatMulSubTileEvent : public acalsim::SimEvent {
public:
	PEMatMulSubTileEvent() = default;

	void renew(PE* _pe);
	void process() override;

private:
	PE* pe_ = nullptr;
};

class PEWriteCompletionEvent : public acalsim::SimEvent {
public:
	PEWriteCompletionEvent() = default;

	void renew(PE* _pe);
	void process() override;

private:
	PE* pe_ = nullptr;
};

#endif  // SYNTHETIC_SOC_INCLUDE_EVENTS_HH_
