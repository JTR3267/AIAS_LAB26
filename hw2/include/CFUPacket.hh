#ifndef LAB26_HW2_CFUPACKET_HH_
#define LAB26_HW2_CFUPACKET_HH_

#include "ACALSim.hh"
#include "DataStruct.hh"

class CPU2CFUPacket : public acalsim::SimPacket {
public:
	CPU2CFUPacket() {}

	CPU2CFUPacket(const instr& _i, instr_type _op, uint32_t _rs1, uint32_t _rs2, operand _a1)
	    : acalsim::SimPacket(), i(_i), op(_op), rs1(_rs1), rs2(_rs2), a1(_a1) {}

	virtual ~CPU2CFUPacket() {}

	void renew(const instr& _i, instr_type _op, uint32_t _rs1, uint32_t _rs2, operand _a1);

	void visit(acalsim::Tick _when, acalsim::SimModule& _module) override;

	void visit(acalsim::Tick _when, acalsim::SimBase& _simulator) override;

	const instr& getInstr() { return this->i; }

	const instr_type getOp() { return this->op; }

	const uint32_t getRs1() { return this->rs1; }

	const uint32_t getRs2() { return this->rs2; }

	const operand getA1() { return this->a1; }

private:
	instr      i;
	instr_type op;
	uint32_t   rs1;
	uint32_t   rs2;
	operand    a1;
};

class CFU2CPUPacket : public acalsim::SimPacket {
public:
	CFU2CPUPacket() {}

	CFU2CPUPacket(const instr& _i, uint32_t _data, operand _a1) : acalsim::SimPacket(), i(_i), data(_data), a1(_a1) {}

	virtual ~CFU2CPUPacket() {}

	void renew(const instr& _i, uint32_t _data, operand _a1);

	void visit(acalsim::Tick _when, acalsim::SimModule& _module) override;

	void visit(acalsim::Tick _when, acalsim::SimBase& _simulator) override;

	const instr& getInstr() { return this->i; }

	const uint32_t getData() { return this->data; }

	const operand getA1() { return this->a1; }

private:
	instr    i;
	uint32_t data;
	operand  a1;
};

#endif
