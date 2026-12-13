#include "ITriggerActivateInteraction.h"
#include "InstanceManager.h"
#include "MeshProperties.h"
#include "GO.h"
#include "IMesh.h"










// UNWRITTEN: void ITriggerActivateInteraction::TActor::Prop_Serialize(TScriptDef* scriptDef)
// {


// }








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

// UNWRITTEN: unsigned char ITriggerActivateInteraction::Init()
// {

















// }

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
// UNWRITTEN: unsigned char ITriggerActivateInteraction::IsInteractionCinePlaying()
// {




// }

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

void ITriggerActivateInteraction::DamageActors(ICharacterDaVinci* attacker, float damage) // NONMATCHING: 45/49 instructions; the body is one row longer than the recorded frame (rows 230-243)
{
	TGDamage d;
	int i;
	d.pObject = m_interactionObject;
	d.pObjectAttacker = (IObject*)attacker;
	d.damage = damage;
	TGO::Object_Damage(m_interactionObject, d);
	for (i = 0; i < m_actors.Length(); ++i)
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

// UNWRITTEN: void ITriggerActivateInteraction::LockPosition()
// {












// }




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

// UNWRITTEN: void ITriggerActivateInteraction::CancelInteraction(bool rewind)
// {





// }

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

// UNWRITTEN: void ITriggerActivateInteraction::StartInteraction()
// {








// }

// UNWRITTEN: void ITriggerActivateInteraction::ScriptUpdate(int tick)
// {




// }




















void ITriggerActivateInteraction::SlayEd_QueryDrawInfo(TArray<TInstRenderData*>&) { }

IMPLEMENT_INSTANCE(IInteractionComponent, "IEntity")
IInteractionComponent::IInteractionComponent()
{
}

IMPLEMENT_INSTANCE(IInteractionComponent_LinkObject, "IInteractionComponent")
IInteractionComponent_LinkObject::IInteractionComponent_LinkObject()
{
}

// UNWRITTEN: void IInteractionComponent_LinkObject::Prop_Serialize()
// {


// }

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

// UNWRITTEN: void IInteractionComponent_StatueHack::Prop_Serialize()
// {




// }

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

// UNWRITTEN: void IInteractionComponent_BridgeHack::Prop_Serialize()
// {



// }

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
