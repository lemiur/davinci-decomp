// GameAPIScene.cpp -- scene loading, rendering and queries
#include "GameAPIImplement.h"
#include "EngineMain.h"
#include "GameAPIScene.h"

enum
{
	SCENE_WIREFRAME = 0x1,
	SCENE_NO_LIGHTMAPS = 0x2,
	SCENE_NO_TEXTURES = 0x20,
	SCENE_FIRST_LAYER_ONLY = 0x40,
	SCENE_RENDER_COLLISION = 0x1000,
	RESOURCE_SCENE = 32
};

static TVector TransformPoint(const TMatrix4& matrix, const TVector& point)
{
	TVector result;
	Matrix4Transform(&result, &matrix, &point);
	return result;
}





















TCollisionInterface* TIF_EngineAPI_Implement::Collision_QueryFromScene(int persistentBrushHandle)
{
	return pSceneWorld->dCollision[persistentBrushHandle];
}
bool TIF_EngineAPI_Implement::CacheScene(const TFileName& name, void* pAppData, TGameSceneInfo& info)
{
	gI->pRes->SetSceneAppData(pAppData);

	TMeshWorld* pWorld = static_cast<TMeshWorld*>(gI->pRes->Lock(name, RESOURCE_SCENE, cacheFlags));
	if (!pWorld)
		return false;

	info.containsBSP = false;
	info.nPoly = 0;
	info.nVector = 0;

	info.containsBSP = pWorld->pBsp ? 1 : 0;
	info.nSector = pWorld->dSector.Length();

	info.pSurfaceManager = pWorld->pBsp->pSurfaceManager; // QUIRK: assumes pBsp is present even when containsBSP is false

	info.boundBoxMin = pWorld->boundMin;
	info.boundBoxMax = pWorld->boundMax;

	m_sceneName = name.GetFile(REMOVE_EXT);

	if (info.boundBoxMin.x > info.boundBoxMax.x)
	{
		const int extent = 10000;

		info.boundBoxMin.Set(-extent, -extent, -extent);
		info.boundBoxMax.Set(extent, extent, extent);
	}

	return true;
}



void TIF_EngineAPI_Implement::Scene_UpdateRenderFlags(unsigned int flags)
{
	if (gI->pScene->UpdateRenderModes((flags & SCENE_NO_TEXTURES) ? 0 : 1, (flags & SCENE_NO_LIGHTMAPS) ? 0 : 1, (flags & SCENE_FIRST_LAYER_ONLY) ? 1 : 0))
	{


		gI->pRender->Preprocess_ResetList();
		if (pSceneWorld)
			pSceneWorld->UpdateRenderableList();
	}
}
bool TIF_EngineAPI_Implement::Scene_Begin(const TFileName& filename, TGameSceneInfo& info, TSceneResourceLoadData* pData)
{
	if (CacheScene(filename, pData, info))
	{
		gI->pGame->MapSet(filename);
		if (pSceneWorld->pBsp)
		{
		TCollisionTree* pTree = TCollisionTree::s_pSceneTree = new TCollisionTree(pSceneWorld->pBsp, false);
		gI->pCollision = pTree;
			gI->pSound->SetCollisionTree(pTree);
		}

		return true;
	}
	return false;
}
bool TIF_EngineAPI_Implement::Scene_End()
{
	delete gI->pCollision;
	gI->pCollision = 0;
	TCollisionTree::s_pSceneTree = 0;

	gI->pSound->SetCollisionTree(0);

	gI->pRes->Unlock(pSceneWorld);
	pSceneWorld = 0;
	return true;
}
bool TIF_EngineAPI_Implement::Scene_RenderAll(const TMatrix4& matrix, unsigned int flags) // NONMATCHING: the collision flags test has an extra line row during matrix copy
{
	if (flags & SCENE_RENDER_COLLISION)
	{
		TRenderMatrix rmatrix;
		rmatrix.inverse = matrix;
		rmatrix.forward.Inverse(rmatrix.inverse);
		if (flags & SCENE_WIREFRAME)
		{
			IStandard->base.pIF->pRender->State_PushVar(RENDVAR_WIREFRAME);
			IStandard->base.pIF->pRender->State_SetVar(RENDVAR_WIREFRAME, true);
			pSceneWorld->Render_CollisionInfo(rmatrix, flags);
			IStandard->base.pIF->pRender->State_PopVar(RENDVAR_WIREFRAME);
		}
		else
			pSceneWorld->Render_CollisionInfo(rmatrix, flags);
	}

	return true;
}



TModelSpec* TIF_EngineAPI_Implement::Scene_GetMeshSpec(int) { return 0; }
bool TIF_EngineAPI_Implement::Scene_SetFogMode(float farClip, const TFogMode* pInfo)
{
	gI->pRender->View_SetClipFar(farClip);
	if (pInfo->enabled)
		pSceneWorld->SetFogMode(pInfo);
	else
		gI->pRender->State_SetVar(RENDVAR_ENABLEFOG, false);
	return true;
}

int TIF_EngineAPI_Implement::Scene_QuerySectorCount()
{
	if (pSceneWorld)
		return pSceneWorld->dSector.Length();

	return -1;
}



















TString TIF_EngineAPI_Implement::Scene_MoverInfo(unsigned int&, bool&)
{
	return TString("-0-");
}

























































bool TIF_EngineAPI_Implement::Scene_MoverModified(unsigned int&, bool&, const TMatrix4x4*, const TMatrix4*) { return true; }

bool TIF_EngineAPI_Implement::Scene_LightCreateModify(TLightDescriptor* pDesc)
{
	if (!pDesc->pHandle)
		return false;





	TSceneLights::CreateModifyLight(pDesc->pHandle->handle, pDesc, pDesc->pHandle->handle == 0);



	return true;
}

bool TIF_EngineAPI_Implement::Scene_LightDelete(TLightDescriptor* pDesc)
{
	TSceneLights::DeleteDynamicLight(pDesc->pHandle->handle);
	return true;
}


bool TIF_EngineAPI_Implement::Scene_MoverGetBoundSphere(int brushHandle, TVector& center, float& radius, const TMatrix4& matrix)
{
	TMMesh* pMesh = pSceneWorld->dSolid[brushHandle].m_pSolid;

	center = TransformPoint(matrix, pMesh->boundSphereCenter);
	radius = pMesh->boundSphereRadius;
	return true;
}




void TIF_EngineAPI_Implement::Scene_SetGlobalLights(TVector* pGlobalDir, TRGB* pGlobalColor, int nGlobalLights, TRGBA* pGlobalAmbient) { gI->pRender->SetRenderMesh_GlobalLights(pGlobalDir, pGlobalColor, nGlobalLights, pGlobalAmbient); }
















void TIF_EngineAPI_Implement::Scene_QuerySegmentation(int& totalSector, int& sectorsSegmented)
{
	totalSector = sectorsSegmented = 0;
	if (!pSceneWorld)
		return;

	totalSector = 0; // QUIRK: repeats the zero store after checking pSceneWorld
	for (int i = 0; i < pSceneWorld->dSector.Length(); i++)
	{
		if (pSceneWorld->dSector[i].m_null)
			continue;

		totalSector++;
		if (pSceneWorld->dSector[i].m_iSegment != -1)
			sectorsSegmented++;
	}
}




bool TIF_EngineAPI_Implement::Scene_IsRaining()
{
	return gSceneMgrPtr->m_RainMgr.m_enable;
}


bool TIF_EngineAPI_Implement::Scene_EffectedByWeather(const TVector& pos)
{
	return gSceneMgrPtr->EffectedByWeather(pos);
}


void TIF_EngineAPI_Implement::Scene_SetSplashPoint(const TVector& pos, const TVector& nrm)
{
	gSceneMgrPtr->SetSplashPoint(pos, nrm);
}
