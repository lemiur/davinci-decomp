#include "IMovingProp.h"
#include "InstanceManager.h"
#include "GO.h"
#include "ISectorInfo.h"
#include "GMMesh.h"
#include "Manager_Object.h"
#include <limits.h>





































IMPLEMENT_INSTANCE(IMovingProp, "IMesh")
IMovingProp::IMovingProp()
	: m_LightByLocalLightsOnly(false), m_UseMoverLighting(false)
{


	managerFlags = 1;
	managerFlags |= 0x200000;
	managerFlags |= 0x8;


	mesh.m_file.SetPath("props");

	m_enableGravity = false;
	m_bHasCollision = false;
	m_bInitiallyMoving = false;
	m_neverSleep = false;
	m_applyStaticLightingInitialized = false;
	m_applyStaticLighting = false;
	m_lightingHandle = -1;

	m_updateBaseInRender = false;




}

IMovingProp::~IMovingProp()
{

}

bool IMovingProp::Init()
{
	bool bReturn = false;

	if (!IMesh::Init())
		return false;

	m_aMoverSounds.Init(GetID(), 0.4f);

	if (m_bInitiallyMoving)
	{
		if (Cine_Select(0))
			Cine_Play(CINESTATE_PLAY, false);
	}



	TGO::Collision_EnableAll(this, false);










	bReturn = true;
	TVector vec;
	TMatrix4 matrix = Mtx_GetWorld();
	matrix.ExtractScale(&vec);
	m_storeScale = MPow(vec.x * vec.y * vec.z, 1.0f / 3.0f);
	if (MAbs(m_storeScale - 1.0f) < 0.001f)
		m_storeScale = 1.0f;

	m_StartingMatrix = Mtx_GetWorld();

	return bReturn;
}

void IMovingProp::Tick(const TGTickParams& params)
{
	m_aMoverSounds.Tick(params.elapsed);
	IMesh::Tick(params);

	m_pMesh->Update_Base(Mtx_GetWorld(), 0.0f, m_objectScale);

}

void IMovingProp::Prop_Serialize()
{
	IMesh::Prop_Serialize();

	__s_IMovingPropScriptDef.Prop_AddBool("Initially moving?", m_bInitiallyMoving, 0);
	__s_IMovingPropScriptDef.Prop_AddBool("Never sleep?", m_neverSleep, 0);

	__s_IMovingPropScriptDef.Prop_AddBool("Static lighting?", m_applyStaticLighting, 0);

	__s_IMovingPropScriptDef.Prop_AddBool("Use Mover Lighting?", m_UseMoverLighting, 0);

	IMovingProp::GetScriptDef()->_fl_Prop_AddGrp("Mover Sounds", m_aMoverSounds, 0, __FILE__, __LINE__);

	__s_IMovingPropScriptDef.Prop_AddInst("Secondary owning render sector", m_pTieToSector_Secondary, 0);

	__s_IMovingPropScriptDef.Prop_AddInt("__lighthandle", m_lightingHandle, 2, INT_MIN, INT_MAX);



}


void IMovingProp::Render(const TGRenderParams& params)
{
	if (!m_pMesh->m_IF->StreamLoaded())
		return;

	if (!m_applyStaticLightingInitialized)
	{
		// The mesh binds to its static lighting once, on the first frame it can.




		m_applyStaticLightingInitialized = true;
		if (m_applyStaticLighting)
		{
			TColor ambient;
			if (m_pMesh->m_IF->BindToStaticLighting(m_pMesh->m_baseMesh, m_lightingHandle, ambient))
				pLightingState->m_moveableLightsOnly = true;

			m_ambientLightClass = 3;
		}
	}

	if (m_storeScale != 1.0f)
	{
		float magnitude = Mtx_GetWorld().rx.Length();
		if (MAbs(magnitude - 1.0f) < 0.05f)
		{
			// The cinematic has not scaled the prop: render it at the scale it was placed with.




			m_objectScale = m_storeScale;
		}
	}




	if (m_LightByLocalLightsOnly)
	{
		TVector Offset = Mtx_GetWorld().rl - m_StartingMatrix.rl; // move the local lights along with the prop for this render
		for (int i = 0; i < pLightingState->m_state.m_nLights; i++)
		{
			pLightingState->m_state.m_pLights[i]->location += Offset;
		}
	}

	IMesh::Render(params);


	if (m_LightByLocalLightsOnly)
	{
		TVector Offset = Mtx_GetWorld().rl - m_StartingMatrix.rl; // and back
		for (int i = 0; i < pLightingState->m_state.m_nLights; i++)
		{
			pLightingState->m_state.m_pLights[i]->location -= Offset;
		}
	}
}


void IMovingProp::LightState_Init()
{
	if (pLightingState)
		return;

	if (m_LightByLocalLightsOnly)
		pLightingState = new TStaticLocalLightObjectLightingState(this);
	else if (m_UseMoverLighting)
		pLightingState = new TDynamicObjectLightingState(this);
	else
		pLightingState = new TStaticObjectLightingState(this);
}


bool IMovingProp::Lighting_UseStatic(TLightingUseStatic& aLightingUseStatic)
{
	aLightingUseStatic.m_pHandle = &m_lightingHandle;
	return m_applyStaticLighting;
}
void IMovingProp::Trigger()
{
	if (!Cine_IsPlaying())
		Cine_Play(CINESTATE_PLAY, false);
}
void IMovingProp::UnTrigger()
{
	if (Cine_IsPlaying())
		Cine_Play(CINESTATE_STOP, false);
}



void IMovingProp::Event_CineStart()
{
	m_aMoverSounds.Start(16);
}



void IMovingProp::Event_CineEnd()
{
	m_aMoverSounds.Stop();
}

void IMovingProp::Mtx_SetWorld(const TMatrix4& input)
{
	IMesh::Mtx_SetWorld(input);

	if (m_pMesh)
	{
		m_pMesh->m_boundSphere.m_currentCenter = input.rl;
	}
}
