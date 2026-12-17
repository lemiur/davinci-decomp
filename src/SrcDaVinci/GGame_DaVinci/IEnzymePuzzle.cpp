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
static inline void Prop_AddEnzymeHint(TScriptDef& def, const char* name, int& field) { TArray<TTypeInfoPrim> aTypes; aTypes.Add(IPuzzleHint::GetRTTI()); def.__Prop_AddInst(name, field, false, 0, aTypes); }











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
	{ TProperty* p; { TArray<TTypeInfoPrim> aTypes; aTypes.Add(IObject::GetRTTI()); p = __s_IEnzymePuzzleScriptDef.__Prop_AddInst("Camera", *(int*)&m_camera, false, 0, aTypes); } p->nSlayEdPropType = 2; }

	{ TProperty* p; { TArray<TTypeInfoPrim> aTypes; aTypes.Add(IMesh::GetRTTI()); p = __s_IEnzymePuzzleScriptDef.__Prop_AddInst("Stopper 1", *(int*)&m_stoppers[0].m_mesh, false, 0, aTypes); } p->nSlayEdPropType = 2; }
	{ TProperty* p; { TArray<TTypeInfoPrim> aTypes; aTypes.Add(IObject::GetRTTI()); p = __s_IEnzymePuzzleScriptDef.__Prop_AddInst("Trigger 1", *(int*)&m_triggerOnUse[0], false, 0, aTypes); } p->nSlayEdPropType = 2; }
	{ TProperty* p; { TArray<TTypeInfoPrim> aTypes; aTypes.Add(IMesh::GetRTTI()); p = __s_IEnzymePuzzleScriptDef.__Prop_AddInst("Stopper 2", *(int*)&m_stoppers[1].m_mesh, false, 0, aTypes); } p->nSlayEdPropType = 2; }
	{ TProperty* p; { TArray<TTypeInfoPrim> aTypes; aTypes.Add(IObject::GetRTTI()); p = __s_IEnzymePuzzleScriptDef.__Prop_AddInst("Trigger 2", *(int*)&m_triggerOnUse[1], false, 0, aTypes); } p->nSlayEdPropType = 2; }
	{ TProperty* p; { TArray<TTypeInfoPrim> aTypes; aTypes.Add(IMesh::GetRTTI()); p = __s_IEnzymePuzzleScriptDef.__Prop_AddInst("Stopper 3", *(int*)&m_stoppers[2].m_mesh, false, 0, aTypes); } p->nSlayEdPropType = 2; }
	{ TProperty* p; { TArray<TTypeInfoPrim> aTypes; aTypes.Add(IObject::GetRTTI()); p = __s_IEnzymePuzzleScriptDef.__Prop_AddInst("Trigger 3", *(int*)&m_triggerOnUse[2], false, 0, aTypes); } p->nSlayEdPropType = 2; }
	{ TProperty* p; { TArray<TTypeInfoPrim> aTypes; aTypes.Add(IMesh::GetRTTI()); p = __s_IEnzymePuzzleScriptDef.__Prop_AddInst("Stopper 4", *(int*)&m_stoppers[3].m_mesh, false, 0, aTypes); } p->nSlayEdPropType = 2; }
	{ TProperty* p; { TArray<TTypeInfoPrim> aTypes; aTypes.Add(IObject::GetRTTI()); p = __s_IEnzymePuzzleScriptDef.__Prop_AddInst("Trigger 4", *(int*)&m_triggerOnUse[3], false, 0, aTypes); } p->nSlayEdPropType = 2; }
	{ TProperty* p; { TArray<TTypeInfoPrim> aTypes; aTypes.Add(IMesh::GetRTTI()); p = __s_IEnzymePuzzleScriptDef.__Prop_AddInst("Stopper 5", *(int*)&m_stoppers[4].m_mesh, false, 0, aTypes); } p->nSlayEdPropType = 2; }
	{ TProperty* p; { TArray<TTypeInfoPrim> aTypes; aTypes.Add(IObject::GetRTTI()); p = __s_IEnzymePuzzleScriptDef.__Prop_AddInst("Trigger 5", *(int*)&m_triggerOnUse[4], false, 0, aTypes); } p->nSlayEdPropType = 2; }
	{ Prop_AddEnzymeHint(__s_IEnzymePuzzleScriptDef, "Puzzle Hint Object", *(int*)&m_pPuzzleHint); }

	{ TProperty* p; { TArray<TTypeInfoPrim> aTypes; aTypes.Add(IMesh::GetRTTI()); p = __s_IEnzymePuzzleScriptDef.__Prop_AddInst("Empty Beaker", *(int*)&m_beakers[0], false, 0, aTypes); } p->nSlayEdPropType = 2; }
	{ TProperty* p; { TArray<TTypeInfoPrim> aTypes; aTypes.Add(IMesh::GetRTTI()); p = __s_IEnzymePuzzleScriptDef.__Prop_AddInst("1/3 Full Beaker", *(int*)&m_beakers[1], false, 0, aTypes); } p->nSlayEdPropType = 2; }
	{ TProperty* p; { TArray<TTypeInfoPrim> aTypes; aTypes.Add(IMesh::GetRTTI()); p = __s_IEnzymePuzzleScriptDef.__Prop_AddInst("2/3 Full Beaker", *(int*)&m_beakers[2], false, 0, aTypes); } p->nSlayEdPropType = 2; }
	{ TProperty* p; { TArray<TTypeInfoPrim> aTypes; aTypes.Add(IMesh::GetRTTI()); p = __s_IEnzymePuzzleScriptDef.__Prop_AddInst("Full Beaker", *(int*)&m_beakers[3], false, 0, aTypes); } p->nSlayEdPropType = 2; }

	__s_IEnzymePuzzleScriptDef.Prop_AddInt("First Enzyme", m_enzymeOrder[0], 0, 0, 4);
	__s_IEnzymePuzzleScriptDef.Prop_AddInt("Second Enzyme", m_enzymeOrder[1], 0, 0, 4);
	__s_IEnzymePuzzleScriptDef.Prop_AddInt("Third Enzyme", m_enzymeOrder[2], 0, 0, 4);

	{ TProperty* p; { TArray<TTypeInfoPrim> aTypes; aTypes.Add(IObject::GetRTTI()); p = __s_IEnzymePuzzleScriptDef.__Prop_AddInst("Trigger When Completed", *(int*)&m_completedTrigger, false, 0, aTypes); } p->nSlayEdPropType = 2; }
	{ TProperty* p; { TArray<TTypeInfoPrim> aTypes; aTypes.Add(IObject::GetRTTI()); p = __s_IEnzymePuzzleScriptDef.__Prop_AddInst("Trigger When Exited", *(int*)&m_exitTrigger, false, 0, aTypes); } p->nSlayEdPropType = 2; }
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

// void MoveMesh(float& timer, float moveTime, float elapsed, const TVector& from, const TVector& to, IMesh* mesh) // NONMATCHING: reconstruction incomplete
// {
//     float t;
//     TMatrix4 world;
// }

// void IEnzymePuzzle::Tick(const TGTickParams& params) // NONMATCHING: reconstruction incomplete
// {
//     TRGB glowColor;
//     INPUT_STREAM stream;
//     unsigned char objectMoving;
//     int i;
//     IPickup* p;
// }

void IEnzymePuzzle::PostRender(const TGRenderParams& params) { (void)params; }

void IEnzymePuzzle::ResetPuzzle() // NONMATCHING: needs complete IMesh type in its header
{
	/*
	int i;
	TMatrix4 world;

	m_currentDispenser = 0;
	m_selectDelay = 0.0f;
	m_failNextTime = false;
	m_solved = false;
	m_failed = false;
	for (i = 0; i < 5; i++)
	{
		m_stoppers[i].m_used = false;
		world = m_stoppers[i].m_mesh->Mtx_GetWorld();
		m_stoppers[i].m_startPosition = world.rl;
		m_stoppers[i].m_endPosition = world.rl;
		m_stoppers[i].m_mesh->Mtx_SetWorld(world);
		m_stoppers[i].m_moveTime = 0.0f;
	}
	m_currentBeakerType = BEAKER_Empty;
	IMesh* mesh = 0;
	for (i = 0; i < 4; i++)
	{
		if (i == m_currentBeakerType)
		{
			m_beakers[i]->UnGhost();
			mesh = m_beakers[i];
		}
		else
			m_beakers[i]->Ghost();
	}
	if (m_currentBeaker)
		mesh->Mtx_SetWorld(m_currentBeaker->Mtx_GetWorld());
	m_currentBeaker = mesh;
	m_beakerMoveTime = 0.25f;
	m_beakerStartPosition = m_currentBeaker->Mtx_GetWorld().rl;
	m_beakerEndPosition = m_beakerPositions[m_currentBeakerType];
	SetEnzymeText();
	m_currentDispenser = 0;
	*/
}

void IEnzymePuzzle::DispenseEnzyme() // NONMATCHING: needs complete IMesh and TFXEvent types
{
	/*
	TFXHandle* fx;

	if (!m_stoppers[m_currentDispenser].m_used && m_currentBeakerType == BEAKER_Empty)
	{
		m_stoppers[m_currentDispenser].m_used = true;
		if (m_triggerOnUse[m_currentDispenser])
			SendTrigger(m_triggerOnUse[m_currentDispenser], false);
		m_stoppers[m_currentDispenser].m_moveTime = 1.0f;
		if (m_enzymeOrder[m_currentBeakerType] != m_currentDispenser)
			m_failNextTime = true;
		m_currentBeakerType = Beaker(m_currentBeakerType + 1);
		IMesh* mesh = 0;
		for (int i = 0; i < 4; i++)
		{
			if (i == m_currentBeakerType)
			{
				m_beakers[i]->UnGhost();
				mesh = m_beakers[i];
			}
			else
				m_beakers[i]->Ghost();
		}
		if (m_currentBeaker)
			mesh->Mtx_SetWorld(m_currentBeaker->Mtx_GetWorld());
		m_currentBeaker = mesh;
	}
	else if (!m_failNextTime && m_enzymeOrder[m_currentBeakerType] == m_currentDispenser)
	{
		if (m_currentBeakerType == BEAKER_2_3)
			m_solved = true;
		if (m_triggerOnUse[m_currentDispenser])
			SendTrigger(m_triggerOnUse[m_currentDispenser], false);
		m_stoppers[m_currentDispenser].m_used = true;
		m_stoppers[m_currentDispenser].m_moveTime = 1.0f;
		m_currentBeakerType = Beaker(m_currentBeakerType + 1);
		IMesh* mesh = 0;
		for (int i = 0; i < 4; i++)
		{
			if (i == m_currentBeakerType)
			{
				m_beakers[i]->UnGhost();
				mesh = m_beakers[i];
			}
			else
				m_beakers[i]->Ghost();
		}
		if (m_currentBeaker)
			mesh->Mtx_SetWorld(m_currentBeaker->Mtx_GetWorld());
		m_currentBeaker = mesh;
	}
	else
	{
		m_failed = true;
		m_stoppers[m_currentDispenser].m_used = true;
		m_stoppers[m_currentDispenser].m_moveTime = 1.0f;
		fx = IFXHandleManager::SpawnTransientEffect(TIDStringLiteral("IDS_FX_ENZYME_FIZZ"));
		if (fx)
		{
			fx->SetPosition(m_currentBeaker->Mtx_GetWorld());
			TFXEvent event;
			event.m_eventID = 4;
			fx->ProcEvent(event);
		}
	}
	*/
}

// void IEnzymePuzzle::SetEnzymeText() // NONMATCHING: reconstruction incomplete
// {
//     TIDString enzymeDescription;
// }

// void IEnzymePuzzle::Trigger() // NONMATCHING: needs TGMMesh::SetGlowParams and TGMMesh::m_meshGlow in GMMesh.h
// {
//     unsigned char valid;
// }

// void IEnzymePuzzle::UnTrigger() // NONMATCHING: needs IMesh::m_pMesh and TGMMesh::m_meshGlow declarations
// {
// }

void IEnzymePuzzle::SlayEd_QueryDrawInfo(TArray<TInstRenderData*>&) { }
