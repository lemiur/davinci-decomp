// Line table: CBoneAnim.h
#include "SceneMeshModelInstance.h"

















// UNWRITTEN: /* static */ TCBone* TCBone::DefineFromBaseMesh(TMeshModel* pOwner, TMMesh* pMesh, int srcBoneIdx, TArray<TCBone*>& dBone, const TMatrix4& parentTMInverse)
// {
//   TMBone* pSrc;
//   TCBone* pDst;
//   TMatrix4 forward;
//   TMatrix4 parentRelTM;
//   int i;
















// }























































// UNWRITTEN: void TCBone::FindBoneToModelTMsRecursiveFast(short animIndex, short frame, TMatrix4& parentTM, TArray<TMatrix4>& boneTMs, TArray<TBoneRotKeyFrameSearch>& dRotSearch, TArray<TBoneTranKeyFrameSearch>& dTranSearch)
// {
//   TMatrix4 boneTM;
//   TMatrix4 animTM;
//   TQuat rot;
//   TVector tran;
//   TCBone* pScan;











































// }




TCBoneNodeAnim* TCBone::GetBoneNodeAnim(short anim)
{
	unsigned char indexValue;
	indexValue = pOwner->m_pSkinned->m_dSkeletonMappingRawData[pOwner->m_pSkinned->m_dAnim_IndexSkeletonRemap[anim]][id];
	if (indexValue == 255)
		return 0;
	return pOwner->QueryBoneAnim(anim)->GetBone(indexValue);
}
