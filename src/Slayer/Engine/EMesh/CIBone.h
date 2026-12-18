#ifndef CIBONE_H
#define CIBONE_H

// The key-frame searches over a TCBoneNodeAnim's compressed rotation and translation keys.
// CBoneAnim.h includes this file after TCBoneNodeAnim; TCIBone itself is declared in SceneMeshModelInstance.h.
class TBoneUpdateContext
{
public:
	bool bCalcingRenderMatrices;
	const TMatrix4* scaleTM;
	const TMatrix4* modelToWhateverTM;
	const TMatrix4* thisBoneTM;
	const TMatrix4* worldToCameraTM;
	const TMatrix4* parent;
};
class TBoneRotKeyFrameSearch : public TKeyFrameSearch<TQuat>
{
public:
	TCBoneNodeAnim* pCurrAnim;
	TBoneRotKeyFrameSearch()
	{
		pCurrAnim = 0;
	}

	void SetCurrAnim(TCBoneNodeAnim* pNew); // retail calls it out of line from TCIBoneRootAnim (ctor, Init, Transition): its inline body (one line) was not visible there


	TQuat GetDefaultValue()
	{
		return TQuat(true);
	}

	bool CheckValid(TQuat& val);




	unsigned short GetKeyTime(unsigned short keyIndex);




	TQuat GetKeyVal(unsigned short keyIndex);








	TQuat Interpolate(TQuat& v0, TQuat& v1, float t) { return MQuatSlerp(v0, v1, t, true); }






	bool Close(TQuat& v0, TQuat& v1);
















};

class TBoneTranKeyFrameSearch : public TKeyFrameSearch<TVector>
{
public:
	TCBoneNodeAnim* pCurrAnim;

	void SetCurrAnim(TCBoneNodeAnim* pNew);


	TBoneTranKeyFrameSearch()
	{
		pCurrAnim = 0;
	}

	TVector GetDefaultValue()
	{
		TVector v;
		v.Zero();
		return v;
	}

	bool CheckValid(TVector& val);




	unsigned short GetKeyTime(unsigned short keyIndex);




	TVector GetKeyVal(unsigned short keyIndex);






	TVector Interpolate(TVector& v0, TVector& v1, float t)
	{
		return v0 * (1.0f - t) + v1 * t;
	}



	bool Close(TVector& v0, TVector& v1);










};


#endif




