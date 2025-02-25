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

#ifndef LAB26_1_1_EVENTS_HH_
#define LAB26_1_1_EVENTS_HH_

#include <memory>

#include "ACALSim.hh"

class CPU;
class MatMulAccelerator;
struct MatMulCommand;

class InjectRequestEvent : public acalsim::SimEvent {
public:
	InjectRequestEvent();
	virtual ~InjectRequestEvent() = default;

	void renew(CPU* _cpu, std::shared_ptr<MatMulCommand> _cmd);
	void process() override;

private:
	CPU*                           cpu_ = nullptr;
	std::shared_ptr<MatMulCommand> cmd_ = nullptr;
};

class SendCmdEvent : public acalsim::SimEvent {
public:
	SendCmdEvent();
	virtual ~SendCmdEvent() = default;

	void renew(MatMulAccelerator* _mm_accel, std::shared_ptr<MatMulCommand> _cmd);
	void process() override;

private:
	MatMulAccelerator*             mm_accel_ = nullptr;
	std::shared_ptr<MatMulCommand> cmd_      = nullptr;
};

class SendRespEvent : public acalsim::SimEvent {
public:
	SendRespEvent();
	virtual ~SendRespEvent() = default;

	void renew(CPU* _cpu, size_t _id);
	void process() override;

private:
	CPU*   cpu_ = nullptr;
	size_t id_  = 0;
};

class ProcessCmdEvent : public acalsim::SimEvent {
public:
	ProcessCmdEvent();
	virtual ~ProcessCmdEvent() = default;

	void renew(MatMulAccelerator* _mm_accel);
	void process() override;

private:
	MatMulAccelerator* mm_accel_;
};

class HandleRespEvent : public acalsim::SimEvent {
public:
	HandleRespEvent();
	virtual ~HandleRespEvent() = default;

	void renew(CPU* _cpu, size_t _id);
	void process() override;

private:
	CPU*   cpu_ = nullptr;
	size_t id_  = 0;
};

#endif  // LAB26_1_1_EVENTS_HH_
