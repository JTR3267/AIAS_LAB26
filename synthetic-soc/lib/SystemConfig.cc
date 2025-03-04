#include "SystemConfig.hh"

#include "MatMulKernel.hh"

SoCConfig::SoCConfig(const std::string& _name) : acalsim::SimConfig(_name) {
	this->addParameter<int>("n_pes", 4, acalsim::ParamType::INT);
	this->addParameter<int>("pe_mem_size", 4096, acalsim::ParamType::INT);  // in bytes
	this->addParameter<int>("gmem_size", 65536, acalsim::ParamType::INT);   // in bytes
	this->addParameter<int>("gmem_port_width", 4, acalsim::ParamType::INT);
	this->addParameter<int>("gmem_req_queue_len", 16, acalsim::ParamType::INT);
}

WorkloadConfig::WorkloadConfig(const std::string& _name) : acalsim::SimConfig(_name) {
	this->addParameter<int>("problem_size_m", 32, acalsim::ParamType::INT);
	this->addParameter<int>("problem_size_n", 32, acalsim::ParamType::INT);
	this->addParameter<int>("problem_size_k", 32, acalsim::ParamType::INT);
	this->addParameter<int>("tile_size_m", 16, acalsim::ParamType::INT);
	this->addParameter<int>("tile_size_n", 16, acalsim::ParamType::INT);
	this->addParameter<int>("tile_size_k", 8, acalsim::ParamType::INT);
	this->addParameter<int>("subtile_size_m", 8, acalsim::ParamType::INT);
	this->addParameter<int>("subtile_size_n", 8, acalsim::ParamType::INT);
	this->addParameter<int>("subtile_size_k", 4, acalsim::ParamType::INT);

	this->addParameter<int>("os_output_tiling_m", 16, acalsim::ParamType::INT);
	this->addParameter<int>("os_output_tiling_n", 16, acalsim::ParamType::INT);
}
