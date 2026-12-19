#ifndef IDOOR_H
#define IDOOR_H
#include "IBrushPersistent.h"
#include "TKeyframe.h"
#include "TMoverSounds.h"
#include "TGCoreInterface.h"
#include "stdMemory.h"

class IPortal;
class TScriptDef;
class TArchive;


// TDoorSounds -- A door's mover sounds: TMoverSounds' begin, moving and end sounds are filled from the
// opening, closing, opened, closed and ambient sounds as the door starts to open or close.
class TDoorSounds : public TMoverSounds
{
public:
	TDoorSounds()
	{
		// Indy's doors default to the push-bar sounds.
		if (IsGameIndy())
		{
			m_soundOpening.name = "\\Environment\\Movers\\Doors\\M_DoorOpen_sfx_pushbar";
			m_soundClosing.name = "\\Environment\\Movers\\Doors\\M_DoorClose_sfx_pushbar";
		}
	}
	virtual bool Init(int nID);
	static bool IsGameIndy() { return !StrICmp("Indy", TGCoreInterface::GetGCoreInterface()->GetGameName()); }
	static void CopyLoaded(TSound& aDst, const TSound& aSrc);
	void StartMove(const TSound& aBegin, const TSound& aEnd);

	TSound m_soundOpening; // +0x140
	TSound m_soundClosing; // +0x1a0
	TSound m_soundOpened; // +0x200
	TSound m_soundClosed; // +0x260
	TSound m_soundAmbient; // +0x2c0
};

// TDoorControl -- A door's state machine. The owner's cinematic carries the door: a trigger, or a bump or
// damage from one of the chosen object groups, plays it forward to open the door; the door stays open for
// a while and then plays it backward to close. A closed door can block a portal.
class TDoorControl
{
public:
	// The values of state. The debug info records state as a plain number; the names are reconstructed.
	enum { DOOR_CLOSED, DOOR_OPENING, DOOR_OPENED, DOOR_CLOSING, DOOR_DELAYED, DOOR_BLOCKED };

	TDoorControl(const TVector& worldLocationAddress);
	bool Init(IObject* pOwner);
	void Prop_Serialize(TScriptDef* pScriptDef);
	void Tick(float time, bool runningCinematics);
	bool CharacterNearbye();
	void SetState(unsigned int _state, float data = 0.0f);
	void Open();
	void Close();
	void Trigger();
	void UnTrigger();
	void Bump();
	bool BlocksPortal();
	void UpdatePortal(bool runningCinematics);
	bool SerializeSaveGame(TArchive& aArchive);
	static bool IsTriggeredBy(IObject* pObject, unsigned int groups);
	float timeScaleOpen; // +0x0
	float timeScaleClose; // +0x4
	float m_timeBeforeOpening; // +0x8
	float m_curTimeBeforeOpening; // +0xc
	bool m_bReversible; // +0x10
	TSound m_soundTriggered; // +0x14
	TDoorSounds m_aDoorSounds; // +0x74
	unsigned int triggeredByContact; // +0x394: IObject::ObjGroup_Get bits
	unsigned int triggeredByDamage; // +0x398: IObject::ObjGroup_Get bits
	unsigned int state; // +0x39c
	float timeOpened; // +0x3a0
	bool openedIndefinitely; // +0x3a4
	bool unblockPortalsInCinematics; // +0x3a5
	bool m_portalBlocked; // +0x3a6
	IPortal* m_closeOffPortal; // +0x3a8
	TVector m_vOpenDirection; // +0x3b0
	TVector m_vLastAttemptedDoorOpenDirection; // +0x3c0
	const TVector* m_pLocation; // +0x3d0
	float stateData; // +0x3d4: the time left in the current state
	IObject* m_pOwner; // +0x3d8
	bool m_bBlockedBefore; // +0x3dc
	bool m_bStayOpenWhenCharactersNearbye; // +0x3dd
};

// TChildData -- A hierarchy child of the door and its matrix relative to the door, taken on the first tick.
class TChildData
{
public:
	IObject* pChild; // +0x0
	TMatrix4 tmRelative; // +0x10
};

















































// IDoor -- A brush door. TDoorControl runs it; the door can be opened by a door opener next to it, and
// the path network routes through it.
class IDoor : public IBrushPersistent
{
public:





	ENTITY_RTTI(IDoor, IBrushPersistent)

	IDoor();
	virtual ~IDoor();
	virtual void Prop_Serialize();
	virtual TScriptDef* GetScriptDef();
	virtual unsigned int GetScriptSize();
	virtual const char* GetScriptName() const;
	virtual bool Init();
	virtual void Trigger();
	virtual void UnTrigger();
	virtual bool Sleep_AttemptToSleep();
	virtual CINESTATE Cine_Play(CINESTATE nNewState, bool bRelative);
	virtual void Tick(const TGTickParams& params);
	virtual void GetAsTarget(TGTargetProspect& aProspect, const IObject* pTriggerer, const TGTargeterTransform& aTransform) const;
	virtual void Event_TakeDamage(TEventParams_TakeDamage& params);
	virtual void Event_Bump(const TEventParams_Bump& params, TEventOutput_Bump& output);
	virtual bool Render_Init(TRenderGameData* pData);
	virtual bool SerializeSaveGame(TArchive& aArchive);
	virtual void ModifyPath(TPathNodeConnection& connection);





	// Doors always change the path network.

	virtual bool ModifiesPaths() { return true; }
	virtual bool InitModifyNetworkOn();







	// A closed door fades as the brush says; an opening or open one by its own setting.

	virtual bool FadeWhenOccludingPlayer() const { return control.state == TDoorControl::DOOR_CLOSED ? IBrushPersistent::FadeWhenOccludingPlayer() : m_fadeWhenOccludingPlayerWhileOpen; }

	virtual bool IsOpen();
	virtual bool IsBlocked();









	// Lets the editor's keyframe tools reach the door's keyframes.

	virtual void UpdateKeyframeList(TKeyframeList& aKeyframeList) { aKeyframeList.Add(&m_aKeyframe); }

	TKeyframe m_aKeyframe; // +0x560
	TDoorControl control; // +0x630
	bool m_fadeWhenOccludingPlayerWhileOpen; // +0xa10
	bool m_bInitializedChildren; // +0xa11
	TArray<TChildData> m_dChildData; // +0xa14
	unsigned int m_doorOpener; // +0xa20: the ID of the door opener beside the door
};

#endif // IDOOR_H
