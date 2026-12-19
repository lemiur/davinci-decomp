#include "GMAttachment.h"
#include "GInterface.h"
#include "EGInterface.h"
#include "SceneMeshModelInstance.h"





































TGMAttachment::TGMAttachment(const TIDString& strName, const TMatrix4& mOffset, const TMatrix4* pmBase, bool bMayaTransform) : m_pmBase(pmBase), m_name(strName), m_fScale(1.0f), m_hAnim(0), m_BoneIndex(-1), m_bMayaTransform(bMayaTransform), m_bDelete(false)
{







	SetOffset(mOffset);
}

TGMAttachment::TGMAttachment(const TIDString& name, const TIDString& boneName, const TMatrix4& offset, const TMatrix4* pBase, bool mayaTransform) : m_pmBase(pBase), m_name(name), m_fScale(1.0f), m_bone(boneName), m_hAnim(0), m_BoneIndex(-1), m_bMayaTransform(mayaTransform), m_bDelete(false)
{








	SetOffset(offset);
}

TMatrix4 TGMAttachment::GetWorld() const // NONMATCHING: retail inlines GetOffset here though it is defined later in the file, and copies the result through a spilled return pointer
{



	if (m_hAnim && m_BoneIndex != -1)
		m_pmBase = &g_pGInterface->pBoneAnim->Model_GetBoneMatrix(m_hAnim, m_BoneIndex);

	if (m_pmBase)
	{
		TMatrix4 tmScaledOffset = GetOffset();
		tmScaledOffset.rl *= m_fScale;

		TMatrix4 tmReturn = tmScaledOffset * *m_pmBase;

		if (m_bMayaTransform)
		{




			tmReturn.rx = -tmReturn.rx;
		}
		return tmReturn;
	}


	return GetOffset();

}





TMatrix4 TGMAttachment::GetOffset() const
{
	TMatrix4 dst;
	m_offsetRot.MakeMatrix(dst);
	dst.rl = m_offsetPos;
	return dst;
}


TMatrix4 TGMAttachment::GetOffsetInverse() const // NONMATCHING: retail default-constructs the return value before copying mInverse into it (three dead member-address adds)
{
	TMatrix4 mInverse;
	TMatrix4 mForward = GetOffset();
	mInverse.Inverse(mForward);
	return mInverse;
}


void TGMAttachment::SetupBone(void* hAnim, TIDString pBoneName)
{
	if (pBoneName.IsEmpty())
		pBoneName = m_bone;
	else
		m_bone = pBoneName;

	m_hAnim = hAnim;
	if (m_hAnim)
		g_pGInterface->pBoneAnim->Model_GetBone(m_hAnim, pBoneName, m_BoneIndex);

	if (m_BoneIndex != -1)
		m_pmBase = &g_pGInterface->pBoneAnim->Model_GetBoneMatrix(m_hAnim, m_BoneIndex);
}
