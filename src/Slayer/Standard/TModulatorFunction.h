#ifndef TMODULATORFUNCTION_H
#define TMODULATORFUNCTION_H

#include "TModulator.h"
#include "StdMathTrig.h"
#include <stdlib.h>
// Program modes use the instance value. Collision mode reads a shared value.
class TModulatorFunction : public TModulator
{
public:
	TModulatorFunction();
	virtual ~TModulatorFunction();

	virtual float GetValue(float input);
	virtual void SetProgramValue(float fValue);
	virtual const char* GetName();
	virtual bool IsName(const char* isname);

	static float m_fCollision;








	// TModulatorFunction::SetName -- Built-in functions have fixed names.
	virtual bool SetName(const char*) { return false; }
	virtual bool SetName(TString) { return false; }

	// TModulatorFunction::SetFunction
	virtual void SetFunction(ModFunction newFunc) { m_Function = newFunc; }
	virtual ModFunction GetFunction() { return m_Function; }
	virtual int GetType() { return MODULATOR_FUNCTION; }
	virtual bool Serialize(TArchive&);
private:
	ModFunction m_Function;
	float m_fProgram;
};
// TModulatorFunction::GetValue -- Evaluate the selected curve or read a program or collision value.
inline float TModulatorFunction::GetValue(float input)
{
	float fReturn = input;

	switch (m_Function)
	{
	case MOD_NONE:
	case MOD_LINEAR:
		fReturn = input;
		break;
	case MOD_ZERO: fReturn = 0.0f;
		break;
	case MOD_ONE: fReturn = 1.0f;
		break;
	case MOD_SINE:
	case MOD_SINE_SQUARED: // QUIRK: both sine modes return the same unsquared value.
		fReturn = MSin(input);
		break;
	case MOD_SQUARED:
		return input * input;

	case MOD_CUBED: return input * input * input;

	case MOD_ROOT_SQUARE: return sqrtf(input);

	case MOD_ROOT_CUBE:
		fReturn = sqrtf(sqrtf(input)); // QUIRK: the "Root Cube" arm takes two square roots.



		break;
	case MOD_ONE_MINUS_INPUT: fReturn = 1.0f - input;
		break;
	case MOD_RANDOM: fReturn = (1.0f / RAND_MAX) * rand();
		break;

	case MOD_TRIANGLE:
		if (input < 0.5f) fReturn = 2.0f * input;
		else fReturn = 2.0f * (1.0f - input);
		break;
	case MOD_PROGRAM1:
	case MOD_PROGRAM2:
	case MOD_PROGRAM3:
	case MOD_PROGRAM4:
		fReturn = m_fProgram;
		break;
	case MOD_COLLISION: fReturn = m_fCollision; break;


	}
	return fReturn;
}
// TModulatorFunction::Serialize -- Function modulators do not serialize a table.
inline bool TModulatorFunction::Serialize(TArchive&) { return false; }

#endif
