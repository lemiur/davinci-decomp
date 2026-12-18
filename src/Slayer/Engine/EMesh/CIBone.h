#ifndef CIBONE_H
#define CIBONE_H

// The key-frame searches over a TCBoneNodeAnim's compressed rotation and translation keys.
// CBoneAnim.h includes this file after TCBoneNodeAnim; TCIBone itself is declared in SceneMeshModelInstance.h.










class TBoneRotKeyFrameSearch : public TKeyFrameSearch<TQuat>
{
public:
	TCBoneNodeAnim* pCurrAnim;
	TBoneRotKeyFrameSearch()
	{
		pCurrAnim = 0;
	}

	void SetCurrAnim(TCBoneNodeAnim* pNew);



	TQuat GetDefaultValue();



	bool CheckValid(TQuat& val);




	unsigned short GetKeyTime(unsigned short keyIndex);




	TQuat GetKeyVal(unsigned short keyIndex);







	TQuat Interpolate(TQuat& v0, TQuat& v1, float t);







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

	TVector GetDefaultValue();






	bool CheckValid(TVector& val);




	unsigned short GetKeyTime(unsigned short keyIndex);




	TVector GetKeyVal(unsigned short keyIndex);






	TVector Interpolate(TVector& v0, TVector& v1, float t);






	bool Close(TVector& v0, TVector& v1);










};


#endif




