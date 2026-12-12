#ifndef TMODULATORFUNCTION_H
#define TMODULATORFUNCTION_H

#include "TModulator.h"
#include "StdMathTrig.h"
#include <stdlib.h>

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









	virtual bool SetName(const char*) { return false; }
	virtual bool SetName(TString) { return false; }


	virtual void SetFunction(ModFunction newFunc) { m_Function = newFunc; }
	virtual ModFunction GetFunction() { return m_Function; }
	virtual int GetType() { return MODULATOR_FUNCTION; }
	virtual bool Serialize(TArchive&);

private:
	ModFunction m_Function;
	float m_fProgram;
};
inline float TModulatorFunction::GetValue(float input) // NONMATCHING: switch dispatch and VU0 sine expansion
{
	float fReturn;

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
	case MOD_SINE_SQUARED:
		fReturn = MSin(input);
		break;
	case MOD_SQUARED:
		return input * input;

	case MOD_CUBED: return input * input * input;

	case MOD_ROOT_SQUARE: return MSqrt(input);

	case MOD_ROOT_CUBE:
		fReturn = MSqrt(MSqrt(input)); // QUIRK: the "Root Cube" arm takes two square roots.
		break;

	case MOD_ONE_MINUS_INPUT:
		fReturn = 1.0f - input;
		break;
	case MOD_RANDOM:
		fReturn = (1.0f / RAND_MAX) * rand();
		break;

	case MOD_TRIANGLE:
		if (input < 0.5f)
			fReturn = 2.0f * input;
		else fReturn = 2.0f * (1.0f - input);
		break;
	case MOD_PROGRAM1:
	case MOD_PROGRAM2:
	case MOD_PROGRAM3:
	case MOD_PROGRAM4:
		fReturn = m_fProgram;
		break;
	case MOD_COLLISION: fReturn = m_fCollision; break;
	default: return input;
	}
	return fReturn;
}

inline bool TModulatorFunction::Serialize(TArchive&) { return false; }

#endif
