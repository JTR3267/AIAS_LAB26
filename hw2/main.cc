#include <chrono>

#include "ACALSim.hh"
#include "AXI4Bus.hh"
#include "CFU.hh"
#include "CPU.hh"
#include "DMA.hh"
#include "DataMemory.hh"
#include "Emulator.hh"
#include "SystemConfig.hh"
#include "event/ExecOneInstrEvent.hh"

class SoCSimTop : public acalsim::SimTop {
public:
	SoCSimTop(const std::string _name = "SOCSimTop", const std::string _configFile = "")
	    : acalsim::SimTop(_name, _configFile) {
		this->traceCntr.run(0, &acalsim::SimTraceContainer::setFilePath, "trace", "soc/trace");
	}

	SoCSimTop()          = default;
	virtual ~SoCSimTop() = default;

	void registerSimulators() override {
		size_t      mem_size     = acalsim::top->getParameter<int>("Emulator", "memory_size");
		int         bus_width    = acalsim::top->getParameter<int>("SOC", "bus_width");
		int         dma_base_adr = acalsim::top->getParameter<int>("SOC", "dma_base_adr");
		int         dma_adr_size = acalsim::top->getParameter<int>("SOC", "dma_adr_size");
		BurstMode   bus_burst_mode;
		std::string config_burst_mode = acalsim::top->getParameter<std::string>("SOC", "bus_burst_mode");
		if (config_burst_mode == "FIXED") {
			bus_burst_mode = BurstMode::FIXED;
		} else if (config_burst_mode == "INCR") {
			bus_burst_mode = BurstMode::INCR;
		} else {
			CLASS_ERROR << "Wrong bus burst mode";
		}

		// Data Memory Timing Model
		this->dmem = new DataMemory("Data Memory", mem_size);

		// Instruction Set Architecture Emulator (Functional Model)
		this->isaEmulator = new Emulator("RISCV RV32I Emulator");

		// CPU Timing Model
		this->cpu = new CPU("Single-Cycle CPU Model", this->isaEmulator);

		this->cfu = new CFU("CFU");

		this->axi4Bus = new AXI4Bus("AXI4 Bus", bus_width, bus_burst_mode);

		this->dma = new DMA("DMA", dma_base_adr, dma_adr_size);

		// register modules
		this->addSimulator(this->cpu);
		this->addSimulator(this->cfu);
		this->addSimulator(this->axi4Bus);
		this->addSimulator(this->dma);
		this->addSimulator(this->dmem);

		// connect modules (connected_module, master port name, slave port name)
		this->cpu->addDownStream(this->dmem, "DSDmem");
		this->cpu->addDownStream(this->axi4Bus, "DSAXI4Bus");
		this->axi4Bus->addUpStream(this->cpu, "USCPU");
		this->dmem->addDownStream(this->axi4Bus, "DSAXI4Bus");
		this->axi4Bus->addUpStream(this->dmem, "USDmem");
		this->dma->addDownStream(this->axi4Bus, "DSAXI4Bus");
		this->axi4Bus->addUpStream(this->dma, "USDMA");

		acalsim::SimPortManager::ConnectPort(this->cpu, this->axi4Bus, "cpu2bus-rr-m", "cpu2bus-rr-s");
		acalsim::SimPortManager::ConnectPort(this->cpu, this->axi4Bus, "cpu2bus-wr-m", "cpu2bus-wr-s");
		acalsim::SimPortManager::ConnectPort(this->cpu, this->axi4Bus, "cpu2bus-wd-m", "cpu2bus-wd-s");
		acalsim::SimPortManager::ConnectPort(this->axi4Bus, this->cpu, "cpu2bus-rsp-m", "cpu2bus-rsp-s");

		acalsim::SimPortManager::ConnectPort(this->axi4Bus, this->dmem, "bus2dmem-rr-m", "bus2dmem-rr-s");
		acalsim::SimPortManager::ConnectPort(this->axi4Bus, this->dmem, "bus2dmem-wr-m", "bus2dmem-wr-s");
		acalsim::SimPortManager::ConnectPort(this->axi4Bus, this->dmem, "bus2dmem-wd-m", "bus2dmem-wd-s");
		acalsim::SimPortManager::ConnectPort(this->dmem, this->axi4Bus, "bus2dmem-rsp-m", "bus2dmem-rsp-s");

		acalsim::SimPortManager::ConnectPort(this->dma, this->axi4Bus, "dma2bus-rr-m", "dma2bus-rr-s");
		acalsim::SimPortManager::ConnectPort(this->dma, this->axi4Bus, "dma2bus-wr-m", "dma2bus-wr-s");
		acalsim::SimPortManager::ConnectPort(this->dma, this->axi4Bus, "dma2bus-wd-m", "dma2bus-wd-s");
		acalsim::SimPortManager::ConnectPort(this->axi4Bus, this->dma, "dma2bus-rsp-m", "dma2bus-rsp-s");

		acalsim::SimPortManager::ConnectPort(this->axi4Bus, this->dma, "bus2dma-rr-m", "bus2dma-rr-s");
		acalsim::SimPortManager::ConnectPort(this->axi4Bus, this->dma, "bus2dma-wr-m", "bus2dma-wr-s");
		acalsim::SimPortManager::ConnectPort(this->axi4Bus, this->dma, "bus2dma-wd-m", "bus2dma-wd-s");
		acalsim::SimPortManager::ConnectPort(this->dma, this->axi4Bus, "bus2dma-rsp-m", "bus2dma-rsp-s");

		acalsim::SimPortManager::ConnectPort(this->cpu, this->cfu, "cpu2cfu-m", "cpu2cfu-s");
		acalsim::SimPortManager::ConnectPort(this->cfu, this->cpu, "cfu2cpu-m", "cfu2cpu-s");
	}

	void registerConfigs() override {
		auto emuConfig = new EmulatorConfig("Emulator configuration");
		this->addConfig("Emulator", emuConfig);
		auto socConfig = new SOCConfig("SOC configuration");
		this->addConfig("SOC", socConfig);
	}

	void registerCLIArguments() override {
		this->addCLIOption<std::string>("--asm_file_path",                    // Option name
		                                "The file path of an assembly code",  // Description
		                                "Emulator",                           // Config section
		                                "asm_file_path"                       // Parameter name
		);
	}

private:
	acalsim::CPPSimBase* dmem;
	acalsim::CPPSimBase* cpu;
	acalsim::CPPSimBase* cfu;
	acalsim::CPPSimBase* axi4Bus;
	acalsim::CPPSimBase* dma;
	Emulator*            isaEmulator;
};

int main(int argc, char** argv) {
	acalsim::top = std::make_shared<SoCSimTop>("hw2/configs.json");
	acalsim::top->init(argc, argv);

	auto start = std::chrono::high_resolution_clock::now();
	acalsim::top->run();
	auto stop = std::chrono::high_resolution_clock::now();

	auto diff = duration_cast<std::chrono::nanoseconds>(stop - start);
	acalsim::LogOStream(acalsim::LoggingSeverity::L_INFO, __FILE__, __LINE__, "Timer")
	    << "Time: " << (double)diff.count() / pow(10, 9) << " seconds.";

	acalsim::top->finish();
	return 0;
}
