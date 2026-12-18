#ifndef CBONEANIM_H
#define CBONEANIM_H

#include "Std3DGeneric.h"
#include "StdMathQuat.h"

class TPrecisionInfo
{
public:
	unsigned char p;
};

class TCBoneNodeAnim;
class TCBoneAnim;
class TCBoundBoneAnim;
class TCAnimTime;

template <class T>
class TKeyFrameSearch
{
public:
	T m_lastLowKeyVal;
	T m_lastVal;
	T m_lastHighKeyVal;
	unsigned short m_lastLowKeyIndex;
	unsigned short m_lastLowKeyTime;
	unsigned short m_lastTime;
	unsigned short m_lastHighKeyTime;
	float m_invKeyIntervalDuration;
	unsigned char m_bSet;
	unsigned short m_nKey;

	TKeyFrameSearch()
	{
		m_bSet = 0;
		m_nKey = 0;
	}
	virtual T GetDefaultValue() = 0;
	virtual bool CheckValid(T& value) = 0;
	virtual unsigned short GetKeyTime(unsigned short tick) = 0;
	virtual T GetKeyVal(unsigned short tick) = 0;
	virtual T Interpolate(T&, T&, float) = 0;
	virtual bool Close(T&, T&) = 0;
};

// TBoneRotKeyFrameSearch and TBoneTranKeyFrameSearch are in CIBone.h, TBoundHeightKeyFrameSearch in CBoundBoneAnim.h:
// both are included at the end of this file, after TCBoneNodeAnim and TCBoneAnim.








































class TCSecondaryAnim
{
public:
	int size;
	unsigned short boneIndex;
	unsigned short nTranKeys;
	unsigned short nRotKeys;
	TPrecisionInfo precisionInfo;
	TBoundBox tranRange;
	TQuatRange quatRange;
	int offsetTranKeys;
	int offsetRotKeys;

	// The key values follow the structure, at the offsets above.
	//
	//
	//
	//
	//
	//
	//
	//
	//
	//
	//
	//
	TCompRotKey* GetRotKeys() { return (TCompRotKey*)((unsigned char*)this + offsetRotKeys); }
	TCompTranKey* GetTranKeys() { return (TCompTranKey*)((unsigned char*)this + offsetTranKeys); }
};

class TCBoneNodeAnim
{
public:
	int size;
	unsigned short nRotKeys;
	unsigned short nTranKeys;
	TBoundBox* pTranRange;
	TQuatRange quatRange;
	TPrecisionInfo precisionInfo;
	int offsetRotKeys;
	int offsetTranKeys;
	unsigned short boneNameIndex;

	// The key blocks follow the structure at offsetRotKeys and offsetTranKeys.
	//
	//
	//
	//
	//
	//
	//
	//
	//
	//
	//
	//
	//
	//
	//
	//
	//
	//
	//
	//
	//
	//
	//
	//
	//
	//
	//
	//
	//
	//
	//
	//
	//
	//
	//
	//
	//
	//
	//
	//
	//
	//
	//
	//
	//
	//
	//
	//
	//
	//
	//
	//
	//
	//
	//
	//
	//
	//
	//
	//
	//
	//
	//
	//
	//
	//
	//
	//
	//
	//
	//
	//
	//
	//
	//
	//
	//
	//
	//
	//
	//
	//
	//
	//
	//
	//
	//
	//
	//
	//
	//
	//
	//
	//
	//
	//
	//
	//
	//
	//
	//
	//
	//
	//
	//
	//
	//
	//
	//
	//
	// The key blocks follow the structure.
	//
	//
	//
	TCompRotKey* GetRotKeys() const { return (TCompRotKey*)((unsigned char*)this + offsetRotKeys); }
	TCompTranKey* GetTranKeys() const { return (TCompTranKey*)((unsigned char*)this + offsetTranKeys); }
};

class TCBoneAnim
{
public:
	int size;
	char name[0x20];
	unsigned int timeAndDate;
	unsigned short nTicks;
	unsigned char transMode;
	unsigned char processingQuality;
	unsigned short nBones;
	unsigned short flags;
	int offsetBoneOffsets;
	int offsetSecondaryAnims[6]; // DWARF: array of 6 ints (0x18 bytes)
	TBoundBox rootTranRange;
	TBoundBox bonesTranRange;
	int offsetAHO;

	// The bone offsets and secondary animations follow the structure.
	//
	//
	//
	//
	//
	//
	//
	//
	//
	//
	//
	//
	//
	//
	//
	//
	//
	//
	//
	//
	//
	//
	//
	//
	//
	//
	//
	//
	//
	//
	//
	//
	//
	//
	//
	//
	//
	//
	//
	//
	//
	//
	//
	//
	//
	//
	//
	//
	//
	//
	//
	//
	//
	//
	//
	//
	//
	//
	//
	//
	//
	//
	//
	//
	//
	//
	//
	//
	//
	//
	//
	//
	//
	//
	//
	//
	//
	//
	//
	//
	//
	//
	//
	//
	//
	//
	//
	//
	//
	//
	//
	//
	//
	//
	//
	//
	//
	//
	//
	//
	//
	//
	//
	//
	//
	//
	//
	//
	//
	//
	//
	//
	//
	//
	//
	//
	//
	//
	//
	//
	//
	//
	//
	//
	//
	//
	//
	//
	//
	//
	//
	//
	//
	//
	//
	//
	//
	//
	//
	//
	//
	//
	//
	//
	//
	//
	//
	//
	//
	//
	//
	//
	//
	//
	//
	//
	//
	//
	//
	//
	//
	//
	//
	//
	//
	//
	//
	//
	//
	//
	//
	//
	//
	//
	//
	//
	//
	//
	//
	//
	//
	TCBoneNodeAnim* GetBone(unsigned short boneIndex) const
	{
		return (TCBoneNodeAnim*)((unsigned char*)this + ((int*)((unsigned char*)this + offsetBoneOffsets))[boneIndex]);
	}
	TCBoneNodeAnim* GetBone(unsigned short boneIndex)
	{
		return (TCBoneNodeAnim*)((unsigned char*)this + ((int*)((unsigned char*)this + offsetBoneOffsets))[boneIndex]);
	}
};

#include "CIBone.h"
#include "CBoundBoneAnim.h"

#endif
