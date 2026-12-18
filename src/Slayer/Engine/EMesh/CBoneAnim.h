#ifndef CBONEANIM_H
#define CBONEANIM_H

#include "Std3DGeneric.h"
#include "StdMathQuat.h"

// TPrecisionInfo and TKeyFrameSearch are in Std3DGeneric.h.





class TCBoneNodeAnim;
class TCBoneAnim;
class TCBoundBoneAnim;
class TCAnimTime;
class TSimpleMemoryImageManager;




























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
	void MemImage_Define(TSimpleMemoryImageManager* pImage);
	void MemImage_Loaded(int length);
	static bool s_fixupBonenames;
	//
	//
	//
	//
	//
	//
	//
	//
	//
	//
	//
	//
	//
	//
	//
	//
	//
	//
	//
	//
	//
	//
	//
	//
	//
	//
	//
	//
	//
	//
	//
	//
	//
	//
	//
	//
	//
	//
	//
	//
	//
	//
	//
	//
	//
	//
	//
	//
	//
	//
	//
	//
	//
	//
	//
	//
	//
	//
	//
	//
	//
	//
	//
	//
	//
	//
	//
	//
	//
	//
	//
	//
	//
	//
	//
	//
	//
	//
	//
	//
	//
	//
	//
	//
	//
	//
	//
	//
	//
	//
	//
	//
	//
	//
	//
	//
	//
	//
	//
	//
	//
	//
	//
	//
	//
	//
	//
	//
	//
	//
	//
	//
	//
	//
	//
	//
	//
	//
	//
	//
	//
	//
	//
	//
	//
	//
	//
	//
	//
	//
	//
	//
	//
	//
	//
	//
	//
	//
	//
	//
	//
	//
	//
	//
	//
	//
	//
	//
	//
	//
	//
	//
	//
	//
	//
	//
	//
	//
	//
	//
	//
	//
	//
	//
	//
	//
	//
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
	//
	//
};

#include "CIBone.h"
#include "CBoundBoneAnim.h"

#endif
