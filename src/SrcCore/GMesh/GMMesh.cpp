// Line table: EGlobalMeshRenderTypes.h, StdDynArray.hpp, StdDynArray.h, StdHashString.h
#include "GMMesh.h"
#include "EGlobalMeshRenderTypes.h"
#include "projectilemacro.h" // TMeshPrecache
#include "EGInterface.h" // TEInterface
#include "GameAPI.h" // TIF_EngineAPI
#include "GameAPIScene.h" // TEResInterface
#include "GO.h" // TGORender
#include "ps2_materialsort.h" // TMaterialSortManager
#include "MeshProperties.h" // TMeshProperties
#include "LightTypesDef.h"
#include "SceneMeshModelInstance.h"















inline void TGMMesh::LoadCaches(const char* filePath)
{
	m_pBoundInfo = g_boundInfoCache.Lock(filePath);
	m_pAttachmentInfo = g_attachmentInfoCache.Lock(filePath);
	int i;
	int nCapsuleInfoFiles = m_capsuleInfoFiles.Length();
	for (i = 0; i < nCapsuleInfoFiles; i++)
	{
		TMeshCapsuleInfo* pInfo = g_capsuleInfoCache.Lock(*m_capsuleInfoFiles[i]);
		if (pInfo)
			m_meshCapsuleInfoList.Add(pInfo);
	}
	m_capsuleInfoFiles.Reset();
}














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

TGMMesh::~TGMMesh()
{
	Unload();
}










void TGMMesh::TrashBones() { m_IF->MeshModel_TrashBones(); }





void TGMMesh::AllocateBones() { m_IF->MeshModel_AllocateBones(); }


bool TGMMesh::Load(const TGMMeshSpec& spec, bool, bool, bool)
{
	
	
	
	
	
	
	
	
	
	
	if (s_loadCallback)
		s_loadCallback(true);
	
	
	if (!m_resource)
	{
		TFileName resName;
		spec.GetResourceLockName(resName);
		
		
		
		unsigned int flags = 0; if (m_anySuitable) flags |= 2;
		if (m_nofailMessage) flags |= 4;
		m_resource = IStandard->base.pIF->pRes->Lock(resName, 4, flags);
		IStandard->base.pIF->pRes->QueryDidLockLowres();
	}

	bool alreadyLoaded = m_initialized;
	
	if (m_resource && !m_IF)
	{
		m_IF = IStandard->base.pIF->pEngine->MeshModel_Instance(m_resource, m_texnameCallback, m_IsSimpleMesh);
		
		m_initialized = true;
		
		if (spec.m_baseMeshName.m_CRC)
		{
			if (!m_IF->GetMesh(spec.m_baseMeshName, m_baseMesh))
			{
				
				
				
				m_IF->GetBaseMesh(m_baseMesh);
			}
		}
		else
			m_IF->GetBaseMesh(m_baseMesh);
		
		m_hAnim = m_IF->Bone_GetAnimHdl();
	}
	
	if (s_loadCallback)
		s_loadCallback(false);
	
	if (!m_resource)
		return false;
	
	TFileName fileName;
	if (m_ginFileOverride)
		fileName = TFileName(TString(m_ginFileOverride));
	else
		spec.GetResourceLockName(fileName);
	fileName.SetExt(".gin");
	
	if (!alreadyLoaded)
	{
		
		char filePath[256];
		StrCpy(filePath, fileName.GetFilePath(REMOVE_EXT));
		LoadCaches(filePath);
		InitProperties();
	}
	
	
	return true;
}
























void TGMMesh::InitProperties()
{
	int totalBounds;
	if (m_pBoundInfo)
	{
		totalBounds = m_pBoundInfo->m_boundingSpheres.Length() + m_pBoundInfo->m_boundingCylinders.Length() + m_pBoundInfo->m_boundingBoxes.Length() + m_pBoundInfo->m_boundingCapsules.Length();
		m_meshBounds.Clear();
		m_meshBounds.Reserve(totalBounds);
		for (int i = 0; i < m_pBoundInfo->m_boundingSpheres.Length(); i++)
			m_meshBounds.Add(&m_pBoundInfo->m_boundingSpheres[i]);
		for (int i = 0; i < m_pBoundInfo->m_boundingCylinders.Length(); i++)
			m_meshBounds.Add(&m_pBoundInfo->m_boundingCylinders[i]);
		for (int i = 0; i < m_pBoundInfo->m_boundingBoxes.Length(); i++)
			m_meshBounds.Add(&m_pBoundInfo->m_boundingBoxes[i]);
		for (int i = 0; i < m_pBoundInfo->m_boundingCapsules.Length(); i++)
			m_meshBounds.Add(&m_pBoundInfo->m_boundingCapsules[i]);
	}
	
	TMatrix4* base = &m_IF->Mesh_GetModel2World();
	
	
	if (m_pAttachmentInfo)
	{
		for (int j = 0; j < m_pAttachmentInfo->m_attachmentPoints.Length(); j++)
		{
			const TMeshAttachmentInfo::TAttachment& att = m_pAttachmentInfo->m_attachmentPoints[j];
			
			TMatrix4 offset = MMatrixFromQuat(att.m_rotation);
			offset.rl = att.m_translation;
			short bone;
			
			if (IStandard->base.pIF->pBoneAnim->Model_GetBone(m_hAnim, att.m_name, bone))
				base = &IStandard->base.pIF->pBoneAnim->Model_GetBoneMatrix(m_hAnim, bone);
			
			
			TGMAttachment* pAtt = new TGMAttachment(att.m_name, att.m_boneName, offset, base, false);
			pAtt->SetupBone(m_hAnim, att.m_boneName);
			m_dAttachment.Add(pAtt);
			
		}
	}
	
	
	int caps = 0;
	for (int i = 0; i < m_meshCapsuleInfoList.Length(); i++)
		caps += m_meshCapsuleInfoList[i]->m_capsules.Length();
	m_meshCapsules.Clear();
	m_meshCapsules.Reserve(caps);
	for (int i = 0; i < m_meshCapsuleInfoList.Length(); i++)
		for (int j = 0; j < m_meshCapsuleInfoList[i]->m_capsules.Length(); j++)
			m_meshCapsules.Add(&m_meshCapsuleInfoList[i]->m_capsules[j]);
	
}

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
bool TGMMesh::Unload()
{
	delete m_pProperties;
	ClearAndDelete(m_dAttachment);

	if (m_pBoundInfo)
		IStandard->base.pIF->pRes->Unlock(m_pBoundInfo);

	if (m_pAttachmentInfo)
		IStandard->base.pIF->pRes->Unlock(m_pAttachmentInfo);

	int i;
	int n;










	for (i = 0; i < m_meshCapsuleInfoList.Length(); i++)
	{
		if (IStandard->base.pIF->pRes->QueryIsResourceAddress(m_meshCapsuleInfoList[i]))
			IStandard->base.pIF->pRes->Unlock(m_meshCapsuleInfoList[i]);
	}

	if (m_IF)
	{
		IStandard->base.pIF->pEngine->MeshModel_DeleteInstance(m_IF);
		m_IF = 0;



		IStandard->base.pIF->pRes->Unlock(m_resource);
		m_resource = 0;
	}

	for (n = 0; n < m_dAttachment.Length(); n++)
		delete m_dAttachment[n];
	m_dAttachment.Clear();

	return true;
}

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


void TGMMesh::Update_Base(const TMatrix4& modelToWorld, float elapsed, float scale) // NONMATCHING: shared ps2StdMathVector.h inline asm blocks need volatile (bytes match under a local volatile copy)
{
	int nCount;
	if (modelToWorld.rl == m_IF->Mesh_GetModel2World().rl) { (void)0; } // RULE-EXCEPTION: R17, empty if keeps the comparison on recorded line 472
	int ii;
	TVector center;



	if (m_scaleCache != scale)
	{

		nCount = m_dAttachment.Length();
		for (ii = 0; ii < nCount; ii++)
		{
			if (m_dAttachment[ii]) m_dAttachment[ii]->m_fScale = scale;
		}
	}

	if (scale != 1.0f)
		m_IF->Bone_SetScaleFactor(scale);

	m_IF->Update(modelToWorld, elapsed);

	if (scale != 1.0f)
		m_IF->Bone_SetScaleFactor(1.0f);


	m_IF->Mesh_GetCurrentBoundSphere(center, m_boundSphere.m_currentRadius, m_baseMesh);
	m_boundSphere.m_currentCenter = center;
	if (scale != 1.0f)
	{
		m_boundSphere.m_currentCenter = modelToWorld.rl + (m_boundSphere.m_currentCenter - modelToWorld.rl) * scale;
		m_boundSphere.m_currentRadius *= scale;
	}


}

void TGMMesh::Update_BoundSphereOnly(const TMatrix4& modelToWorld, float scale)
{
	TVector center;
	float radius;
	m_IF->GetLocalSphereBounds(m_baseMesh, center, radius);
	m_boundSphere.m_currentCenter = modelToWorld * (center * scale);
	m_boundSphere.m_currentRadius = radius * scale;
}













unsigned char TGMMesh::OccludeFromCollisions(TLightDescriptor* pDesc, const TVector& point, TArray<TTraceEntry>& dTraceEntry) // NONMATCHING: shared ps2StdMathVector.h inline asm blocks need volatile (bytes match under a local volatile copy)
{
	bool performTrace = false;
	TVector tracePointA;
	TVector tracePointB;
	
	if (pDesc->type == LIGHT_PARALLEL)
	{
		TPlane ppl;
		ppl.n = pDesc->direction; ppl.d = Dot(pDesc->direction, pDesc->location);
		
		float dist = MAbs(ppl * point);
		dist = (dist <= 1000.0f) ? dist : 1000.0f;
		
		TVector tLoc = point - pDesc->direction * dist;
		
		performTrace = true;
		tracePointA = point;
		
		tracePointB = tLoc; }
	else if (pDesc->stdFlags & 0x400)
	{
		performTrace = true;
		tracePointA = point;
		tracePointB = pDesc->location;
	}
	
	if (!performTrace)
		return false;
	
	for (int i = 0; i < dTraceEntry.Length(); i++)
	{
		if (dTraceEntry[i].m_pDesc == pDesc)
		{
			bool moved = (point - dTraceEntry[i].m_positionAtLastTrace).LengthSquared() > 1600.0f;
			if (moved && dTraceEntry[i].m_timeSinceTraced >= s_collisionTraceDelay)
			{
				dTraceEntry[i].m_status = s_collisionTrace(tracePointA, tracePointB);
				dTraceEntry[i].m_timeSinceTraced = 0.0f;
				dTraceEntry[i].m_positionAtLastTrace = point;
			}
			return dTraceEntry[i].m_status;
		}
	}
	TTraceEntry entry;
	
	entry.m_pDesc = pDesc;
	entry.m_status = s_collisionTrace(tracePointA, tracePointB);
	
	
	
	static int lightCounter = -1;
	lightCounter = (lightCounter + 1) % 32;
	entry.m_timeSinceTraced = (lightCounter / 64.0f) * s_collisionTraceDelay;
	entry.m_positionAtLastTrace = point;
	dTraceEntry.Add(entry);
	return entry.m_status;
}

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
