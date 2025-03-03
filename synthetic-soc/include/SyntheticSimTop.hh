#ifndef SYNTHETIC_SOC_INCLUDE_SYNTHETICSIMTOP_HH_
#define SYNTHETIC_SOC_INCLUDE_SYNTHETICSIMTOP_HH_

#include <cstdint>
#include <string>

#include "ACALSim.hh"
#include "MatMulKernel.hh"

class SyntheticSimTop : public acalsim::SimTop {
	using MatMulKernelType = MatMulKernel<uint8_t, uint8_t, uint16_t>;

public:
	// Use the constructors of the base class
	using acalsim::SimTop::SimTop;
	virtual ~SyntheticSimTop();

	void registerSimulators() override;
	void registerConfigs() override;
	void postSimInitSetup() override;

private:
	MatMulKernelType* matmul_kernel_ = nullptr;
};

#endif  // SYNTHETIC_SOC_INCLUDE_SYNTHETICSIMTOP_HH_
