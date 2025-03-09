#ifndef SYNTHETIC_SOC_INCLUDE_SYNTHETICSIMTOP_HH_
#define SYNTHETIC_SOC_INCLUDE_SYNTHETICSIMTOP_HH_

#include <cstdint>
#include <string>

#include "ACALSim.hh"
#include "MatMulKernel.hh"
#include "MemBank.hh"

class SyntheticSimTop : public acalsim::SimTop {
	using MatMulKernelType = MatMulKernel<uint8_t, uint8_t, uint16_t>;

public:
	// Use the constructors of the base class
	using acalsim::SimTop::SimTop;
	virtual ~SyntheticSimTop();

	void registerSimulators() override;
	void registerConfigs() override;
	void preSimInitSetup() override;
	void postSimInitSetup() override;

	std::string getMemBankName(MemBank::addr_t _addr) const;

private:
	std::shared_ptr<uint8_t[]> gmem_          = nullptr;
	MatMulKernelType*          matmul_kernel_ = nullptr;
};

#endif  // SYNTHETIC_SOC_INCLUDE_SYNTHETICSIMTOP_HH_
