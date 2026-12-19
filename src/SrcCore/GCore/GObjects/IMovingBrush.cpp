#include "IMovingBrush.h"
#include "InstanceManager.h"
#include "GO.h"
#include "ICharacter.h"
#include "TCinematics.h"
#include "TCinematic.h"
#include "IPortal.h"
#include "Manager_Object.h"
// DoAction's flags, one bit each in this order, as the editor lists them for the
// trigger and untrigger actions.
static char* s_dActionDesc[] = { "Reset Time", "Reset Direction", "Start", "Stop", "Toggle Moving", "Toggle Direction", "Toggle Looping", "Move Positive Only", "Move Negative Only", 0 };

// Retail's string pool also holds four message names ("warptotime", "setspeed",
// "accelerate", "decelerate"); the code that used them was stripped as unreferenced.








































IMPLEMENT_INSTANCE(IMovingBrush, "")
IMovingBrush::IMovingBrush()
	: m_bInitialized(false), m_updateChildPositions(true), m_bInitiallyMoving(false), m_bInitiallyLooping(false), m_bLoopsBackAndForth(false), m_bSplineOverridesToggleDirection(true), m_nTriggerAction(0x7), m_nUnTriggerAction(0x8), m_bFirstMove(true), m_bLooping(false), m_bInternalCinePlayCall(false)
{











	managerFlags |= 0x8;
	managerFlags |= 0x1;

	m_lighting.shadowSceneFromStatic = true;
	m_lighting.receiveSceneShadows = true;
	m_blockPathNodes = false;

	m_dChildData.Clear();
}

IMovingBrush::~IMovingBrush()
{
}

void IMovingBrush::Prop_Serialize()
{
	IBrushPersistent::Prop_Serialize();

	__s_IMovingBrushScriptDef.Prop_AddBool("Initially Moving?", m_bInitiallyMoving, 0);
	__s_IMovingBrushScriptDef.Prop_AddBool("Initially Looping?", m_bInitiallyLooping, 0);
	__s_IMovingBrushScriptDef.Prop_AddBool("Loops Back-and-Forth", m_bLoopsBackAndForth, 0);
	__s_IMovingBrushScriptDef.Prop_AddBool("Spline Overrides Toggle Direction", m_bSplineOverridesToggleDirection, 0);


	__s_IMovingBrushScriptDef._fl_Prop_AddFlg_Begin("Trigger Action", m_nTriggerAction, 0, __FILE__, __LINE__);
	for (unsigned int iFlag = 1, nIndex = 0; iFlag < 0x200; iFlag <<= 1, nIndex++)
	{
		__s_IMovingBrushScriptDef.Prop_AddFlgBit(s_dActionDesc[nIndex], m_nTriggerAction, 0, iFlag);
	}
	__s_IMovingBrushScriptDef.Prop_AddFlg_End();

	__s_IMovingBrushScriptDef._fl_Prop_AddFlg_Begin("UnTrigger Action", m_nUnTriggerAction, 0, __FILE__, __LINE__);
	for (unsigned int iFlag = 1, nIndex = 0; iFlag < 0x200; iFlag <<= 1, nIndex++)
	{
		__s_IMovingBrushScriptDef.Prop_AddFlgBit(s_dActionDesc[nIndex], m_nUnTriggerAction, 0, iFlag);
	}
	__s_IMovingBrushScriptDef.Prop_AddFlg_End();

}

bool IMovingBrush::Init()
{
	bool bSuccess = IBrushPersistent::Init();
	if (m_pCinematics)
	{

		Cine_Select(0);


		m_bLooping = m_bInitiallyLooping;
		m_pCinematics->EnableLooping(m_bLooping && !m_bLoopsBackAndForth);

		if (m_bInitiallyMoving)
			Cine_Play(CINESTATE_PLAY, false);
	}





	ComputeChildData();

	m_bInitialized = true;

	return bSuccess;
}

void IMovingBrush::ComputeChildData() // NONMATCHING: after the inverse, retail builds dChildren through v0 and reloads a0 for Hier_GetChildren where ours shares a0 (TCBone::DefineFromBaseMesh has the same register difference after its inverse)
{

	TMatrix4 BrushMtx = Mtx_GetWorld();
	TMatrix4 BrushMtxInv;
	BrushMtxInv.Inverse(BrushMtx);

	TArray<IObject*> dChildren;
	Hier_GetChildren(dChildren);

	ClearAndDelete(m_dChildData);

	for (int c = 0, len = dChildren.Length(); c < len; ++c)
	{
		TMatrix4 ParRelMtx = dChildren[c]->Mtx_GetWorld() * BrushMtxInv;
		m_dChildData.Add(new ChildRelativeData(ParRelMtx, dChildren[c]));
	}
}


































































void IMovingBrush::ReceiveMessage(TTriggerMessage*)
{
}

void IMovingBrush::Tick(const TGTickParams& params)
{
	if (!m_pCinematics)
		return;


	// A back-and-forth loop runs the cinematic unlooped and bounces it off either end here.
	if (m_pCinematics->IsLooping() && m_bLoopsBackAndForth)
	{
		m_pCinematics->EnableLooping(false);
		m_bLooping = true;
	}


	if (m_bLooping && m_bLoopsBackAndForth)
	{
		float fCineTime = Cine_GetTime();
		float fDelta = Cine_GetTimeScale() * params.elapsed;

		if (fDelta > 0.0f)
		{
			float fEndTime = m_pCinematics->GetCurrentCinematic()->GetLastEventTime();
			if (fCineTime + fDelta > fEndTime)
			{
				Cine_SetTime(fEndTime + (fEndTime - fCineTime));


				Cine_SetTimeScale(Cine_GetTimeScale() * -1.0f);
			}
		}
		else
		{
			if (fCineTime + fDelta < 0.0f)
			{
				Cine_SetTime(-fCineTime);


				Cine_SetTimeScale(Cine_GetTimeScale() * -1.0f);
			}
		}
	}



	IBrushPersistent::Tick(params);

	TMatrix4 BrushMtx = Mtx_GetWorld();

	if (m_updateChildPositions)
	{

		for (int c = 0, len = m_dChildData.Length(); c < len; ++c)
		{
			ICharacter* pChar = rtti_cast<ICharacter>(m_dChildData[c]->m_pChild);
			if (pChar)
				continue; // characters move themselves
			TMatrix4 newChildMtx = m_dChildData[c]->m_parRelMtx * BrushMtx;
			m_dChildData[c]->m_pChild->Mtx_SetWorld(newChildMtx);
		}
	}
}




void IMovingBrush::Event_GainChild(const TEventParams_GainChild& params)
{
	IBrushPersistent::Event_GainChild(params);




	TMatrix4 BrushMtx = Mtx_GetWorld();
	TMatrix4 BrushMtxInv;
	BrushMtxInv.Inverse(BrushMtx);

	TMatrix4 ParRelMtx = params.m_pObject->Mtx_GetWorld() * BrushMtxInv;
	m_dChildData.Add(new ChildRelativeData(ParRelMtx, params.m_pObject));
}




void IMovingBrush::Event_LoseChild(const TEventParams_LoseChild& params)
{
	IBrushPersistent::Event_LoseChild(params);

	if (!m_bInitialized)
		return;

	for (int c = 0, len = m_dChildData.Length(); c < len; ++c)
	{
		if (m_dChildData[c]->m_pChild == params.m_pObject)
		{
			m_dChildData.RemoveItem(m_dChildData[c]);
			return;
		}
	}
}

void IMovingBrush::Event_CineEnd()
{
	IBrushPersistent::Event_CineEnd();

	if (m_portalToBlock && !m_portalIsBlocked)
	{
		if (Cine_GetTimeScale() < 0.0f)
		{
			if (m_pCinematics->GetTime() <= m_pCinematics->GetCurrentCinematic()->GetFirstEventTime())
			{
				if (!m_portalIsBlocked)
				{
					TGO::SetPortalBlockState(this, m_portalToBlock->GetID(), true);
					m_portalIsBlocked = true;
				}
			}
		}
	}
}

CINESTATE IMovingBrush::Cine_Play(CINESTATE nNewState, bool bRelative)
{
	// The director's play state is the cinematic director's to give; the brush keeps
	// the state it has.


	return nNewState == CINESTATE_DIRECTOR_PLAYING ? m_nCineState : IBrushPersistent::Cine_Play(nNewState, bRelative);



}

void IMovingBrush::Trigger()
{
	DoAction(m_nTriggerAction);
}

void IMovingBrush::UnTrigger()
{
	DoAction(m_nUnTriggerAction);
}

void IMovingBrush::DoAction(unsigned int nAction)
{
	if (!m_pCinematics)
		return;

	bool bMoving = Cine_IsPlaying();

	if (nAction & 0x1) // Reset Time
		Cine_SetTime(0.0f);

	if (nAction & 0x2) // Reset Direction
		Cine_SetTimeScale(MathAbs(Cine_GetTimeScale()));

	if (nAction & 0x4) // Start
		bMoving = true;

	if (nAction & 0x8) // Stop
		bMoving = false;

	if (nAction & 0x10) // Toggle Moving
		bMoving = !bMoving;

	if (nAction & 0x40) // Toggle Looping
	{
		m_bLooping = !m_bLooping;
		if (!m_bLoopsBackAndForth)
			m_pCinematics->EnableLooping(m_bLooping);
		else
			m_pCinematics->EnableLooping(false);
	}

	if (nAction & 0x20) // Toggle Direction
	{
		bool bDone = false;

		// On a spline, a stopped brush at either end turns back toward the other end.

		if (bMoving && !m_bLooping && m_bSplineOverridesToggleDirection)
		{
			if (Cine_GetTime() <= 0.0f)
			{
				Cine_SetTimeScale(MathAbs(Cine_GetTimeScale()));
				bDone = true;
			}
			else if (Cine_GetTime() >= m_pCinematics->GetCurrentCinematic()->GetLastEventTime())
			{
				Cine_SetTimeScale(-MathAbs(Cine_GetTimeScale()));
				bDone = true;
			}
		}

		if (!bDone)
			Cine_SetTimeScale(Cine_GetTimeScale() * -1.0f);
	}

	if (nAction & 0x80) // Move Positive Only
	{
		m_bLooping = false;
		Cine_SetTimeScale(MAbs(Cine_GetTimeScale()));
	}

	if (nAction & 0x100) // Move Negative Only
	{
		m_bLooping = false;
		Cine_SetTimeScale(-MAbs(Cine_GetTimeScale()));
	}

	if (Cine_IsPlaying() != bMoving)
		Cine_Play(bMoving ? CINESTATE_PLAY : CINESTATE_STOP, true);
}

bool IMovingBrush::SerializeSaveGame(TArchive& archive)
{
	if (!IBrushPersistent::SerializeSaveGame(archive))
		return false;

	TMatrix4 m = Mtx_GetWorld();
	archive << m;
	TGO::MoveTo(this, 0.0f, m, false);
	archive << m_bLooping;
	return true;
}
