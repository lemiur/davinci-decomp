#ifndef TMODULATOR_H
#define TMODULATOR_H

#include "StdString.h"

class TArchive;

// Enumerator spellings inferred from the name and value switch tables.
enum ModFunction
{
	MF_PASSTHRU,
	MF_ZERO,
	MF_ONE,
	MF_LINEAR,
	MF_SIN,
	MF_SINSQ,
	MF_SQUARED,
	MF_CUBED,
	MF_ROOTSQ,
	MF_ROOTCUBE,
	MF_ONE_MINUS_INPUT,
	MF_RANDOM,
	MF_TRIANGLE,
	MF_PROGRAM1,
	MF_PROGRAM2,
	MF_PROGRAM3,
	MF_PROGRAM4,
	MF_COLLISION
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
	virtual ModFunction GetFunction() { return MF_ZERO; }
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
