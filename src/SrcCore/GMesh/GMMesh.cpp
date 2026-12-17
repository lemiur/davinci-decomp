// Line table: EGlobalMeshRenderTypes.h, StdDynArray.hpp, StdDynArray.h, StdHashString.h
#include "GMMesh.h"
#include "EGlobalMeshRenderTypes.h"
#include "projectilemacro.h" // TMeshPrecache
#include "EGInterface.h" // TEInterface
#include "GameAPI.h" // TIF_EngineAPI
#include "GameAPIScene.h" // TEResInterface
#include "GO.h" // TGORender
#include "ps2_materialsort.h" // TMaterialSortManager














































// UNWRITTEN: TMeshBoundInfo* TResourceCache<TMeshBoundInfo, 34, 4>::Lock(const char* fileName)
// {
//   TMeshBoundInfo* entry;
//   TString file;
//   void* res;














// }





void TGMMeshSpec::GetResourceLockName(TFileName& name) const
{
	name.Clear();
	char* pPath;

	pPath = m_file.GetPath();
	if (m_useMapDir)
	{
		if (StrNICmp(pPath, "Levels", StrLen("Levels")) != 0)
		// (retail's line table records no rows between the test and its statement)



			name.SetPath("Levels");
	}
	else
	{
		if (StrNICmp(pPath, "Meshes", StrLen("Meshes")) != 0)
		// (as above)



			name.SetPath("Meshes");
	}
	name.ChildPath(m_file.GetPath());


	name.SetFileOnly(m_file);
	name.SetExt(IStandard->base.pIF->pRes->GetResourceTypeExtension(4));


}




TGMMesh::TGMMesh()
	: m_IsSimpleMesh(0)
	, m_dynamicLightIntensityFactor(1.0f)
{

	m_pBoundInfo = 0;
	m_pAttachmentInfo = 0;
	m_pManagerNext = 0;
	m_managerData = 0;
	m_useFixedDirectionLight = 0;

	m_initialized = 0;
	m_ginFileOverride = 0;

	m_scaleCache = 1.0f;

	m_nofailMessage = 0;

	m_nFader = 0;

	m_texnameCallback = 0;

	m_anySuitable = 0;

	m_acceptDefaultGin = 0;

	m_fFirstLightPass = 1;

	m_IF = 0;
	m_resource = 0;
	m_hAnim = 0;
	m_pProperties = 0;

	m_baseMesh = 0;

	m_nMaxApplyLight = 4;

	m_meshGlow = 0;

	m_IsHoloGraph = 0;
	m_pNextToDestroy = 0;
}

// UNWRITTEN: TGMMesh::~TGMMesh()
// {

// }










void TGMMesh::TrashBones() { m_IF->MeshModel_TrashBones(); }





void TGMMesh::AllocateBones() { m_IF->MeshModel_AllocateBones(); }


// UNWRITTEN: unsigned char TGMMesh::Load(const TGMMeshSpec& spec, bool, bool, bool)
// {
//   TFileName resName;
//   unsigned int flags;
//   unsigned char alreadyLoaded;
//   TFileName fileName;
//   char filePath[256];






































































// }
























// UNWRITTEN: void TGMMesh::InitProperties()
// {
//   int totalBounds;
//   int i;
//   int i;
//   int i;
//   int i;
//   TMatrix4* base;
//   int j;
//   TMatrix4 offset;
//   short bone;
//   TGMAttachment* pAtt;
//   int caps;
//   int i;
//   int i;
//   int j;




































// }

TVector TGMMesh::GetMeshOrigin()
{
	return m_IF->Mesh_GetModel2World().rl;
}

bool TGMMesh::GetLightList(TArray<unsigned int>& dList)
{
	dList.Clear();
	VerifyFaders();
	for (int i = 0; i < m_nFader; i++)
		dList.Add(m_dFader[i].handle);

	return 1;
}




void TGMMesh::SetLightVerificationRoutine(TLightDescriptor* (*verify)(unsigned int)) { s_verifyLight = verify; }



void TGMMesh::SetCollisionTraceRoutine(bool (*trace)(const TVector&, const TVector&)) { s_collisionTrace = trace; }



void TGMMesh::SetCollisionTraceDelay(float delayBetweenTraces) { s_collisionTraceDelay = delayBetweenTraces; }

void TGMMesh::VerifyFaders()
{
	for (int i = m_nFader - 1; i >= 0; i--)
	{
		if (!(m_dFader[i].pTemp = s_verifyLight(m_dFader[i].handle)))
		{
			m_nFader--;
			for (int j = i; j < m_nFader; j++)
				m_dFader[j] = m_dFader[j + 1];
		}
	}
}
// UNWRITTEN: unsigned char TGMMesh::Unload()
// {
//   int i;
//   int n;









































// }

void TGMMesh::CoreLight(signed char mesh, int nLight, const unsigned int* dLight)
{
	TLightDescriptor* pArray[16];
	int count = 0;
	for (int i = 0; i < nLight; i++)
	{
		TLightDescriptor* pDesc = s_verifyLight(dLight[i]);
		if (pDesc)
			pArray[count++] = pDesc;

		if (count == 16)
			break;
	}
	m_IF->LightMesh(mesh, count, pArray);
	if (m_useFixedDirectionLight)
		m_IF->LightMesh_ApplyFixedDirectionLight(m_fixedLight_localSpaceDirection, m_fixedLight_color);
}
void TGMMesh::CoreLight(signed char mesh, TArray<unsigned int>& dLight, bool removeDeleted)
{
	TLightDescriptor* pArray[16];
	int count = 0;
	for (int i = dLight.Length() - 1; i >= 0; i--)
	{
		TLightDescriptor* pDesc = s_verifyLight(dLight[i]);
		if (pDesc)
		{
			pArray[count++] = pDesc;

			if (count == 16)
				break;
		}
		else
		{
			if (removeDeleted)
				dLight.Remove(i);
		}
	}
	m_IF->LightMesh(mesh, count, pArray);
	if (m_useFixedDirectionLight)
		m_IF->LightMesh_ApplyFixedDirectionLight(m_fixedLight_localSpaceDirection, m_fixedLight_color);
}


// UNWRITTEN: void TGMMesh::Update_Base(const TMatrix4& modelToWorld, float elapsed, float scale)
// {
//   int nCount;
//   int ii;
//   TVector center;
































// }

void TGMMesh::Update_BoundSphereOnly(const TMatrix4& modelToWorld, float scale)
{
	TVector center;
	float radius;
	m_IF->GetLocalSphereBounds(m_baseMesh, center, radius);
	m_boundSphere.m_currentCenter = modelToWorld * (center * scale);
	m_boundSphere.m_currentRadius = radius * scale;
}













// UNWRITTEN: /* static */ unsigned char TGMMesh::OccludeFromCollisions(TLightDescriptor* pDesc, const TVector& point, TArray<TGMMesh::TTraceEntry>& dTraceEntry)
// {
//   unsigned char performTrace;
//   TVector tracePointA;
//   TVector tracePointB;
//   TPlane ppl;
//   float dist;
//   TVector tLoc;
//   int i;
//   unsigned char moved;
//   TTraceEntry entry;
//   int lightCounter;













































// }

// UNWRITTEN: void TGMMesh::UpdateFaders(int nSrcLight, unsigned int* _dSrcLight, float rElapsed)
// {
//   int i;
//   float dScore[64];
//   TLightDescriptor* dSrcLight[64];
//   int i;
//   int iSrc;
//   int startIndex;
//   int droppedLights;
//   TLightDescriptor* pLight;
//   int j;
//   int j;
//   int i;
//   int i;
//   int j;
//   float tempScore;
//   TLightDescriptor* pLight;
//   int i;
//   int i;
//   int j;
//   int i;
//   int j;
//   TLightDescriptor* pThisLight;
//   unsigned char dynamicLightWaiting;
//   int i;
//   int i;
//   int j;
//   float tempScore;
//   TLightFader tempFader;
//   int nLightsToFadeOut;
//   int i;
//   TLightFader& fader;
//   TLightDescriptor* pThisLight;
//   int n;
//   int j;
//   int i;
//   int i;





































































































































































































































// }

void TGMMesh::ApplyFaders(bool fApply) // NONMATCHING: needs the vectorized TColor-to-TRGBA conversion (TRGBA::Set(const TColor&) in StdColor.h emits scalar code)
{
	for (int i = 0; i < m_nFader; i++)
	{
		TLightDescriptor* pDesc = m_dFaderVolatile[i];
		if (fApply)
		{
			m_dFader[i].color = pDesc->color;
			if (!pDesc->bMoveable)
				pDesc->color = pDesc->color * (m_dFader[i].percentage * m_dynamicLightIntensityFactor);
		}
		else
			pDesc->color = m_dFader[i].color;
	}
}

void TGMMesh::Light_Base(int nLights, unsigned int* pLights, float rElapsed)
{
	if (s_noFaders)
	{
		TLightDescriptor* pDesc[16];
		int nDesc = 0;
		for (int i = 0; i < nLights; i++)
		{
			if (pDesc[nDesc] = s_verifyLight(pLights[i]))
				nDesc++;
		}
		m_IF->LightMesh(m_baseMesh, nDesc, pDesc);
	}
	else
	{
		UpdateFaders(nLights, pLights, rElapsed);
		ApplyFaders(true);
		m_IF->LightMesh(m_baseMesh, m_nFader, m_dFaderVolatile);
		if (m_useFixedDirectionLight)
			m_IF->LightMesh_ApplyFixedDirectionLight(m_fixedLight_localSpaceDirection, m_fixedLight_color);
		ApplyFaders(false);
	}
}

void TGMMesh::Light_FromDesc(TLightingDesc* pDesc, float rElapsed, bool bRenderedLastFrame)
{
	unsigned int dHandle[16];
	int i;


	if (!bRenderedLastFrame)
		LightingFlush();



	for (i = 0; i < pDesc->m_nLights; i++)
		dHandle[i] = pDesc->m_pLights[i]->handle;

	Light_Base(pDesc->m_nLights, dHandle, rElapsed);




}

void TGMMesh::Render_Base(unsigned int flags, const TRGBA& ambient, bool applyTwoPassAlpha, float scale)
{

	if (ambient.a <= 0.01f)
		return;
	if (m_meshGlow)
	{
		TGORender::SetObjectGlowEnable(true); TGORender::SetObjectGlowState(true); TGORender::SetObjectGlowParams(m_meshGlowColor.r, m_meshGlowColor.g, m_meshGlowColor.b);
	}


	if (scale != 1.0f)
	{
		m_IF->Bone_SetScaleFactor(scale);
	}

	if (!(flags & 0x400000) && !m_IsHoloGraph) // 0x400000: render-pass flag
		RenderPass(flags, ambient, applyTwoPassAlpha);
	else
		RenderPassAdditive(flags, ambient);

	if (scale != 1.0f)
	{
		m_IF->Bone_SetScaleFactor(1.0f);
	}

	if (m_meshGlow)
	{
		TGORender::SetObjectGlowState(false);
	}

}



void TGMMesh::ChangeMesh(const TIDString& name) { m_IF->GetMesh(name, m_baseMesh); }














void TGMMesh::RenderPass(unsigned int flags, const TRGBA& ambient, bool applyTwoPassAlpha)
{
	m_IF->UpdateCapeMesh();
	unsigned char saveData[256];
	if (ambient.a == 1.0f)
		m_IF->Render(m_baseMesh, ambient, flags, 0);
	else
	{









		m_IF->Material_SaveAllDescriptor(-1, saveData, 256);





		if (applyTwoPassAlpha)
		{

			TMaterialSortManager::s_forceCategory = 11; // material category forced for the additive pass




			m_IF->Material_SetAllToDescriptor_ZClear(-1);
			m_IF->Render(m_baseMesh, TRGBA(1.0f, 1.0f, 1.0f, 1.0f), flags | 4, 0);



		}
		m_IF->Material_SetAllToDescriptor_Blendable(-1, false);
		m_IF->Render(m_baseMesh, ambient, flags | 4, 0);
		m_IF->Material_RestoreAllDescriptor(-1, saveData);


		TMaterialSortManager::s_forceCategory = -1;

	}
}


void TGMMesh::RenderPassAdditive(unsigned int flags, const TRGBA& ambient)
{
	unsigned char saveData[256];


	m_IF->Material_SaveAllDescriptor(-1, saveData, 256);




	m_IF->Material_SetAllToDescriptor_ZClear(-1);
	m_IF->Render(m_baseMesh, TRGBA(1.0f, 1.0f, 1.0f, 1.0f), flags | 4, 0); // 4: additive render flag



	m_IF->Material_SetAllToDescriptor(-1, R_MATERIAL_ADD_SINGLETEXTURE);
	m_IF->Render(m_baseMesh, ambient, flags | 4, &s_holoGraphColor); // 4: additive render flag
	m_IF->Material_RestoreAllDescriptor(-1, saveData);
}



void TGMMesh::GetLocalBounds(signed char mesh, TBoundBox& bbLocal) { m_IF->GetLocalBounds(mesh, bbLocal); }





void TGMMesh::ResetIntoNewLevel() { m_nFader = 0; }


TMeshPrecache TGMMesh::Precache(const TFileName& fileName, bool (*callback)(const TString&, TString&, const char*)) // NONMATCHING: the returned struct is copied through a stack temporary instead of being built in the return slot
{
	TMeshPrecache data;

	data.resource = IStandard->base.pIF->pRes->Lock(fileName, 4, 0); // 4: mesh resource type
	data.pInterface = data.resource ? IStandard->base.pIF->pEngine->MeshModel_Instance(data.resource, callback, false) : 0;
	return data;
}
void TGMMesh::Uncache(TMeshPrecache& data)
{
	if (data.pInterface)
	{
		delete data.pInterface;
		data.pInterface = 0;
	}
	if (data.resource)
	{
		IStandard->base.pIF->pRes->Unlock(data.resource);
		data.resource = 0;
	}
}






void TGMMesh::LightingFlush()
{
	m_nFader = 0;
	m_fFirstLightPass = 1;
}





void TGMMesh::SetHoloGraphColor(unsigned char r, unsigned char g, unsigned char b)
{
	s_holoGraphColor.r = r;
	s_holoGraphColor.g = g;

	s_holoGraphColor.b = b; }
















void TGMMesh::SetGlowParams(const TRGB& color)
{
	m_meshGlowColor = color;
}
