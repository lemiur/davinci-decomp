// Line table: StdMathQuat.h, EGlobalAnimKeys.h, Std3DGeneric.h, CBoneAnim.h, StdMathTrig.h, CIBone.h, CBoundBoneAnim.h
#include "SceneMeshModelInstance.h"







TCIBoneRootAnim::TCIBoneRootAnim()
{
	SetCurrAnim(0);

	for (int i = 0; i < 6; i++)
		m_attachedKeys[i] = 0;
}






























TCIBoneRootAnim::~TCIBoneRootAnim()
{
	for (int i = 0; i < 6; i++)
	{
		if (m_attachedKeys[i])
		{
			delete m_attachedKeys[i];
			m_attachedKeys[i] = 0;
		}
	}
}

void TCIBoneRootAnim::FreezeSrc()
{
	m_originKeys.curKey = m_originKeys.cur;
	m_rootKeys.curKey = m_rootKeys.cur;

	for (int aa = 0; aa < 6; aa++)
	{
		if (m_attachedKeys[aa])
			m_attachedKeys[aa]->curKey = m_attachedKeys[aa]->cur;
	}
}

void TCIBoneRootAnim::Init(TCBoundBoneAnim* pTemplateAnim, const TCAnimTime& time, int priority, bool bUseRootRel)
{
	m_priority = priority;
	m_bUseRootRel = bUseRootRel;

	SetCurrAnim(pTemplateAnim);

	SetDst(time, 0, 0);

	m_tmodeTrans = 0;
	m_tmodeRot = 0;


	m_originKeys.curKey = m_originKeys.nextKey;
	m_rootKeys.curKey = m_rootKeys.nextKey;

	for (int i = 0; i < 6; i++)
	{
		if (m_attachedKeys[i])
		{
			m_attachedKeys[i]->curKey = m_attachedKeys[i]->nextKey;
		}
	}


	m_originKeys.cur = m_originKeys.curKey;
	m_rootKeys.cur = m_rootKeys.curKey;

	for (int i = 0; i < 6; i++)
	{
		if (m_attachedKeys[i])
		{
			m_attachedKeys[i]->cur = m_attachedKeys[i]->curKey;
		}
	}
}

// UNWRITTEN: void TCIBoneRootAnim::Transition(TCBoundBoneAnim* pTemplateAnim, const TCAnimTime& time, TCharTMUpdate* pUpdate)
// {
//   TCBoundBoneAnim* pOldAnim;
//   TVector rootTranChange;
//   TQuat originRotation;
//   int i;
//   TRTKey delta;



























































































// }



































// UNWRITTEN: void TCIBoneRootAnim::SetDst(const TCAnimTime& tickTimeIn, unsigned int loop, TCharTMUpdate* pUpdate)
// {
//   TCBoundBoneAnim* pBoundAnim;
//   int nKeys;
//   float time;
//   unsigned short i;
//   TRTKey k0;
//   TRTKey k1;
//   unsigned char initializeAttachment;
//   TRTKey oa;
//   TRTKey ob;
//   int i0;
//   int i1;
//   TRTKey delta;














































































































// }

TVector TCIBoneRootAnim::GetOriginTranFast(short tickTime)
{
	return m_pTemplateBoundBoneAnim->GetOriginTranFast(tickTime, m_boundOriginTranSearch, m_boundBoneValSearch);
}

TQuat TCIBoneRootAnim::GetOriginRotFast(short tickTime)
{
	return m_pTemplateBoundBoneAnim->GetOriginRotFast(tickTime, m_boundOriginRotSearch);
}

TVector TCIBoneRootAnim::GetRootTranFast(short tickTime)
{
	return m_pTemplateBoundBoneAnim->GetRootTranFast(tickTime, m_boundRootTranSearch, m_boundBoneValSearch);
}

TQuat TCIBoneRootAnim::GetRootRotFast(short tickTime)
{
	return m_pTemplateBoundBoneAnim->GetRootRotFast(tickTime, m_boundRootRotSearch);
}

// UNWRITTEN: void TCIBoneRootAnim::Interp(float t)
// {
//   unsigned short i;










// }
