#ifndef CBOUNDBONEANIM_H
#define CBOUNDBONEANIM_H

// A bone animation bound to a mesh model: the root and origin keys plus the compressed minimum-height track.
// CBoneAnim.h includes this file after TCBoneAnim.

// TValRange, TValPrecision and TCompValKey: the debug info records them in CIBoneRootAnim.cpp and CBoundBoneAnim.cpp
// only, with no header; this is the lowest recorded header both units reach.
class TValRange
{
public:
	float minVal;
	float maxVal;
};

class TValPrecision
{
public:
	unsigned char p;
};

class TCompValKey
{
public:
	unsigned char bits[1];
};

class TBoneRotKeyFrameSearch;
class TBoneTranKeyFrameSearch;
class TBoundHeightKeyFrameSearch;
class TMeshModel;

class TCBoundBoneAnim
{
public:
	TCBoneAnim* pTemplateAnim;
	short nameHash;
	unsigned short timeAndDate_16bit;
	float basePoseRootHeight;
	float absMinY;
	TValRange minYRange;
	unsigned char numMinYVals_8bit;
	TValPrecision valPrecision;
	unsigned char meshBoneIndices[6];

	TCompValKey* GetMinYKeys() { return (TCompValKey*)(this + 1); }

	static TCBoundBoneAnim* BindAnim(short animIndex, TCBoneAnim* pAnimation, TMeshModel& mesh, bool bCinematic, float verticalOffset, bool forceZeroBinding);
	static TQuat GetRootRotFast(float time, TBoneRotKeyFrameSearch& rootRotKeySearch);
	TVector GetRootTranFast(float time, TBoneTranKeyFrameSearch& rootTranKeySearch, TBoundHeightKeyFrameSearch& boundKeySearch);
	static TQuat GetOriginRotFast(float time, TBoneRotKeyFrameSearch& originRotKeySearch);
	TVector GetOriginTranFast(float time, TBoneTranKeyFrameSearch& originTranKeySearch, TBoundHeightKeyFrameSearch& boundKeySearch);
};




















































class TBoundHeightKeyFrameSearch : public TKeyFrameSearch<float>
{
public:
	TCBoundBoneAnim* m_pTemplateAnim;

	void SetCurrAnim(TCBoundBoneAnim* pNew);


	float GetDefaultValue()
	{
		return 0.0f;
	}

	bool CheckValid(float& val);




	unsigned short GetKeyTime(unsigned short keyIndex);





	float GetKeyVal(unsigned short keyIndex);





	float Interpolate(float& v0, float& v1, float t)
	{
		return v0 * (1.0f - t) + v1 * t;
	}



	bool Close(float& v0, float& v1);






};


// TCBanFile: a mesh model's block of bound animations as streamed from its .ban file; recorded in CBoundBoneAnim.cpp only.
class TCBanFile
{
public:
	unsigned int version;
	int size;
	unsigned short nBoundAnims;
	unsigned int meshTimeAndDate;
	unsigned int meshSize;
	int offsetBoundAnimOffsets;

	static TCBanFile* Create(TArray<TCBoundBoneAnim*>& boundAnims);
};

#endif



