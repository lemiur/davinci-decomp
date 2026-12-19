#include "IDoor.h"
#include "InstanceManager.h"
#include "GO.h"
#include "GOTypes.h"
#include "ICharacter.h"
#include "IDoorOpener.h"
#include "IPortal.h"
#include "TCinematics.h"
#include "TCinematic.h"
#include "PathNode.h"
#include "GCharTargetFinder.h"
#include "Manager_Object.h"
#include "StdArchive.h"
#include "GameAPIScene.h"

// The object groups (IObject::ObjGroup_Get bits) that open a door by contact or by damage, as the editor's
// checkboxes.
#define PROP_DOOR_TRIGGER_GROUPS(pDef, pName, field) \
	pDef->_fl_Prop_AddFlg_Begin(pName, field, 0, __FILE__, __LINE__); \
	pDef->Prop_AddFlgBit("Neutral", field, 0, 0x1); \
	pDef->Prop_AddFlgBit("Player", field, 0, 0x2); \
	pDef->Prop_AddFlgBit("Enemy 1", field, 0, 0x10); \
	pDef->Prop_AddFlgBit("Enemy 2", field, 0, 0x20); \
	pDef->Prop_AddFlgBit("Enemy 3", field, 0, 0x40); \
	pDef->Prop_AddFlgBit("Enemy 4", field, 0, 0x80); \
	pDef->Prop_AddFlgBit("Enemy 5", field, 0, 0x100); \
	pDef->Prop_AddFlgBit("Enemy 6", field, 0, 0x200); \
	pDef->Prop_AddFlgBit("Enemy 7", field, 0, 0x400); \
	pDef->Prop_AddFlgBit("Enemy 8", field, 0, 0x800); \
	pDef->Prop_AddFlgBit("Friendly 1", field, 0, 0x10000); \
	pDef->Prop_AddFlgBit("Friendly 2", field, 0, 0x20000); \
	pDef->Prop_AddFlgBit("Friendly 3", field, 0, 0x40000); \
	pDef->Prop_AddFlgBit("Friendly 4", field, 0, 0x80000); \
	pDef->Prop_AddFlg_End()







bool TDoorSounds::Init(int nID)
{
	// The door's own sounds play at 95; Start copies them into the begin and end sounds.

	m_soundOpening.Init(nID);
	m_soundOpening.volume = 95.0f;
	m_soundClosing.Init(nID);
	m_soundClosing.volume = 95.0f;
	m_soundOpened.Init(nID);
	m_soundOpened.volume = 95.0f;
	m_soundClosed.Init(nID);
	m_soundClosed.volume = 95.0f;

	m_moving = m_soundAmbient;
	m_moving.Init(nID);
	m_moving.volume = 95.0f;

	TMoverSounds::Init(nID, 0.4f);

	return true;
}

// CopyLoaded -- Copies a sound with its loaded state, which TSound's assignment leaves behind.
inline void TDoorSounds::CopyLoaded(TSound& aDst, const TSound& aSrc)
{
	aDst = aSrc;
	aDst.m_initialized = aSrc.m_initialized;
	aDst.m_objectId = aSrc.m_objectId;
}

// StartMove -- Plays aBegin, then the moving loop, and aEnd when the move stops.
inline void TDoorSounds::StartMove(const TSound& aBegin, const TSound& aEnd)
{
	CopyLoaded(m_begin, aBegin);
	CopyLoaded(m_end, aEnd);
	Start(16);
}










TDoorControl::TDoorControl(const TVector& worldLocationAddress)
{
	timeScaleOpen = timeScaleClose = 1.0f;

	m_closeOffPortal = 0;
	unblockPortalsInCinematics = false;
	m_portalBlocked = false;
	m_bReversible = true;
	m_pLocation = &worldLocationAddress;

	m_pOwner = 0;

	m_timeBeforeOpening = 0.0f;
	m_curTimeBeforeOpening = 0.0f;

	m_bStayOpenWhenCharactersNearbye = true;

	timeOpened = 3.0f;
	openedIndefinitely = false;

	triggeredByContact = 0;
	triggeredByDamage = 0;

	m_bBlockedBefore = false;
}
bool TDoorControl::Init(IObject* pOwner) // NONMATCHING: retail loads the 0.5f for the centre after adding cMax and cMin; ours loads it first
{
	// The door starts closed, its cinematic stopped at the start.

	m_pOwner = pOwner;

	state = DOOR_CLOSED;
	m_pOwner->Cine_Select(0);
	m_pOwner->Cine_Play(CINESTATE_STOP, false);

	m_soundTriggered.Init(m_pOwner->GetID());

	m_aDoorSounds.Init(m_pOwner->GetID());

	m_portalBlocked = m_closeOffPortal != 0;
	if (m_portalBlocked)
		TGO::SetPortalBlockState(m_pOwner, m_closeOffPortal->id, true);

	// The direction the door opens in: how the middle of its collision bound moves early in the cinematic.
	IBrushPersistent* pBrush = rtti_cast<IBrushPersistent>(pOwner);
	if (pBrush && pBrush->pCollision)
	{
		TVector cMin, cMax;
		pBrush->pCollision->FindBoundBox(cMin, cMax);
		TVector vCenter = (cMax + cMin) * 0.5f;

		TMatrix4 tm1 = pBrush->Mtx_GetKeyframeWorld(0.0f);
		TMatrix4 tmTransform = tm1;
		tmTransform.rl.Set(0.0f, 0.0f, 0.0f);
		TVector v1 = tm1.rl + tmTransform * vCenter;

		TMatrix4 tm2 = pBrush->Mtx_GetKeyframeWorld(0.1f);
		tmTransform = tm2;
		tmTransform.rl.Set(0.0f, 0.0f, 0.0f);
		TVector v2 = tm2.rl + tmTransform * vCenter;

		m_vOpenDirection = (v2 - v1).Normal();
	}
	else
	{
		m_bReversible = false;
		m_vOpenDirection.Set(0.0f, 0.0f, 1.0f);
	}

	m_vLastAttemptedDoorOpenDirection = m_vOpenDirection;

	return true;
}













void TDoorControl::Prop_Serialize(TScriptDef* pScriptDef)
{
	PROP_DOOR_TRIGGER_GROUPS(pScriptDef, "Triggered By Contact", triggeredByContact);
	PROP_DOOR_TRIGGER_GROUPS(pScriptDef, "Triggered By Damage", triggeredByDamage);

	pScriptDef->Prop_AddFlt("Time Opened", timeOpened, 0, 0.0f, 1e38f);
	pScriptDef->Prop_AddFlt("Time Before Opening", m_timeBeforeOpening, 0, 0.0f, 100.0f);
	pScriptDef->Prop_AddBool("NeverClose", openedIndefinitely, 0);
	pScriptDef->Prop_AddBool("Unblock portals during cinematics?", unblockPortalsInCinematics, 0);
	pScriptDef->Prop_AddFlt("Open Speed", timeScaleOpen, 0, 0.0f, 1e38f);
	pScriptDef->Prop_AddFlt("Close Speed", timeScaleClose, 0, 0.0f, 1e38f);
	pScriptDef->Prop_AddBool("Stay Open When Characters Nearbye", m_bStayOpenWhenCharactersNearbye, 0);
	pScriptDef->Prop_AddBool("Open Spline Reversible", m_bReversible, 0);

	pScriptDef->Prop_AddInst("Portal to block", m_closeOffPortal, 0);

	pScriptDef->_fl_Prop_AddGrp("Sound - Triggered", m_soundTriggered, 0, __FILE__, __LINE__);
	pScriptDef->_fl_Prop_AddGrp("Sound - Opening", m_aDoorSounds.m_soundOpening, 0, __FILE__, __LINE__);
	pScriptDef->_fl_Prop_AddGrp("Sound - Closing", m_aDoorSounds.m_soundClosing, 0, __FILE__, __LINE__);
	pScriptDef->_fl_Prop_AddGrp("Sound - Opened", m_aDoorSounds.m_soundOpened, 0, __FILE__, __LINE__);
	pScriptDef->_fl_Prop_AddGrp("Sound - Closed", m_aDoorSounds.m_soundClosed, 0, __FILE__, __LINE__);
	pScriptDef->_fl_Prop_AddGrp("Sound - Ambient", m_aDoorSounds.m_soundAmbient, 0, __FILE__, __LINE__);
}

// UpdatePortal -- Blocks the portal while the door is closed, and unblocks it during cinematics when
// the door asks for that.
inline void TDoorControl::UpdatePortal(bool runningCinematics)
{
	bool bWasBlocked = m_portalBlocked;
	if (m_closeOffPortal)
	{
		if (runningCinematics && unblockPortalsInCinematics)
			m_portalBlocked = false;
		else
			m_portalBlocked = state == DOOR_CLOSED;
	}
	if (bWasBlocked != m_portalBlocked)
		TGO::SetPortalBlockState(m_pOwner, m_closeOffPortal->GetID(), m_portalBlocked);
}













void TDoorControl::Tick(float time, bool runningCinematics)
{
	m_aDoorSounds.Tick(time);

	switch (state)
	{
	case DOOR_OPENING:
		if (!m_pOwner->Cine_IsPlaying())
		{
			if (!openedIndefinitely && timeOpened == 0.0f)
				SetState(DOOR_CLOSING);
			else
				SetState(DOOR_OPENED, openedIndefinitely ? 0.0f : timeOpened);
		}
		break;
	case DOOR_CLOSING:
		if (!m_pOwner->Cine_IsPlaying())
			SetState(DOOR_CLOSED);
		break;
	case DOOR_OPENED:
		if (!openedIndefinitely && (stateData -= time) <= 0.0f)
		{
			if (CharacterNearbye() && m_bStayOpenWhenCharactersNearbye)
				stateData = timeOpened;
			else
				SetState(DOOR_CLOSING);
		}
		break;
	case DOOR_DELAYED:
		if ((m_curTimeBeforeOpening -= time) <= 0.0f)
			SetState(DOOR_OPENING);
		break;
	case DOOR_BLOCKED:
		if ((stateData -= time) <= 0.0f)
			SetState(DOOR_OPENING);
		break;
	}

	if (m_closeOffPortal) UpdatePortal(runningCinematics);
}

bool TDoorControl::CharacterNearbye()
{
	if (!m_pOwner)
		return false;

	TArray<IObject*> dChar;

	TGO::List_GetNearObject(dChar, TProximity(m_pOwner->Mtx_GetPosition(), 200.0f), ICharacter::GetClassScriptDef(), true, -1, false);

	if (dChar.Length())
		return true;

	return false;
}

// Open -- Plays the opening. A closed door first rewinds its cinematic and, when reversible, swings away
// from whoever last tried to open it.
inline void TDoorControl::Open()
{
	if (state == DOOR_OPENED || state == DOOR_OPENING)
		return;
	if (state == DOOR_CLOSED)
	{
		m_pOwner->Cine_Select("Default");
		m_pOwner->Cine_SetTime(0.0f);
		if (m_bReversible)
			m_pOwner->m_pCinematics->GetCurrentCinematic()->SetInvertRotations(Dot(m_vLastAttemptedDoorOpenDirection, m_vOpenDirection) < 0.0f);
	}
	m_pOwner->Cine_Play(CINESTATE_PLAY, true);
	SetState(DOOR_OPENING);
}

// Close -- Plays the closing (SetState runs the cinematic backward).
inline void TDoorControl::Close()
{
	if (state == DOOR_CLOSED || state == DOOR_CLOSING)
		return;
	m_pOwner->Cine_Play(CINESTATE_PLAY, true);
	SetState(DOOR_CLOSING);
}

// Trigger -- Opens the door, after its delay when it has one.
inline void TDoorControl::Trigger()
{
	if (state == DOOR_CLOSED)
	{
		m_bBlockedBefore = false;
		m_soundTriggered.Play(1, 4, 100.0f, 1.0f, false, 0);
	}
	if (state == DOOR_CLOSED && m_timeBeforeOpening)
	{
		m_curTimeBeforeOpening = m_timeBeforeOpening;
		SetState(DOOR_DELAYED);
	}
	else if (state == DOOR_CLOSING || state == DOOR_CLOSED)
		Open();
}

// UnTrigger -- Closes an opening or open door.
inline void TDoorControl::UnTrigger()
{
	if (state == DOOR_OPENING || state == DOOR_OPENED)
		Close();
}

// Bump -- Something is in the way. An opening door stops for a second the first time and closes the next;
// a closing door opens again.
inline void TDoorControl::Bump()
{
	if (state == DOOR_OPENING)
	{
		if (m_bBlockedBefore)
			SetState(DOOR_CLOSING);
		else
		{
			m_bBlockedBefore = true;
			SetState(DOOR_BLOCKED, 1.0f);
		}
	}
	else if (state == DOOR_CLOSING)
		Open();
}
















void TDoorControl::SetState(unsigned int _state, float data)
{
	if (state != _state)
	{
		if (state == DOOR_OPENING && _state == DOOR_OPENED)
		{
			m_aDoorSounds.Stop();
		}

		if (state == DOOR_CLOSING && _state == DOOR_CLOSED)
		{
			m_aDoorSounds.Stop();
		}

		if (_state == DOOR_OPENING)
		{
			m_aDoorSounds.StartMove(m_aDoorSounds.m_soundOpening, m_aDoorSounds.m_soundOpened);
		}

		if (_state == DOOR_CLOSING)
		{
			m_aDoorSounds.StartMove(m_aDoorSounds.m_soundClosing, m_aDoorSounds.m_soundClosed);
		}
	}

	state = _state;
	stateData = data;
	switch (state)
	{
	case DOOR_CLOSED:
		m_vLastAttemptedDoorOpenDirection = m_vOpenDirection;
		m_pOwner->Cine_Play(CINESTATE_STOP, false);
		break;
	case DOOR_OPENING:
		m_pOwner->Cine_Play(CINESTATE_PLAY, true);
		m_pOwner->Cine_SetTimeScale(timeScaleOpen);
		break;
	case DOOR_OPENED:
		m_bBlockedBefore = true;
		m_pOwner->Cine_Play(CINESTATE_STOP, false);
		break;
	case DOOR_CLOSING:
		m_pOwner->Cine_Play(CINESTATE_PLAY, true);
		m_pOwner->Cine_SetTimeScale(-timeScaleClose);
		break;
	case DOOR_DELAYED:
		break;
	case DOOR_BLOCKED:
		m_pOwner->Cine_Play(CINESTATE_STOP, false);
		break;
	}
}














IMPLEMENT_INSTANCE(IDoor, "IBrushPersistent")




IDoor::IDoor()
	: control(Mtx_GetWorld().rl)
{
	m_doorOpener = 0;

	m_lighting.shadowSceneFromStatic = true;
	m_lighting.receiveSceneShadows = true;

	m_fadeWhenOccludingPlayerWhileOpen = true;
	m_fadeWhenOccludingPlayer = false;

	managerFlags |= 0x20008;



	m_collisionAction = 0;
	m_blockPathNodes = false;

	m_bInitializedChildren = false;





}
IDoor::~IDoor()
{
}

bool IDoor::Init()
{
	if (!IBrushPersistent::Init())
		return false;

	control.Init(this);

	return true;
}

bool IDoor::InitModifyNetworkOn()
{
	return control.state == TDoorControl::DOOR_CLOSING || control.state == TDoorControl::DOOR_CLOSED;
}

CINESTATE IDoor::Cine_Play(CINESTATE nNewState, bool bRelative)
{
	CINESTATE bReturn = IBrushPersistent::Cine_Play(nNewState, bRelative);
	return bReturn;
}

void IDoor::ModifyPath(TPathNodeConnection& connection) // NONMATCHING: retail reads dList's length through an address register set on line 502
{
	if (m_doorOpener)
	{
		connection.flags |= 0x20;


		TPathConnectionUtility::AddObject(&connection.utilityID, m_doorOpener);
		return;
	}

	// Otherwise a door opener close by does the same.

	TArray<IObject*> dList;

	TGO::List_GetNearObject(dList, TProximity(Mtx_GetPosition(), 60.0f), IDoorOpener::GetClassScriptDef(), true, -1, false);
	if (dList.Length() > 0)
	{
		connection.flags |= 0x20;

		TPathConnectionUtility::AddObject(&connection.utilityID, dList[0]->GetID());


	}
	else
		connection.flags = 0;


}

bool IDoor::IsOpen()
{
	return control.state == TDoorControl::DOOR_OPENED;
}

bool IDoor::IsBlocked()
{
	return control.state == TDoorControl::DOOR_BLOCKED;
}

void IDoor::Prop_Serialize()
{
	IBrushPersistent::Prop_Serialize();

	__s_IDoorScriptDef.Prop_Show(&m_portalToBlock, false);

	IDoor::GetScriptDef()->_fl_Prop_AddGrp("Controls", control, 0, __FILE__, __LINE__);
	__s_IDoorScriptDef.Prop_AddBool("Fade when occluding while opened?", m_fadeWhenOccludingPlayerWhileOpen, 0);
}
void IDoor::Tick(const TGTickParams& params) // NONMATCHING: after the inverse, retail builds dChild through v0 and reloads a0 for Hier_GetChildren where ours shares a0 (as in IMovingBrush::ComputeChildData)
{
	// On the first tick, take the hierarchy children's places relative to the door.


	if (!m_bInitializedChildren)
	{
		m_bInitializedChildren = true;

		TMatrix4 tmThis = Mtx_GetWorld();
		TMatrix4 tmInverse;
		tmInverse.Inverse(tmThis);

		TArray<IObject*> dChild;
		Hier_GetChildren(dChild);
		for (int ii = 0; ii < dChild.Length(); ii++)
		{
			TChildData aData;
			aData.pChild = dChild[ii];
			TMatrix4 tmChild = dChild[ii]->Mtx_GetWorld();

			aData.tmRelative = tmInverse * tmChild;
			aData.tmRelative.rl = tmChild.rl - tmThis.rl;

			m_dChildData.Add(aData);
		}
	}



	control.Tick(params.elapsed, TGO::Cine_IsCutsceneRunning());
	IBrushPersistent::Tick(params);

	// The pool also holds a debug display's strings ("State: %s", "Block portal: %08X", "REVERSED") from code
	// the compiler dropped; nothing references them.






















}
void IDoor::Trigger()
{


	control.Trigger();

	IBrushPersistent::Trigger();
}
void IDoor::UnTrigger()
{
	control.UnTrigger();

	IBrushPersistent::UnTrigger();
}

bool IDoor::Sleep_AttemptToSleep()
{
	return control.state == TDoorControl::DOOR_CLOSED && IBrushPersistent::Sleep_AttemptToSleep();
}

// IsTriggeredBy -- Whether the object is in one of the groups (IObject::ObjGroup_Get bits).
inline bool TDoorControl::IsTriggeredBy(IObject* pObject, unsigned int groups)
{
	return (pObject->ObjGroup_Get() & groups) ? 1 : 0;
}

// BlocksPortal -- Whether the door is closed over a portal.
inline bool TDoorControl::BlocksPortal()
{
	return state == DOOR_CLOSED && m_closeOffPortal != 0;
}










bool IDoor::Render_Init(TRenderGameData* pData)
{
	if (!IBrushPersistent::Render_Init(pData))
		return false;

	if (control.BlocksPortal())
		pData->OrFlags(2);

	return true;
}

void IDoor::Event_TakeDamage(TEventParams_TakeDamage& params)
{
	if (!invisible)
	{
		if (params.m_pDamage->pObject && TDoorControl::IsTriggeredBy(params.m_pDamage->pObject, control.triggeredByDamage))
			control.Trigger();
	}
	IBrushPersistent::Event_TakeDamage(params);
}

void IDoor::Event_Bump(const TEventParams_Bump& params, TEventOutput_Bump& output)
{
	if (params.m_myTick)
	{


























		m_partialTime = params.m_time;





		// A pushing door shoves what it hits, harder than a plain brush.

		if (m_collisionAction == 1)
		{

			TVector delta = params.m_targetMatrix.rl - output.m_matrixToChangeTo.rl;



			delta *= 3.0f;


			if (TGO::MovePush(params.m_pTouched, delta, params.m_dynamicsTime * (1.0f - params.m_time), &params))
			{


				output.m_ignoreCollision = true;
			}
			else
			{

				m_collided = true;
			}
		}

		if (params.m_pTouched && TDoorControl::IsTriggeredBy(params.m_pTouched, control.triggeredByContact))
		{
			m_collided = true;



			SendTrigger(this);
			return;
		}

		m_collided = true;
		control.Bump();
		output.m_continueProcessingThisTick = false;
		output.m_ignoreCollision = true;
	}










}

void IDoor::GetAsTarget(TGTargetProspect& aProspect, const IObject* pTriggerer, const TGTargeterTransform& aTransform) const
{
	IBrushPersistent::GetAsTarget(aProspect, pTriggerer, aTransform);
	aProspect.type = 8; // the target finder's type for a door
	aProspect.ptr.pDoor = const_cast<IDoor*>(this);
}














// SerializeSaveGame -- The state a saved game keeps.
inline bool TDoorControl::SerializeSaveGame(TArchive& aArchive)
{
	aArchive << m_curTimeBeforeOpening;
	aArchive << state;
	aArchive << m_portalBlocked;
	aArchive << m_vLastAttemptedDoorOpenDirection;
	aArchive << stateData;
	aArchive << m_bBlockedBefore;
	return true;
}

bool IDoor::SerializeSaveGame(TArchive& aArchive)
{
	if (!IBrushPersistent::SerializeSaveGame(aArchive))
		return false;
	aArchive << m_doorOpener;
	TMatrix4 m = Mtx_GetWorld();
	m.Serialize(aArchive);
	if (aArchive.IsReading())
		TGO::MoveTo(this, 0.0f, m, false);
	return control.SerializeSaveGame(aArchive);
}
