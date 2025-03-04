#ifndef SYNTHETIC_SOC_INCLUDE_EVENTS_HH_
#define SYNTHETIC_SOC_INCLUDE_EVENTS_HH_

#include "ACALSim.hh"

class PE;

/**
 * @class PEMatMulSubTileEvent
 * @brief Event class for processing a matrix multiplication sub-tile on a PE.
 *
 * This class represents an event in the simulation framework that triggers the
 * execution of a matrix multiplication sub-tile on a Processing Element (PE).
 * It is associated with a specific PE instance and is responsible for invoking
 * the computation step of the PE's matrix multiplication kernel.
 */
class PEMatMulSubTileEvent : public acalsim::SimEvent {
public:
	PEMatMulSubTileEvent() = default;

	void renew(PE* _pe);
	void process() override;

private:
	PE* pe_ = nullptr;
};

/**
 * @class PEWriteCompletionEvent
 * @brief Event class for completing a write tensor operation on a PE.
 *
 * This class represents an event in the simulation framework that signals the
 * completion of a write tensor operation in a Processing Element (PE).
 * It is associated with a specific PE instance and is responsible for
 * finalizing the global memory write phase of the PE's matrix multiplication
 * kernel.
 */
class PEWriteCompletionEvent : public acalsim::SimEvent {
public:
	PEWriteCompletionEvent() = default;

	void renew(PE* _pe);
	void process() override;

private:
	PE* pe_ = nullptr;
};

#endif  // SYNTHETIC_SOC_INCLUDE_EVENTS_HH_
