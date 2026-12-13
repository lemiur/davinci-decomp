// TModulatorFunction.cpp -- built-in modulation functions
#include "TModulatorFunction.h"
#include "stdMemory.h"

float TModulatorFunction::m_fCollision;







// TModulatorFunction::TModulatorFunction -- Initialize the program value to one.
TModulatorFunction::TModulatorFunction()
{
	m_fProgram = 1.0f;
}
// TModulatorFunction::~TModulatorFunction
TModulatorFunction::~TModulatorFunction()
{

}



















































// TModulatorFunction::GetName -- Return the display name associated with the current function.
const char* TModulatorFunction::GetName()
{

	switch (m_Function) {
	case MF_PASSTHRU:
		return "None";
	case MF_ZERO:
		return "f(Zero)";
	case MF_ONE:
		return "f(One)";
	case MF_LINEAR:
		return "f(Linear)";
	case MF_SIN:
		return "f(Sine)";
	case MF_SINSQ:
		return "f(Sine Squared)";
	case MF_SQUARED:
		return "f(Squared)";
	case MF_CUBED:
		return "f(Cubed)";
	case MF_ROOTSQ:
		return "f(Root Square)";
	case MF_ROOTCUBE:
		return "f(Root Cube)";
	case MF_ONE_MINUS_INPUT:
		return "f(1-input)";
	case MF_RANDOM:
		return "f(Random)";
	case MF_TRIANGLE:
		return "f(Triangle)";
	case MF_PROGRAM1:
		return "f(Program1)";
	case MF_PROGRAM2:
		return "f(Program2)";
	case MF_PROGRAM3:
		return "f(Program3)";
	case MF_PROGRAM4:
		return "f(Program4)";
	case MF_COLLISION:
		return "f(Collision)";
	}

	return 0;
}



// TModulatorFunction::SetProgramValue
void TModulatorFunction::SetProgramValue(float fValue) { m_fProgram = fValue; }
// TModulatorFunction::IsName
bool TModulatorFunction::IsName(const char* isname)
{
	return StrCmp(GetName(), isname) == 0 ? 1 : 0;
}
