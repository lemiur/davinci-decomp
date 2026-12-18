// Line table: IEnzymePuzzle.h, ps2_vu0.h, InstanceManager.h
#include "IEnzymePuzzle.h"
#include "InstanceManager.h"
#include "PuzzleHUD.h"
#include "INewGuiManager.h"
#include "GMMesh.h"
#include "IFXHandleManager.h"
#include "ShellCommonScreenItems.h"
#include "StdMathTrig.h"
#include "TGDaVinciInterface.h"
#include "IMesh.h"
#include "IFXGroup.h"











GUI_IMPLEMENT_SCRIPT(IEnzymePuzzle, IEntity)
IEnzymePuzzle::TStopper::TStopper() : m_used(false), m_startPosition(0.0f, 0.0f, 0.0f), m_endPosition(0.0f, 0.0f, 0.0f), m_mesh(0) { }
IEnzymePuzzle::IEnzymePuzzle()
{
	managerFlags |= 0x100009;
	m_camera = 0;
	for (int i = 0; i < 5; i++)
	{
		m_stoppers[i].m_mesh = 0;
		m_triggerOnUse[i] = 0;
	}
	for (int i = 0; i < 4; i++)
		m_beakers[i] = 0;

	m_currentBeakerType = BEAKER_Empty;
	m_currentBeaker = 0;
	m_pPuzzleHint = 0;
	m_completedTrigger = 0;
	m_exitTrigger = 0;
	m_currentDispenser = 0;
	m_beakerMoveTime = 0.0f;
	for (int i = 0; i < 3; i++)
		m_enzymeOrder[i] = i;
	m_failNextTime = false;
	m_failed = false;
	m_solved = false;
	m_elapsed = 0.0f;
}

void IEnzymePuzzle::Prop_Serialize()
{
	IObject::Prop_Serialize();
	__s_IEnzymePuzzleScriptDef.Prop_AddInst("Camera", m_camera, 0)->nSlayEdPropType = 2;

	__s_IEnzymePuzzleScriptDef.Prop_AddInst("Stopper 1", m_stoppers[0].m_mesh, 0)->nSlayEdPropType = 2;
	__s_IEnzymePuzzleScriptDef.Prop_AddInst("Trigger 1", m_triggerOnUse[0], 0)->nSlayEdPropType = 2;
	__s_IEnzymePuzzleScriptDef.Prop_AddInst("Stopper 2", m_stoppers[1].m_mesh, 0)->nSlayEdPropType = 2;
	__s_IEnzymePuzzleScriptDef.Prop_AddInst("Trigger 2", m_triggerOnUse[1], 0)->nSlayEdPropType = 2;
	__s_IEnzymePuzzleScriptDef.Prop_AddInst("Stopper 3", m_stoppers[2].m_mesh, 0)->nSlayEdPropType = 2;
	__s_IEnzymePuzzleScriptDef.Prop_AddInst("Trigger 3", m_triggerOnUse[2], 0)->nSlayEdPropType = 2;
	__s_IEnzymePuzzleScriptDef.Prop_AddInst("Stopper 4", m_stoppers[3].m_mesh, 0)->nSlayEdPropType = 2;
	__s_IEnzymePuzzleScriptDef.Prop_AddInst("Trigger 4", m_triggerOnUse[3], 0)->nSlayEdPropType = 2;
	__s_IEnzymePuzzleScriptDef.Prop_AddInst("Stopper 5", m_stoppers[4].m_mesh, 0)->nSlayEdPropType = 2;
	__s_IEnzymePuzzleScriptDef.Prop_AddInst("Trigger 5", m_triggerOnUse[4], 0)->nSlayEdPropType = 2;
	Prop_AddPuzzleHint(__s_IEnzymePuzzleScriptDef, m_pPuzzleHint);

	__s_IEnzymePuzzleScriptDef.Prop_AddInst("Empty Beaker", m_beakers[0], 0)->nSlayEdPropType = 2;
	__s_IEnzymePuzzleScriptDef.Prop_AddInst("1/3 Full Beaker", m_beakers[1], 0)->nSlayEdPropType = 2;
	__s_IEnzymePuzzleScriptDef.Prop_AddInst("2/3 Full Beaker", m_beakers[2], 0)->nSlayEdPropType = 2;
	__s_IEnzymePuzzleScriptDef.Prop_AddInst("Full Beaker", m_beakers[3], 0)->nSlayEdPropType = 2;

	__s_IEnzymePuzzleScriptDef.Prop_AddInt("First Enzyme", m_enzymeOrder[0], 0, 0, 4);
	__s_IEnzymePuzzleScriptDef.Prop_AddInt("Second Enzyme", m_enzymeOrder[1], 0, 0, 4);
	__s_IEnzymePuzzleScriptDef.Prop_AddInt("Third Enzyme", m_enzymeOrder[2], 0, 0, 4);

	__s_IEnzymePuzzleScriptDef.Prop_AddInst("Trigger When Completed", m_completedTrigger, 0)->nSlayEdPropType = 2;
	__s_IEnzymePuzzleScriptDef.Prop_AddInst("Trigger When Exited", m_exitTrigger, 0)->nSlayEdPropType = 2;
}

// bool IEnzymePuzzle::Init() // NONMATCHING: needs TGDaVinciInterface::SpawnPickup declaration in TGDaVinciInterface.h
// {
//     IPickup* p;
//     int i;
//     int i;
//     TVector offset;
//     int i;
//     if (!IObject::Init())
//         return false;
//     m_soundPlunger.name.Set("%s\\%s", "sfx", "enzyme_plunge");
//     m_soundPlunger.volume = 100.0f;
//     m_soundPlunger.range = 8000.0f;
//     m_soundPlunger.Init(GetID());
//     m_soundGlassMove.name.Set("%s\\%s", "sfx", "glass_move");
//     m_soundGlassMove.volume = 100.0f;
//     m_soundGlassMove.range = 8000.0f;
//     m_soundGlassMove.Init(GetID());
//     m_soundEnzymeFail.name.Set("%s\\%s", "sfx", "enzyme_fail");
//     m_soundEnzymeFail.volume = 100.0f;
//     m_soundEnzymeFail.range = 8000.0f;
//     m_soundEnzymeFail.Init(GetID());
//     p = TGDaVinciInterface::SpawnPickup("EnzymeBeaker");
//     if (p)
//         p->Ghost();
//     for (i = 0; i < 5; i++)
//     {
//         if (!m_stoppers[i].m_mesh)
//             return false;
//         m_stoppers[i].m_startPosition = m_stoppers[i].m_mesh->Mtx_GetWorld().rl;
//         offset.Set(0.0f, -1.0f, 0.0f);
//         m_stoppers[i].m_endPosition = m_stoppers[i].m_startPosition + offset;
//         m_stoppers[i].m_used = false;
//     }
//     IFXHandleManager::PreCacheEffect(TIDStringLiteral("IDS_FX_ENZYME_FIZZ"));
//     for (i = 0; i < 4; i++)
//     {
//         if (!m_beakers[i])
//             return false;
//         m_beakers[i]->Ghost();
//     }
//     offset = m_beakers[0]->Mtx_GetWorld().rl - m_stoppers[0].m_mesh->Mtx_GetWorld().rl;
//     for (i = 0; i < 5; i++)
//     {
//         offset.y = 0.0f;
//         m_beakerPositions[i] = m_stoppers[i].m_mesh->Mtx_GetWorld().rl + offset;
//         m_beakerPositions[i].y = m_beakers[0]->Mtx_GetWorld().rl.y;
//     }
//     m_elapsed = 0.0f;
//     Ghost();
//     return true;
// }














void MoveMesh(float& timer, float moveTime, float elapsed, const TVector& from, const TVector& to, IMesh* mesh) // NONMATCHING: 77/80, retail loads the clamp's 0.0f early and runs min.s and max.s straight into t; ours stages the min.s result in another register
{
	timer -= elapsed;
	float t = MClamp(1.0f - timer / moveTime, 0.0f, 1.0f);
	t = 1.0f - 0.5f * (1.0f + Vu0Cosine(3.14159274f * t));
	TMatrix4 world = mesh->Mtx_GetWorld();
	world.rl = from * (1.0f - t) + to * t;
	mesh->Mtx_SetWorld(world);
}

// void IEnzymePuzzle::Tick(const TGTickParams& params) // NONMATCHING: reconstruction incomplete
// {
//     TRGB glowColor;
//     INPUT_STREAM stream;
//     unsigned char objectMoving;
//     int i;
//     IPickup* p;
// }


































































































void IEnzymePuzzle::PostRender(const TGRenderParams& params) { (void)params; }

void IEnzymePuzzle::ResetPuzzle()
{
	m_currentDispenser = 0;
	m_selectDelay = 0.0f;
	m_failNextTime = false;
	m_solved = false;
	m_failed = false;
	int i;
	for (i = 0; i < 5; i++)
	{
		m_stoppers[i].m_used = false;
		TMatrix4 world = m_stoppers[i].m_mesh->Mtx_GetWorld();
		world.rl = m_stoppers[i].m_startPosition;
		m_stoppers[i].m_mesh->Mtx_SetWorld(world);
		m_stoppers[i].m_moveTime = 0.0f;
	}

	SelectBeaker(BEAKER_Empty);
	InitBeakerMove(BEAKER_Empty);
}
























void IEnzymePuzzle::DispenseEnzyme()
{
	if (m_stoppers[m_currentDispenser].m_used) return;
	TFXHandle* fx;

	if (m_currentBeakerType == BEAKER_Empty)
	{
		m_stoppers[m_currentDispenser].m_used = true;
		if (m_triggerOnUse[m_currentDispenser])
			SendTrigger(m_triggerOnUse[m_currentDispenser], false);
		m_stoppers[m_currentDispenser].m_moveTime = 1.0f;
		if (m_enzymeOrder[m_currentBeakerType] != m_currentDispenser)
			m_failNextTime = true;
		SelectBeaker(Beaker(m_currentBeakerType + 1));
	}
	else if (!m_failNextTime && m_enzymeOrder[m_currentBeakerType] == m_currentDispenser)
	{

		if (m_currentBeakerType == BEAKER_2_3)
			m_solved = true;
		if (m_triggerOnUse[m_currentDispenser])
			SendTrigger(m_triggerOnUse[m_currentDispenser], false);
		m_stoppers[m_currentDispenser].m_used = true;
		m_stoppers[m_currentDispenser].m_moveTime = 1.0f;
		SelectBeaker(Beaker(m_currentBeakerType + 1));
	}
	else
	{
		m_failed = true;
		m_stoppers[m_currentDispenser].m_used = true;
		m_stoppers[m_currentDispenser].m_moveTime = 1.0f;
		fx = IFXHandleManager::SpawnTransientEffect(TIDStringLiteral("IDS_FX_ENZYME_FIZZ")); if (fx)
		{
			fx->SetPosition(m_currentBeaker->Mtx_GetWorld());
			fx->ProcEvent(TFXEvent(PEM_TRIGGER));
		}
	}

}

// void IEnzymePuzzle::SetEnzymeText() // NONMATCHING: reconstruction incomplete
// {
//     TIDString enzymeDescription;
















// }











void IEnzymePuzzle::Trigger()
{
	TPuzzleHUDManager::GetHUD()->Show("Enzyme", true, false, false, false);
	unsigned char valid = 0;
	if (m_pPuzzleHint)
	{
		valid = m_pPuzzleHint->IsHintValid();
	}

	if (!valid)
	{
		TButtonPrompt* prompt = rtti_cast<TButtonPrompt>(TPuzzleHUDManager::GetGui()->FindItem(TIDStringLiteral("HintButton")));
		if (prompt)
			prompt->SetHierarchyVisible(false);
	}
	ResetPuzzle();
	UnGhost();
	SendTrigger(m_camera, false);

	m_elapsed = 0.0f;

}

void IEnzymePuzzle::UnTrigger()
{
	SendTrigger(m_camera, true);
	SendTrigger(m_exitTrigger, false);
	Ghost();

	TTextScreenItem* text = rtti_cast<TTextScreenItem>(TPuzzleHUDManager::GetHUD()->FindChild(TIDStringLiteral("EnzymeInfo")));
	if (text)
		text->SetVisible(false);
	if (m_currentBeaker)
	{
		if (m_currentBeaker->m_pMesh)
			m_currentBeaker->m_pMesh->m_meshGlow = false;
	}
	TPuzzleHUDManager::GetHUD()->Hide(true);

}
















void IEnzymePuzzle::SlayEd_QueryDrawInfo(TArray<TInstRenderData*>&) { }
