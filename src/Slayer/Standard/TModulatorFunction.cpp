// TModulatorFunction.cpp -- built-in modulation functions
#include "TModulatorFunction.h"
#include "stdMemory.h"

float TModulatorFunction::m_fCollision;








TModulatorFunction::TModulatorFunction()
{
	m_fProgram = 1.0f;
}

TModulatorFunction::~TModulatorFunction()
{

}




















































const char* TModulatorFunction::GetName() // NONMATCHING: switch table and pooled string offsets
{

	switch (m_Function) {
	case MOD_NONE:
		return "None";
	case MOD_ZERO:
		return "f(Zero)";
	case MOD_ONE:
		return "f(One)";
	case MOD_LINEAR:
		return "f(Linear)";
	case MOD_SINE:
		return "f(Sine)";
	case MOD_SINE_SQUARED:
		return "f(Sine Squared)";
	case MOD_SQUARED:
		return "f(Squared)";
	case MOD_CUBED:
		return "f(Cubed)";
	case MOD_ROOT_SQUARE:
		return "f(Root Square)";
	case MOD_ROOT_CUBE:
		return "f(Root Cube)";
	case MOD_ONE_MINUS_INPUT:
		return "f(1-input)";
	case MOD_RANDOM:
		return "f(Random)";
	case MOD_TRIANGLE:
		return "f(Triangle)";
	case MOD_PROGRAM1:
		return "f(Program1)";
	case MOD_PROGRAM2:
		return "f(Program2)";
	case MOD_PROGRAM3:
		return "f(Program3)";
	case MOD_PROGRAM4:
		return "f(Program4)";
	case MOD_COLLISION:
		return "f(Collision)";
	}

	return 0;
}




void TModulatorFunction::SetProgramValue(float fValue) { m_fProgram = fValue; }

bool TModulatorFunction::IsName(const char* isname) // NONMATCHING: GetName expansion and comparison result
{
	return StrCmp(GetName(), isname) == 0;
}
