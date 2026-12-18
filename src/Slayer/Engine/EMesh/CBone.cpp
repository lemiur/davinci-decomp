// Line table: CBoneAnim.h
#include "SceneMeshModelInstance.h"

















/* static */ TCBone* TCBone::DefineFromBaseMesh(TMeshModel* pOwner, TMMesh* pMesh, int srcBoneIdx, TArray<TCBone*>& dBone, const TMatrix4& parentTMInverse) // NONMATCHING: register allocation: retail keeps srcBoneIdx in s1 and re-reads pMesh->m_pModel and (short)srcBoneIdx inside the child loop, ours hoists them
{
	TMBone* pSrc = &pMesh->m_pModel->dBones[srcBoneIdx];

	TCBone* pDst = new TCBone;
	pDst->pNodeName = pSrc->name;
	pDst->id = dBone.Add(pDst);
	pDst->pBaseTMInverse = &pSrc->baseTMInv;
	pDst->pOwner = pOwner;

	TMatrix4 forward;
	forward.Inverse(*pDst->pBaseTMInverse);

	TMatrix4 parentRelTM = forward * parentTMInverse;
	pDst->baseRelPosition = parentRelTM.rl;
	pDst->baseRelRotation = MQuatFromMatrix(parentRelTM);

	for (int i = 0; i < pMesh->m_pModel->dBones.Length(); i++)
	{
		if (pMesh->m_pModel->dBones[i].parentIndex == (short)srcBoneIdx)
			pDst->AddChild(DefineFromBaseMesh(pOwner, pMesh, i, dBone, *pDst->pBaseTMInverse));
	}
	return pDst;
}























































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
