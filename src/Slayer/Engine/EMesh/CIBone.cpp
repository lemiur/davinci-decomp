// Line table: StdHierarchy.h
#include "SceneMeshModelInstance.h"
#include "StdCollide.h"

TCAnimElapsedState* TCIBone::s_dDirtyAnim[16];
int TCIBone::s_nDirtyAnim;

// The VU0 vector interpolation of the standard PS2 math group: dst = from + (to - from) * t.
static inline void InterpolateBoneVector(const TVector& to, const TVector& from, TVector& dst, float t) // ORIGINAL-ASM: VU0 interpolation, the form ps2/ps2StdMathVector.h uses; the helper's name is invented (its recorded name and home are unknown)
{
	TVector* ptr_dst = &dst;
	const TVector* ptr_from = &from;
	const TVector* ptr_to = &to;
	asm
	{
		.set noreorder
		lqc2 vf4, 0(ptr_from)
		lqc2 vf5, 0(ptr_to)
		mfc1 t0, t
		qmtc2 t0, vf6
		vsub.xyzw vf7, vf5, vf4
		vmulaw.xyzw ACC, vf4, vf0w
		vmaddx.xyzw vf8, vf7, vf6x
		sqc2 vf8, 0(ptr_dst)
	}
}

static inline void InterpolateBone(TCIBone* pBone, float tween)
{
	if (tween < 0.001f)
	{
		pBone->rotCur = pBone->rotSrc;
		pBone->transCur = pBone->transSrc;
	}
	else if (tween > 0.999f)
	{
		pBone->rotCur = pBone->rotDst;
		pBone->transCur = pBone->transDst;
	}
	else
	{
		TQuat newRot;
		newRot = MQuatSlerp(pBone->rotSrc, pBone->rotDst, tween, false);
		pBone->rotCur = newRot;
		InterpolateBoneVector(pBone->transDst, pBone->transSrc, pBone->transCur, tween);
	}
}


































































































































TCIBone::TCIBone()
{
	pTemplateBone = 0;
	rotationTM = 0;
	rotationType = (TCBoneRotType)0;
	m_bCurrentChanged = true;
	m_interpLocked = false;

	pTimeState = 0;


	m_LastUpdate = 0; }


TCIBone::~TCIBone()
{
}


/* static */ void TCIBone::DefineHierarchy(const TCBone* pBone, TCIBone* bones) // NONMATCHING: CodeWarrior inlines TQuat/TVector assignments and AddChild at the child sites; retail emits calls at the same sites, 416 bytes against retail's 412
{
	TCIBone* pIBone = &bones[pBone->id];
	TCBone* pScan;

	pIBone->pTemplateBone = const_cast<TCBone*>(pBone);
	pIBone->rotCur = pBone->baseRelRotation;
	pIBone->transCur.Zero();
	pIBone->rotSrc = pIBone->rotDst = pIBone->rotCur;
	pIBone->transSrc = pIBone->transDst = pIBone->transCur;

	for (pScan = pBone->pChild; pScan; pScan = pScan->pSibling)
	{
		TCIBone* pScanIBone = &bones[pScan->id];
		pScanIBone->pTemplateBone = const_cast<TCBone*>(pScan);
		pScanIBone->rotCur = pScan->baseRelRotation;
		pScanIBone->transCur.Zero();
		pScanIBone->rotSrc = pScanIBone->rotDst = pScanIBone->rotCur; pScanIBone->transSrc = pScanIBone->transDst = pScanIBone->transCur;
		for (TCBone* pChild = pScan->pChild; pChild; pChild = pChild->pSibling) { DefineHierarchy(pChild, bones); pScanIBone->AddChild(&bones[pChild->id]); } pIBone->AddChild(pScanIBone); }
}

// UNWRITTEN: void TCIBone::UpdateCustomBoneData(const TBoneUpdateContext& context)
// {
//   TMatrix4 finalBoneTM;
//   TMatrix4 tmpTM;
//   TMatrix4 boneForward;
//   TMatrix4 thisBoneTMTmp;
//   TMatrix4 finalBoneTMTmp;
//   unsigned char bNegParity;
//   TVector scale;
//   TQuat currRot;
//   TQuat newRot;
//   TQuat intRot;


























































































































































































// }










// UNWRITTEN: /* static, or a member that never reads this */ void TCIBone::UpdateMatrices(int, TCIBone* pRoot, TMatrix4* pBoneMatrices, const TMatrix4& parent, bool bCalcingRenderMatrices, const TMatrix4& modelToWhateverTM, const TMatrix4& worldToCameraTM, const TMatrix4* scaleTM, unsigned int UpdateCount)
// {
//   TMatrix4 tmpTM;
//   TBoneUpdateContext context;
//   TStackEntry* pEntry;
//   TStackEntry* pEntryParent;
//   TCIBone* pThis;


































































































































































// }




































































































































































































































































































































































// UNWRITTEN: /* static */ void TCIBone::UpdateBoneMatrix(TCIBone* pBoneToUpdate, TMatrix4* pBoneMatrices, const TMatrix4& parent, bool bCalcingRenderMatrices, const TMatrix4& modelToWhateverTM, const TMatrix4& worldToCameraTM, const TMatrix4* scaleTM, unsigned int UpdateCount)
// {
//   TMatrix4 tmpTM;
//   TBoneUpdateContext context;
//   TCIBone* pRoot;
//   TCIBone* pParent;
//   TCIBone* pChild;
//   TStackEntry* pEntry;
//   TStackEntry* pEntryParent;
//   TStackEntry* pEntry;
//   TStackEntry* pEntryParent;
//   TCIBone* pThis;










































































































































// }






/* static */ void TCIBone::UpdateBoneAnimation(int NumberOfBones, TCIBone* pRoot) // NONMATCHING: retail reserves one extra 16-byte stack slot (sp+0x60) left by an eliminated TQuat temporary in the lock branch; every other instruction aligns, 139/143 words
{
	TCIBone* pBone;
	g_pSPRMem->m_id = 0;
	int Count;
	TCAnimElapsedState* pTimeState;




	pBone = pRoot;
	for (Count = NumberOfBones; Count > 0; )
	{
		pTimeState = pBone->pTimeState;
		if (pTimeState)
		{
			if (pTimeState->m_dirtyDst | pTimeState->m_dirtyInterp | pBone->m_interpLocked)
			{
				if (pBone->m_interpLocked)
				{
					InterpolateBone(pBone, pTimeState->m_interpElapsed);
					pBone->m_bCurrentChanged = true;
				}
				else {
					if (pTimeState->m_dirtyDst)
					{
						if (!pTimeState->m_transitioned)
						{
							pBone->rotCur = pBone->rotDst; pBone->transCur = pBone->transDst; pBone->m_bCurrentChanged = true;
							pBone->rotSrc = pBone->rotCur; pBone->transSrc = pBone->transCur;
						}

						pBone->SetDst();

						if (!pTimeState->m_inUpdateList)
						{

							pTimeState->m_inUpdateList = true;
							s_dDirtyAnim[s_nDirtyAnim++] = pTimeState;
						}
					}

					InterpolateBone(pBone, pTimeState->m_interpReturn); pBone->m_bCurrentChanged = true;
				}
			}
		}

		Count--, pBone++;
	}



}




// UNWRITTEN: void TCIBone::SetDst()
// {
//   float curTime;









































// }
