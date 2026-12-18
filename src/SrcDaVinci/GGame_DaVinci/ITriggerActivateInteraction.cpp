#include "ITriggerActivateInteraction.h"
#include "InstanceManager.h"
#include "MeshProperties.h"
#include "GO.h"
#include "IMesh.h"
#include "ICharacterDaVinci.h"
#include "IDirectorInteractive.h"
#include "Standard.h"







void ITriggerActivateInteraction::TActor::Prop_Serialize(TScriptDef* scriptDef)
{
	scriptDef->Prop_AddInst<IObject>("Actor Instance", m_object, 0)->nSlayEdPropType = 2;
	scriptDef->Prop_AddStr("Cinematic Object Name", m_cineObjectName, 0);
}








IMPLEMENT_INSTANCE(ITriggerActivateInteraction, "ITriggerActivateDVC")
ITriggerActivateInteraction::ITriggerActivateInteraction()
	: m_scriptCounter(0), m_boundOffset(0.0f, 0.0f, 0.0f), m_originalTM(true),
	  m_rootRelActor(0), m_interactionObject(0), m_meshProps(0), m_interactionCine(0)
{
	m_triggerWhenComplete = 0;
	m_triggerWhenExited = 0;
	m_ghostAfterComplete = true;
	m_triggerOnlyOnce = false;
	m_radialAlign = false;
	m_rewinding = false;
	m_lastStoppedFrame = 0;
	m_disableEnemyAI = true;
	m_locked = false;
}

// UNWRITTEN: void ITriggerActivateInteraction::Prop_Serialize()
// {
//   TArray types;










// }

bool ITriggerActivateInteraction::Init()
{
	if (!ITriggerActivateDVC::Init())
		return false;

	m_bGhostAfterTrigger = false;
	m_useFacingAngle = false;

	if (!m_interactionObject)
	{

		return false;
	}

	m_originalTM = Mtx_GetWorld();

	m_delayTime = 0.0f;

	return true;
}

// UNWRITTEN: void ITriggerActivateInteraction::InitInLevel()
// {
//   int i;
//   TIDString objectId;
//   int i;
//   TIDString objectId;
//   int i;
































































// }

// UNWRITTEN: unsigned char ITriggerActivateInteraction::SerializeSaveGame(TArchive& archive)
// {
//   TMatrix4 world;











// }

bool ITriggerActivateInteraction::IsInteractionCinePlaying()
{

	return m_interactionCine ? m_interactionCine->m_isPlaying : false;

}

// UNWRITTEN: void ITriggerActivateInteraction::Tick(const TGTickParams& params)
// {
//   TStreamCinematicStatus status;
//   float frac;
//   int i;
//   TMatrix4 rootRelTM;
//   TVector delta;
//   TMatrix4 newMatrix;



























// }









void ITriggerActivateInteraction::EnableRootRel(ICharacterDaVinci* actor, bool enable)
{
	if (enable)
		m_rootRelActor = actor;
	else
		m_rootRelActor = 0;
}

void ITriggerActivateInteraction::DamageActors(ICharacterDaVinci* attacker, float damage)
{
	TGDamage d;
	d.pObjectAttacker = attacker;
	d.damage = damage;
	d.pObject = m_interactionObject;
	TGO::Object_Damage(m_interactionObject, d);
	for (int i = 0; i < m_actors.Length(); ++i)
	{
		d.pObject = m_actors[i].m_object;
		TGO::Object_Damage(m_actors[i].m_object, d);
	}
}



void ITriggerActivateInteraction::Ghost()
{
	ITriggerActivateDVC::Ghost();
}

// UNWRITTEN: void ITriggerActivateInteraction::OnItemUsed(IPickupDaVinci* pickup)
// {





// }

// UNWRITTEN: unsigned char ITriggerActivateInteraction::CanApplyTo(ICharacter* character)
// {
//   ICharacterDaVinci* currentPlayer;
//   TVector dir;
















// }

void ITriggerActivateInteraction::LockPosition()
{
	if (ICharacterDaVinci* pPlayer = rtti_cast<ICharacterDaVinci>(TGO::GetPlayer()))
	{
		if (!m_locked)
		{
			m_lockPosition = pPlayer->Mtx_GetWorld();
			m_locked = true;
		}
		else
		{
			pPlayer->Mtx_SetWorld(m_lockPosition);
		}
	}
}




void ITriggerActivateInteraction::UnlockPosition() { m_locked = false; }

// UNWRITTEN: void ITriggerActivateInteraction::Start(ICharacter* instigator)
// {
//   TScrSequence* seq;
//   short anim;
//   TMatrix4 ahoTM;
//   TMatrix4 originTM;
//   TMatrix4 invOriginTM;
//   TMatrix4 ahoLocalTM;
//   TMatrix4 invAhoLocalTM;
//   TMatrix4 meshTM;
//   TMatrix4 final;
//   float dist;
//   TVector objToChar;
//   TVector pos;
//   TMatrix3 orientation;
//   TVector ahoToMesh;
//   float angle;









































































// }

void ITriggerActivateInteraction::CancelInteraction(bool rewind)
{
	m_rootRelActor = 0;

	if (rewind)
		{ m_rewinding = true; m_interactionCine->m_tickedByOtherObject = false; if (m_interactionCine) m_interactionCine->Rewind(2.0f); }
	OnStopped();
}

void ITriggerActivateInteraction::StopInteraction()
{
	m_rootRelActor = 0;
	SendTrigger(m_triggerWhenExited);
	OnStopped();
}

void ITriggerActivateInteraction::CompleteInteraction()
{
	m_rootRelActor = 0;
	if (m_ghostAfterComplete)
		Ghost();
	SendTrigger(m_triggerWhenComplete);
	SendTrigger(m_triggerWhenExited);
	OnStopped();
}

// UNWRITTEN: void ITriggerActivateInteraction::OnStopped()
// {
//   IObject* player;
//   TMatrix4 world;





























// }

// UNWRITTEN: void ITriggerActivateInteraction::LockCinematicMeshOrigin()
// {
//   TIDString objectId;
//   TMatrix4 transform;
//   TMatrix4 invTransform;









// }

TString ITriggerActivateInteraction::GetSequenceName()
{
	return m_meshProps->m_interactionSequence;
}

// UNWRITTEN: void ITriggerActivateInteraction::Execute(ICharacter* character)
// {
//   ICharacterDaVinci* c;
//   TMatrix4 world;











// }





void ITriggerActivateInteraction::PostRender(const TGRenderParams&) { }

void ITriggerActivateInteraction::StartInteraction()
{
	if (m_interactionCine)
	{
		m_interactionCine->m_tickedByOtherObject = true;
		m_interactionCine->PlayStreamedCinematic();
		if (m_lastStoppedFrame)
			m_interactionCine->m_iTime = (float)m_lastStoppedFrame / TTickTime::m_tps;
	}

}

void ITriggerActivateInteraction::ScriptUpdate(int tick)
{
	if (tick < 0)
		tick = 0;
	if (m_interactionCine)
		m_interactionCine->m_iTime = (float)tick / TTickTime::m_tps;
}




















void ITriggerActivateInteraction::SlayEd_QueryDrawInfo(TArray<TInstRenderData*>&) { }

IMPLEMENT_INSTANCE(IInteractionComponent, "IEntity")
IInteractionComponent::IInteractionComponent()
{
}

IMPLEMENT_INSTANCE(IInteractionComponent_LinkObject, "IInteractionComponent")
IInteractionComponent_LinkObject::IInteractionComponent_LinkObject()
{
}

void IInteractionComponent_LinkObject::Prop_Serialize()
{
	IObject::Prop_Serialize();
	__s_IInteractionComponent_LinkObjectScriptDef.Prop_AddInstList<IObject>("Objects", m_objects, 16, 0)->nSlayEdPropType = 2;
}

// UNWRITTEN: void IInteractionComponent_LinkObject::Setup(ITriggerActivateInteraction* interaction)
// {
//   int i;
//   TMatrix4 invTM;










// }

// UNWRITTEN: void IInteractionComponent_LinkObject::SetInterpolant(ITriggerActivateInteraction* interaction, float)
// {
//   int i;




// }








void IInteractionComponent_LinkObject::SlayEd_QueryDrawInfo(TArray<TInstRenderData*>&) { }

IMPLEMENT_INSTANCE(IInteractionComponent_StatueHack, "IInteractionComponent")
IInteractionComponent_StatueHack::IInteractionComponent_StatueHack() : m_statue(0), m_offsetRotation(0)
{
}

void IInteractionComponent_StatueHack::Prop_Serialize()
{
	IObject::Prop_Serialize();
	__s_IInteractionComponent_StatueHackScriptDef.Prop_AddInst<IObject>("Statue", m_statue, 0)->nSlayEdPropType = 2;
	__s_IInteractionComponent_StatueHackScriptDef.Prop_AddInt("Offset Rotation", m_offsetRotation, 0, -4, 4);
	__s_IInteractionComponent_StatueHackScriptDef.Prop_AddInstList<IObject>("Trigger On Correct Facing", m_triggers, 16, 0)->nSlayEdPropType = 2;
}

// UNWRITTEN: unsigned char IInteractionComponent_StatueHack::Init()
// {
//   TRotation rot;
//   TMatrix4 rotTM;
//   TMatrix4 world;






// }

void IInteractionComponent_StatueHack::InitInLevel()
{
	if (m_offsetRotation == 0)

		SendTriggers(false);

}

void IInteractionComponent_StatueHack::OnRotatedLeft()
{

	if (m_offsetRotation == 0)
		SendTriggers(true);
	--m_offsetRotation;
	if (m_offsetRotation < -4)
		m_offsetRotation = 3;
	if (m_offsetRotation == 0)
		SendTriggers(false);
}

void IInteractionComponent_StatueHack::OnRotatedRight()
{

	if (m_offsetRotation == 0)
		SendTriggers(true);
	++m_offsetRotation;
	if (m_offsetRotation > 4)
		m_offsetRotation = -3;
	if (m_offsetRotation == 0)
		SendTriggers(false);
}









void IInteractionComponent_StatueHack::SlayEd_QueryDrawInfo(TArray<TInstRenderData*>&) { }

IMPLEMENT_INSTANCE(IInteractionComponent_BridgeHack, "IInteractionComponent")
IInteractionComponent_BridgeHack::IInteractionComponent_BridgeHack() : m_angularDistance(0.0f)
{
	m_bridge = 0;
}

void IInteractionComponent_BridgeHack::Prop_Serialize()
{
	IObject::Prop_Serialize();
	__s_IInteractionComponent_BridgeHackScriptDef.Prop_AddInst<IObject>("Bridge", m_bridge, 0)->nSlayEdPropType = 2;
	__s_IInteractionComponent_BridgeHackScriptDef.Prop_AddFlt("Angular Distance", m_angularDistance, 0, -180.0f, 180.0f);
}

bool IInteractionComponent_BridgeHack::Init()
{
	if (!IInteractionComponent::Init())
		return false;

	m_originalTransform = m_bridge->Mtx_GetWorld();

	return true;
}

// UNWRITTEN: void IInteractionComponent_BridgeHack::SetInterpolant(ITriggerActivateInteraction*, float fraction)
// {
//   float angle;
//   TMatrix4 mat;
//   TRotation rot;


// }







void IInteractionComponent_BridgeHack::SlayEd_QueryDrawInfo(TArray<TInstRenderData*>&) { }
