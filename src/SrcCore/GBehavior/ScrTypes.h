#ifndef SCRTYPES_H
#define SCRTYPES_H
#include "StdBitField.h"

// The compiled character-script data. The debug info records these types (in BasicCharacter.cpp and others)
// but names no header for them, so they live here with their recorded layout.

class TReturnInfo
{
public:
	int indexSequence;
	short tween;
	short skip;
};

class TNegativeFrameRange
{
public:
	short minTick;
	short maxTick;
	short codeCase;
};

// TScrRange -- One range of a sequence's ticks and how it plays (step, tween, repeat).
class TScrRange
{
public:
	int iCode;
	unsigned char type;
	unsigned char pad_1;
	short data0;
	short data1;
	short data2;
	short direction;
	short beginAt;
	short endOn;
	short next;
};

class TScrCategory
{
public:
	char* pDesc;
	char* pMeshName;
	int health;
	float healthRegen;
};

// TScrSequence -- A compiled script sequence: its animation, its ranges and the code it runs.
class TScrSequence
{
public:
	bool valid;
	bool unused;
	bool hasAutomatedSublayer;
	short animTickLength;
	short seqTickLength;
	float playbackScale;
	char* pName;
	char* pAnim;
	char* pStateName;
	char* pCustomLayerString;
	void (*function)();
	short* dExecute;
	int nExecute;
	short codeLoopAnim;
	short codeEnter;
	short codeExit;
	short codeAlways;
	TBitField<64> category;
	TBitField<64> frameMatchCategory;
	int nRanges;
	TScrRange* ranges;
	TNegativeFrameRange* dNegativeRange;
	int nNegativeRange;
	TReturnInfo returnInfo;
	unsigned int ulIndex;

	TScrSequence();
	TScrSequence(const TScrSequence&);
};

// TInitBase_State -- A registered game character state, sorted by priority.
class TInitBase_State
{
public:
	TInitBase_State* pNext;
	char* pName;
	int index;
	int priority;
	int gameCharState;

	TInitBase_State();
	virtual void Setup();
};

#endif // SCRTYPES_H
