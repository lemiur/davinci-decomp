#ifndef TMODULATOR_H
#define TMODULATOR_H

#include "StdString.h"

class TArchive;

// Enumerator spellings inferred from the name and value switch tables.
enum ModFunction
{
	MOD_NONE,
	MOD_ZERO,
	MOD_ONE,
	MOD_LINEAR,
	MOD_SINE,
	MOD_SINE_SQUARED,
	MOD_SQUARED,
	MOD_CUBED,
	MOD_ROOT_SQUARE,
	MOD_ROOT_CUBE,
	MOD_ONE_MINUS_INPUT,
	MOD_RANDOM,
	MOD_TRIANGLE,
	MOD_PROGRAM1,
	MOD_PROGRAM2,
	MOD_PROGRAM3,
	MOD_PROGRAM4,
	MOD_COLLISION
};

enum
{
	MODULATOR_BASE,
	MODULATOR_TABLE,
	MODULATOR_FUNCTION
};





































class TModulator
{
public:
	TModulator();
	~TModulator();

	virtual float GetValue(float input) = 0;


	virtual void SetFunction(ModFunction) {}
	virtual ModFunction GetFunction() { return MOD_ZERO; }
	virtual void SetProgramValue(float fValue) = 0;


	virtual void GenerateTable() {}
	virtual void AppendKnot(int, float, float) {}
	virtual void ClearKnots() {}


	virtual bool SetName(const char*) { return false; }
	virtual bool SetName(TString) { return false; }
	virtual const char* GetName() = 0;
	virtual bool IsName(const char*) { return false; }


	virtual int GetType() { return MODULATOR_BASE; }
	virtual bool Serialize(TArchive&) = 0;
};

#endif
