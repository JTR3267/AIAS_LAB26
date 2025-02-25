/*
 * Copyright 2025 Playlab/ACAL
 *
 * Licensed under the Apache License, Version 2.0 (the "License");
 * you may not use this file except in compliance with the License.
 * You may obtain a copy of the License at
 *
 * http://www.apache.org/licenses/LICENSE-2.0
 *
 * Unless required by applicable law or agreed to in writing, software
 * distributed under the License is distributed on an "AS IS" BASIS,
 * WITHOUT WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied.
 * See the License for the specific language governing permissions and
 * limitations under the License.
 */

#ifndef LAB26_1_1_CPU_HH_
#define LAB26_1_1_CPU_HH_

#include <memory>
#include <string>
#include <unordered_set>

#include "ACALSim.hh"

struct MatMulCommand;

class CPU : public acalsim::CPPSimBase {
public:
	CPU(std::string name_) : acalsim::CPPSimBase(name_) {}
	virtual ~CPU() = default;

	void init() override;
	void cleanup() override;

	void issueCmd(std::shared_ptr<MatMulCommand> _cmd);
	void processResp(size_t _id);
	void completeResp(size_t _id);

protected:
	static std::shared_ptr<MatMulCommand> genCmd();

private:
	std::unordered_set<size_t> outstanding_id_set_;
};

#endif  // LAB26_1_1_CPU_HH_
