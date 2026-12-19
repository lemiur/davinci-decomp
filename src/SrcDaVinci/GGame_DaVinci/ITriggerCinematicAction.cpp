#include "ITriggerCinematicAction.h"
#include "IDirector.h"
#include "PuzzleHUD.h"
#include "GO.h"





















IMPLEMENT_INSTANCE(ITriggerCinematicAction, "IEntity")
ITriggerCinematicAction::ITriggerCinematicAction()
	: m_posOffsetX(0.0f), m_posOffsetY(0.0f), m_posOffsetZ(20.0f),
	  m_rotOffsetX(0.0f), m_rotOffsetY(0.0f), m_rotOffsetZ(0.0f), m_pCine(0)
{






}

void ITriggerCinematicAction::Prop_Serialize()
{
	IEntity::Prop_Serialize();
	ITriggerCinematicAction::GetScriptDef()->Prop_AddInst("IDirector", m_pCine, 0)->nSlayEdPropType = 2;

	ITriggerCinematicAction::GetScriptDef()->_fl_Prop_Group_Begin("Positioning", this, 0, __FILE__, __LINE__);
	ITriggerCinematicAction::GetScriptDef()->_fl_Prop_Group_Begin("Position Offset", this, 0, __FILE__, __LINE__);
	ITriggerCinematicAction::GetScriptDef()->Prop_AddFlt("Left/Right", m_posOffsetX, 0, -1.0e38f, 1.0e38f);
	ITriggerCinematicAction::GetScriptDef()->Prop_AddFlt("Up/Down", m_posOffsetY, 0, -1.0e38f, 1.0e38f);
	ITriggerCinematicAction::GetScriptDef()->Prop_AddFlt("Closer/Further", m_posOffsetZ, 0, -1.0e38f, 1.0e38f);
	ITriggerCinematicAction::GetScriptDef()->__Prop_Group_End();
	ITriggerCinematicAction::GetScriptDef()->_fl_Prop_Group_Begin("Rotation Offset", this, 0, __FILE__, __LINE__);
	ITriggerCinematicAction::GetScriptDef()->Prop_AddFlt("Rotation Y", m_rotOffsetX, 0, -1.0e38f, 1.0e38f); // QUIRK: the X field is labelled Y and the Y field X
	ITriggerCinematicAction::GetScriptDef()->Prop_AddFlt("Rotation X", m_rotOffsetY, 0, -1.0e38f, 1.0e38f);
	ITriggerCinematicAction::GetScriptDef()->Prop_AddFlt("Rotation Z", m_rotOffsetZ, 0, -1.0e38f, 1.0e38f);
	ITriggerCinematicAction::GetScriptDef()->__Prop_Group_End();
	ITriggerCinematicAction::GetScriptDef()->__Prop_Group_End();
}

bool ITriggerCinematicAction::Init()
{
	if (!IEntity::Init())
		return false;

	const float DEG_TO_RAD = 0.0174532924f;
	m_rotOffsetX *= DEG_TO_RAD;
	m_rotOffsetY *= DEG_TO_RAD;
	m_rotOffsetZ *= DEG_TO_RAD;

	return true;
}



void ITriggerCinematicAction::Trigger() { static_cast<ICinematicAction*>(ICinematicAction::GetSingleton())->Trigger(this); }





IMPLEMENT_INSTANCE(ICinematicAction, "IEntity")
ICinematicAction::ICinematicAction()
	: m_timer(0.0f),
	  m_bTriggered(false),
	  m_pAction(0),
	  m_pLight1(0),
	  m_pLight2(0),
	  m_pLightState(0)
{

	managerFlags |= MANAGER_SINGLETON | 0x100400;
	managerFlags &= ~0x8;
}



// UNWRITTEN: unsigned char L_UpdateLight(TDynLightParams& params)
// {

// }

// UNWRITTEN: void ICinematicAction::Trigger(ITriggerCinematicAction* trigger)
// {
//   TMatrix4 camMtx;
//   TMatrix4 world;
//   TMatrix4 mat;









































// }

// UNWRITTEN: void ICinematicAction::Tick(const TGTickParams& params)
// {











// }

// UNWRITTEN: void ICinematicAction::PostRender(const TGRenderParams& params)
// {










// }

void ICinematicAction::UnTrigger()
{
	TPuzzleHUDManager::GetHUD()->Hide(true);

	SendTrigger(m_pAction->m_pCine, true);

	m_pAction->m_pCine->HideAll(true);

	managerFlags &= ~0x8;

	m_bTriggered = false;
	m_timer = 0.0f;
	m_pAction = 0;

	if (m_pLight1)
		TGOLight::DynLight_Delete(m_pLight1);
	m_pLight1 = 0;

	if (m_pLight2)
		TGOLight::DynLight_Delete(m_pLight2);
	m_pLight2 = 0;

}
