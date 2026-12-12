// Line table: SceneMeshModelInstance.h, ESMModelStaticInst.h, StdDynArray.hpp
#include "GameAPIImplement.h"
#include "EngineMain.h"
#include "GameAPIMesh.h"
#include "SceneMeshModelInstance.h"
#include "GameAPIRender.h"
#include "StdTrivialMesh.h"
void RenderFlags_Set(unsigned int flags);
void RenderFlags_Restore(unsigned int flags);




























void TIF_EngineAPI_Implement::MeshModel_TrivialComputeLightSet(TRGBA& ambient, TRLight* dDst, short& nLight, TLightDescriptor** dLightsList, const TVector& centroid)
{
	TMeshModelFullInstance::LightMeshComputation(centroid, ambient, nLight, dDst, nLight, dLightsList);
}



bool TIF_EngineAPI_Implement::MeshModel_TrivialRender(TMeshModelInterface* renderable, const TTrivialMeshRenderList& renderList, bool wireframe, int meshIndex) // NONMATCHING: final add-mode branch schedules return value in delay slot
{

	unsigned int flags;
	if (!renderList.m_nMatrix)
		return true;

	TMeshModelInstance* pModelInstance = static_cast<TMeshModelInstance*>(renderable->m_pEngineInstance);
	flags = 0;







	if (renderList.m_nMatrix == 1 && renderList.m_dClip && !renderList.m_dClip[0])

	{
		flags = 0x8000;
	}

	if (wireframe)
	{

		gI->GetRender()->State_PushVar(RENDER_WIREFRAME);
		gI->GetRender()->State_SetVar(RENDER_WIREFRAME, 1);
		pModelInstance->RenderTrivialMesh(meshIndex, m4Identity, *renderList.m_dAmbient, flags | 1, &renderList, Context_DebugRenderUnloadedMesh);
		gI->GetRender()->State_PopVar(RENDER_WIREFRAME);
		return true;
	}
	else
	{
		unsigned char pSaveData[256];
		if (renderList.m_bAddMode)
		{
			renderable->Material_SaveAllDescriptor(-1, pSaveData, sizeof(pSaveData));
			renderable->Material_SetAllToDescriptor(-1, EMaterialType(2));

			gI->GetRender()->State_PushVar(RENDER_DEPTH_WRITE);
			gI->GetRender()->State_SetVar(RENDER_DEPTH_WRITE, 1);
		}

		gI->GetRender()->State_PushVar(ERenderVariable(6));
		gI->GetRender()->State_SetVar(ERenderVariable(6), 2);

		pModelInstance->RenderTrivialMesh(meshIndex, m4Identity, *renderList.m_dAmbient, flags, &renderList, Context_DebugRenderUnloadedMesh);

		gI->GetRender()->State_PopVar(ERenderVariable(6));

		if (renderList.m_bAddMode)
		{
			gI->GetRender()->State_PopVar(RENDER_DEPTH_WRITE);
			renderable->Material_RestoreAllDescriptor(-1, pSaveData);
		}



	}


	return true;
}

TFileName TMeshModelImplementation::GetFilename()
{

	return TFileName(GetInstance()->pTemplate->Name());

}

const char* TMeshModelImplementation::GetMeshFileNameFromIndex(signed char&)
{
	TMeshModelInstance* pModelInstance = GetInstance();
	if (pModelInstance)
		return pModelInstance->pTemplate->Name();

	return 0;
}

TIDString TMeshModelImplementation::GetMeshNameFromIndex(signed char& meshIndex)
{
	TMeshModelInstance* pModelInstance = GetInstance();
	if (pModelInstance)
		return pModelInstance->pTemplate->m_basis.Mesh_Name(meshIndex);

	return TIDString();
}

void TMeshModelImplementation::MeshModel_AllocateBones()
{
	TMeshAnimModelInstance* pMeshModelInstance = static_cast<TMeshAnimModelInstance*>(GetInstance());
	pMeshModelInstance->AllocateBones();




	static_cast<TSceneBoneAnimImp*>(gI->pBoneAnim)->UpdateModel((unsigned int)this, pMeshModelInstance->pTemplate, pMeshModelInstance);
}

void TMeshModelImplementation::MeshModel_TrashBones()
{
	TMeshAnimModelInstance* pMeshModelInstance = static_cast<TMeshAnimModelInstance*>(GetInstance());
	pMeshModelInstance->TrashBones();




	static_cast<TSceneBoneAnimImp*>(gI->pBoneAnim)->UpdateModel((unsigned int)this, pMeshModelInstance->pTemplate, pMeshModelInstance);
}


bool TMeshModelImplementation::MeshModel_BonesAllocated() const
{
	return static_cast<TMeshAnimModelInstance*>(GetInstance())->bones != 0;
}

TMeshModelInterface* TIF_EngineAPI_Implement::MeshModel_Instance(void* resource, bool (*modifyCallback)(const TString&, TString&, const char*), bool IsSimpleMesh)
{





	TMeshModel* pModel = static_cast<TMeshModel*>(resource);

	TMeshModelImplementation* pInterface = new TMeshModelImplementation;

	TMeshModelInstance* pMeshModelInstance = pModel->CreateRenderableData((unsigned int)pInterface, IsSimpleMesh);

	pInterface->m_pEngineInstance = pMeshModelInstance;

	pMeshModelInstance->TexturesConstruct(modifyCallback, 0, 0, 0);





	return pInterface;
}


bool TIF_EngineAPI_Implement::MeshModel_DeleteInstance(TMeshModelInterface* pInterface)
{
	TMeshModelInstance* pInstance = static_cast<TMeshModelInstance*>(pInterface->m_pEngineInstance);

	static_cast<TSceneBoneAnimImp*>(gI->pBoneAnim)->RemoveModel((unsigned int)pInterface);
	delete pInterface;
	delete pInstance;
	return true;
}






































void TIF_EngineAPI_Implement::MeshModel_Timers(TArray<TMeshTimeInfo>*, bool) {}










TMeshModelImplementation::~TMeshModelImplementation()
{
}


bool TMeshModelImplementation::GetStats(signed char mesh, TCMeshStats& stats)
{

	GetInstance()->GetStats(mesh, stats);
	return true;
}



bool TMeshModelImplementation::Lightmapped() { return false; }




bool TMeshModelImplementation::SetStaticLightingHandle(signed char, int handle)
{
	TMeshModelInstance* pModelInstance = GetInstance();
	if (pModelInstance->pTemplate->UsesBones())
		return false;

	if (!pModelInstance->IsTypeOf(TMeshModelInstance::GetRTTI()))
		return false;



	static_cast<TMeshModelFullInstance*>(pModelInstance)->m_boundLightingHandle = handle;
	return true;
}

bool TMeshModelImplementation::BindToStaticLighting(signed char, int handle, TColor& ambient)
{
	TMeshModelInstance* pModelInstance = GetInstance();
	if (TPlatformRenderData::BindMeshLight(handle, pModelInstance->pTemplate->QueryMesh(0), 0, ambient))
	{

		static_cast<TMeshModelFullInstance*>(pModelInstance)->m_boundLightingHandle = handle;
		return true;
	}
	return false;
}

bool TMeshModelImplementation::HasValidAlphaChannel()
{
	return GetInstance()->pTemplate->m_basis.m_hasAlphaChannel;
}

bool TMeshModelImplementation::HasAlphaDescriptors()
{
	return GetInstance()->pTemplate->m_basis.m_hasAlphaDescriptors;
}

bool TMeshModelImplementation::QueryMatrix(TMatrix4& output, unsigned int whichMatrix) // NONMATCHING: needs inline VU0 Identity in StdMathMatrix.h
{
	TMeshModelInstance* pModelInstance = GetInstance();


	if (whichMatrix == 0)
	{
		if (pModelInstance->pTemplate->m_basis.m_modelTransformIsIdentity)
			output.Identity();
		else
			output = *pModelInstance->pTemplate->m_basis.m_pModelTransform;
		return true;
	}

	return false;
}
bool TMeshModelImplementation::GetRandomEmission(signed char mesh, bool weightByArea, TVector& vWorldSpacePosition, TVector& vWorldSpaceNormal)
{
	TMeshModelInstance* pModelInstance = GetInstance();
	TMeshModelFullInstance* pMeshModelFullInstance = static_cast<TMeshModelFullInstance*>(pModelInstance);



	TMMesh* pMesh = pModelInstance->pTemplate->QueryMesh(mesh);
	TVector vModelSpacePosition;
	TVector vModelSpaceNormal;
	unsigned int idBone1, idBone2;
	unsigned int numWeights;
	float weight1, weight2;



	if (!pMesh->GetRandomEmission(weightByArea, vModelSpacePosition, vModelSpaceNormal, numWeights, idBone1, idBone2, weight1, weight2))
		return false;


	if (pMesh->m_pModel->bUseRigidVertexLists)
	{
		TMatrix4& model2world = pMeshModelFullInstance->m_model2World;
		Matrix4Transform(&vWorldSpacePosition, &model2world, &vModelSpacePosition);
		Matrix3Transform(&vWorldSpaceNormal, reinterpret_cast<TMatrix3*>(&model2world), &vModelSpaceNormal);
		return true;
	}

	TMeshAnimModelInstance* pAnim = rtti_cast<TMeshAnimModelInstance>(pModelInstance);



	TMatrix4& model2world = pAnim->m_dTransformRender[idBone1];

	Matrix4Transform(&vWorldSpacePosition, &model2world, &vModelSpacePosition);
	Matrix3Transform(&vWorldSpaceNormal, reinterpret_cast<TMatrix3*>(&model2world), &vModelSpaceNormal);


	return true;
}


bool TMeshModelImplementation::IsSkinned(signed char)
{
	return GetInstance()->pTemplate->UsesBones();
}
bool TMeshModelImplementation::CanMeshEmitParticles(signed char index)
{


	return GetInstance()->pTemplate->QueryMesh(index)->bParticleChannel;
}
bool TMeshModelImplementation::GetEntries(TArray<TCMeshEntry>& dListOut)
{
	TMeshModelInstance* pModelInstance = GetInstance();

	for (int i = 0; i < pModelInstance->pTemplate->m_basis.m_nMesh; ++i)
	{
		TCMeshEntry value;
		value.meshIndex = i;
		value.name = pModelInstance->pTemplate->m_basis.Mesh_Name(i);
		dListOut.Add(value);
	}

	return true;
}


bool TMeshModelImplementation::GetLocalBounds(signed char aMesh, TBoundBox& bbLocal)
{
	return GetInstance()->pTemplate->QueryLocalBoundingBox(aMesh, bbLocal);
}


bool TMeshModelImplementation::GetLocalSphereBounds(signed char aMesh, TVector& center, float& radius)
{
	return GetInstance()->pTemplate->QueryLocalBoundingSphere(aMesh, center, radius);
}

bool TMeshModelImplementation::GetRelativeTranslation(signed char idx, TMatrix4& local)
{

	TEMMeshInst* pMeshes = GetInstance()->m_pMeshes;
	if (!pMeshes)
		return false;


	TMMesh* pDef = pMeshes[idx].Template();
	local = pDef->m_pModel->m_tmInstancedMesh;
	return true;
}


int TMeshModelImplementation::Material_GetNumMaterials(signed char mesh)
{
	return GetInstance()->pTemplate->m_basis.Mesh_MatCount(mesh);
}

TMaterial* TMeshModelImplementation::Material_GetMaterial(signed char mesh, short material)
{

	TEMMeshInst* pMeshes = GetInstance()->m_pMeshes;
	if (!pMeshes)
		return 0;

	TEMMeshInst* pInst = &pMeshes[mesh];
	TMMesh* pDef = pInst->Template();
	if (pDef->m_dMaterial.Length())
	{

		return pInst->IsThereACustomizedMaterial(material) ? pInst->GetCustomizedMaterial(material) : &pDef->m_dMaterial[material];
	}



	return 0;
}

TMaterial* TMeshModelImplementation::Material_GetCustomizedMaterial(signed char mesh, short material)
{

	if (TEMMeshInst* pMeshes = GetInstance()->m_pMeshes)

		return pMeshes[mesh].GetCustomizedMaterial(material);

	return 0;

}

EMaterialType TMeshModelImplementation::Material_GetDescriptor(signed char mesh, short material)
{

	TEMMeshInst* pMeshes = GetInstance()->m_pMeshes;
	if (!pMeshes)
		return (EMaterialType)-1;




	TMMesh* pMesh = pMeshes[mesh].Template();

	return pMesh->m_dMaterial.Length() ? pMesh->m_materialManager.m_dDescriptor[pMesh->m_dMaterial[material].m_renderLayer.m_indexDescriptor].m_type : (EMaterialType)-1;


}


bool TMeshModelImplementation::Material_ContainsDistortionDescriptor(signed char mesh)
{
	return GetInstance()->pTemplate->m_basis.Mesh_Distortion(mesh);
}

bool TMeshModelImplementation::Material_SetDescriptor(signed char mesh, short material, EMaterialType type)
{

	TEMMeshInst* pMeshes = GetInstance()->m_pMeshes;
	if (!pMeshes)
		return false;


	TIF_EngineAPI_Implement* pEngine = static_cast<TIF_EngineAPI_Implement*>(gI->pEngine);

	TMaterial* pMaterial = pMeshes[mesh].GetCustomizedMaterial(material);
	pMaterial->m_renderLayer.m_descriptor = pEngine->m_materialHandle[type];
	return true;
}
bool TMeshModelImplementation::Material_SetDescriptor_Default(signed char mesh, short material)
{

	TEMMeshInst* pMeshes = GetInstance()->m_pMeshes;
	if (!pMeshes)
		return false;

	TEMMeshInst* pInst = &pMeshes[mesh];

	TMMesh* pMesh = pInst->Template();
	TMaterial* pMaterial = pInst->GetCustomizedMaterial(material);
	pMaterial->m_renderLayer.m_descriptor = pMesh->m_dMaterial[material].m_renderLayer.m_descriptor;
	return true;
}
bool TMeshModelImplementation::Material_SetTexture(signed char mesh, short material, void* newTexture)
{

	TEMMeshInst* pMeshes = GetInstance()->m_pMeshes;
	if (!pMeshes)
		return false;




	TMaterial* pMaterial = pMeshes[mesh].GetCustomizedMaterial(material);
	pMaterial->m_renderLayer.m_dLayer[0].m_texture = static_cast<TETexture*>(newTexture)->mipmap;
	return true;
}
bool TMeshModelImplementation::Material_SetTexture_Default(signed char mesh, short material)
{

	TEMMeshInst* pMeshes = GetInstance()->m_pMeshes;
	if (!pMeshes)
		return false;

	TEMMeshInst* pInst = &pMeshes[mesh];

	TMMesh* pMesh = pInst->Template();
	TMaterial* pMaterial = pInst->GetCustomizedMaterial(material);
	pMaterial->m_renderLayer.m_dLayer[0].m_texture = pMesh->m_dMaterial[material].m_renderLayer.m_dLayer[0].m_texture;
	return true;
}
bool TMeshModelImplementation::Material_SetAllToDescriptor(signed char mesh, EMaterialType type)
{
	TIF_EngineAPI_Implement* pEngine = static_cast<TIF_EngineAPI_Implement*>(gI->pEngine);

	TMeshModelInstance* pModelInstance = GetInstance();
	if (!pModelInstance->pTemplate->Loaded())
		return false;

	if (mesh == -1)
	{
		TEMMeshInst* pInstList = pModelInstance->m_pMeshes;
		if (!pInstList)
			return false;

		int nInst = pModelInstance->m_nMeshes;

		for (int m = 0; m < nInst; ++m)
		{
			if (pModelInstance->pTemplate->QueryMesh(m)->bShadowMesh)
				continue;
			for (int i = 0; i < pModelInstance->pTemplate->QueryMesh(m)->m_dMaterial.Length(); ++i)
			{
				TMaterial* pMaterial = pInstList[m].GetCustomizedMaterial(i);
				pMaterial->m_renderLayer.m_descriptor = pEngine->m_materialHandle[type];
			}

		}
	}
	else
	{
		TEMMeshInst* pInstList = pModelInstance->m_pMeshes;
		if (!pInstList)
			return false;

		TEMMeshInst* pInst = &pInstList[mesh];
		TMMesh* pMesh = pInst->Template();
		for (int i = 0; i < pMesh->m_dMaterial.Length(); ++i)
		{
			TMaterial* pMaterial = pInst->GetCustomizedMaterial(i);
			pMaterial->m_renderLayer.m_descriptor = pEngine->m_materialHandle[type];
		}
	}
	return true;
}
bool TMeshModelImplementation::Material_SetAllToDescriptor_ZClear(signed char mesh)
{
	TIF_EngineAPI_Implement* pEngine = static_cast<TIF_EngineAPI_Implement*>(gI->pEngine);

	TMeshModelInstance* pModelInstance = GetInstance();
	if (!pModelInstance->pTemplate->Loaded())
		return false;

	if (mesh == -1)
	{
		TEMMeshInst* pInstList = pModelInstance->m_pMeshes;
		if (!pInstList)
			return false;

		int nInst = pModelInstance->m_nMeshes;

		for (int m = 0; m < nInst; ++m)
		{
			TMMesh* pMesh = pModelInstance->pTemplate->QueryMesh(m);

			if (pMesh->bShadowMesh)
				continue;
			for (int i = 0; i < pMesh->m_dMaterial.Length(); ++i)
			{
				TMaterial* pMaterial = pInstList[m].GetCustomizedMaterial(i);



				pMaterial->m_renderLayer.m_descriptor = pEngine->m_materialHandleZClear[pMesh->m_materialManager.m_dDescriptor[pMesh->m_dMaterial[i].m_renderLayer.m_indexDescriptor].m_type];
			}

		}
	}
	else
	{
		TEMMeshInst* pInstList = pModelInstance->m_pMeshes;
		if (!pInstList)
			return false;

		TEMMeshInst* pInst = &pInstList[mesh];
		TMMesh* pMesh = pInst->Template();
		for (int i = 0; i < pMesh->m_dMaterial.Length(); ++i)
		{
			TMaterial* pMaterial = pInst->GetCustomizedMaterial(i);



			pMaterial->m_renderLayer.m_descriptor = pEngine->m_materialHandleZClear[pMesh->m_materialManager.m_dDescriptor[pMesh->m_dMaterial[i].m_renderLayer.m_indexDescriptor].m_type];
		}
	}
	return true;
}
bool TMeshModelImplementation::Material_SetAllToDescriptor_Blendable(signed char mesh, bool modifyTemplate)
{
	TIF_EngineAPI_Implement* pEngine = static_cast<TIF_EngineAPI_Implement*>(gI->pEngine);

	TMeshModelInstance* pModelInstance = GetInstance();
	if (!pModelInstance->pTemplate->Loaded())
		return false;

	if (mesh == -1)
	{
		TEMMeshInst* pInstList = pModelInstance->m_pMeshes;
		if (!pInstList)
			return false;

		int nInst = pModelInstance->m_nMeshes;

		for (int m = 0; m < nInst; ++m)
		{
			if (pModelInstance->pTemplate->QueryMesh(m)->bShadowMesh)
				continue;
			TMMesh* pMesh = pInstList[m].Template();
			for (int i = 0; i < pMesh->m_dMaterial.Length(); ++i)
			{
				TMaterial* pMaterial = modifyTemplate ? &pMesh->m_dMaterial[i] : pInstList[m].GetCustomizedMaterial(i);




				pMaterial->m_renderLayer.m_descriptor = pEngine->m_materialHandleBlendable[pMesh->m_materialManager.m_dDescriptor[pMesh->m_dMaterial[i].m_renderLayer.m_indexDescriptor].m_type];
			}

		}
	}
	else
	{
		TEMMeshInst* pInstList = pModelInstance->m_pMeshes;
		if (!pInstList)
			return false;
		TEMMeshInst* pInst = &pInstList[mesh];
		TMMesh* pMesh = pInst->Template();
		for (int i = 0; i < pMesh->m_dMaterial.Length(); ++i)
		{
			TMaterial* pMaterial = modifyTemplate ? &pMesh->m_dMaterial[i] : pInst->GetCustomizedMaterial(i);




			pMaterial->m_renderLayer.m_descriptor = pEngine->m_materialHandleBlendable[pMesh->m_materialManager.m_dDescriptor[pMesh->m_dMaterial[i].m_renderLayer.m_indexDescriptor].m_type];
		}
	}
	return true;
}
bool TMeshModelImplementation::Material_SetAllToDescriptor_Default(signed char mesh)
{
	TMeshModelInstance* pModelInstance = GetInstance();
	if (!pModelInstance->pTemplate->Loaded())
		return false;
	if (mesh == -1)
	{
		TEMMeshInst* pInstList = pModelInstance->m_pMeshes;
		if (!pInstList)
			return false;

		int nInst = pModelInstance->m_nMeshes;

		for (int m = 0; m < nInst; ++m)
		{
			if (pInstList[m].Template()->bShadowMesh)
				continue;
			TMMesh* pMesh = pInstList[m].Template();
			for (int i = 0; i < pMesh->m_dMaterial.Length(); ++i)
			{
				TMaterial* pMaterial = pInstList[m].GetCustomizedMaterial(i);
				pMaterial->m_renderLayer.m_descriptor = pMesh->m_dMaterial[i].m_renderLayer.m_descriptor;
			}

		}
	}
	else
	{
		TEMMeshInst* pInstList = pModelInstance->m_pMeshes;
		if (!pInstList)
			return false;

		TEMMeshInst* pInst = &pInstList[mesh];
		TMMesh* pMesh = pInst->Template();
		for (int i = 0; i < pMesh->m_dMaterial.Length(); ++i)
		{
			TMaterial* pMaterial = pInst->GetCustomizedMaterial(i);
			pMaterial->m_renderLayer.m_descriptor = pMesh->m_dMaterial[i].m_renderLayer.m_descriptor;
		}
	}
	return true;
}
bool TMeshModelImplementation::Material_SaveAllDescriptor(signed char mesh, void* pOutput, int)
{
	TMeshModelInstance* pModelInstance = GetInstance();
	if (!pModelInstance->pTemplate->Loaded())
		return false;
	unsigned int* pDst = static_cast<unsigned int*>(pOutput);

	if (mesh == -1)
	{
		TEMMeshInst* pInstList = pModelInstance->m_pMeshes;
		if (!pInstList)
			return false;

		int nInst = pModelInstance->m_nMeshes;


		for (int m = 0; m < nInst; ++m)
		{
			if (pInstList[m].Template()->bShadowMesh)
				continue;
			TEMMeshInst* pInst = &pInstList[m];
			TMMesh* pMesh = pInst->Template();


			for (int i = 0; i < pMesh->m_dMaterial.Length(); ++i)
			{
				TMaterial* pMaterial = pInst->GetCustomizedMaterial(i);
				*pDst++ = (unsigned int)pMaterial->m_renderLayer.m_descriptor;
			}

		}
	}
	else
	{
		TEMMeshInst* pInstList = pModelInstance->m_pMeshes;
		if (!pInstList)
			return false;
		TEMMeshInst* pInst = &pInstList[mesh];
		TMMesh* pMesh = pInst->Template();

		for (int i = 0; i < pMesh->m_dMaterial.Length(); ++i)
		{
			TMaterial* pMaterial = pInst->GetCustomizedMaterial(i);
			*pDst++ = (unsigned int)pMaterial->m_renderLayer.m_descriptor;
		}
	}
	return true;
}
bool TMeshModelImplementation::Material_RestoreAllDescriptor(signed char mesh, void* pOutput)
{
	TMeshModelInstance* pModelInstance = GetInstance();
	if (!pModelInstance->pTemplate->Loaded())
		return false;
	unsigned int* pSrc = static_cast<unsigned int*>(pOutput);

	if (mesh == -1)
	{
		TEMMeshInst* pInstList = pModelInstance->m_pMeshes;
		if (!pInstList)
			return false;

		int nInst = pModelInstance->m_nMeshes;


		for (int m = 0; m < nInst; ++m)
		{
			TEMMeshInst* pInst = &pInstList[m];
			TMMesh* pMesh = pInst->Template();
			if (pMesh->bShadowMesh)
				continue;
			for (int i = 0; i < pMesh->m_dMaterial.Length(); ++i)
			{
				TMaterial* pMaterial = pInst->GetCustomizedMaterial(i);
				pMaterial->m_renderLayer.m_descriptor = (void*)*pSrc++;
			}

		}
	}
	else
	{
		TEMMeshInst* pInstList = pModelInstance->m_pMeshes;
		if (!pInstList)
			return false;
		TEMMeshInst* pInst = &pInstList[mesh];
		TMMesh* pMesh = pInst->Template();
		for (int i = 0; i < pMesh->m_dMaterial.Length(); ++i)
		{
			TMaterial* pMaterial = pInst->GetCustomizedMaterial(i);
			pMaterial->m_renderLayer.m_descriptor = (void*)*pSrc++;
		}
	}
	return true;
}





bool TMeshModelImplementation::MaterialSetVis(const char* materialName, bool vis) { return GetInstance()->Material_SetVis(materialName, vis); }





bool TMeshModelImplementation::GetBaseMesh(signed char& meshOut)
{
	meshOut = GetInstance()->m_baseMesh;
	return true;
}

bool TMeshModelImplementation::GetRenderableMeshes(signed char base, TArray<signed char>& dOut) // NONMATCHING: needs signed char storage sharing with char in StdDynArray.hpp
{
	TMeshModelInstance* pModelInstance = GetInstance();
	TEMMeshInst* pInstList = pModelInstance->m_pMeshes;
	if (!pInstList)
		return false;

	int nInst = pModelInstance->m_nMeshes;

	dOut.Clear();

	for (TEMMeshInst* pScan = &pInstList[base]; pScan; pScan = pScan->GetLinkRenderNext())
	{
		for (int i = 0; i < nInst; ++i)
		{
			if (&pInstList[i] == pScan)
			{
				dOut.Add(i);
				break;
			}
		}

	}
	for (int i = 0; i < nInst; ++i)
	{
		if (pModelInstance->pTemplate->m_basis.Mesh_IsShadow(i))
		{
			dOut.Add(i);
			break;
		}
	}
	return true;
}

bool TMeshModelImplementation::GetShadowMesh(signed char& meshOut)
{
	TMeshModelInstance* pModelInstance = GetInstance();

	int n = pModelInstance->QueryNumberOfMeshTemplate();

	for (int i = 0; i < n; ++i)
		if (pModelInstance->pTemplate->m_basis.Mesh_IsShadow(i))
		{
			meshOut = i;
			return true;
		}
	return false;
}



























bool TMeshModelImplementation::GetEmitterMesh(signed char& meshOut)
{
	meshOut = 0;
	return true;
}

bool TMeshModelImplementation::GetMesh(const TIDString& name, signed char& meshOut) // NONMATCHING: extra line row for ID comparison, needs inline TIDString equality
{
	TMeshModelInstance* pModelInstance = GetInstance();

	int n = pModelInstance->QueryNumberOfMeshTemplate();
	for (int i = 0; i < n; ++i)
	{
		const TIDString meshName = pModelInstance->pTemplate->m_basis.Mesh_Name(i);
		if (meshName.m_CRC == name.m_CRC) {
			meshOut = i;
			return true;
		}
	}
	return false;
}

bool TMeshModelImplementation::Update(const TMatrix4& model2World, float elapsed)
{

	GetInstance()->UpdateMesh(model2World, elapsed);


	return true;
}





void TMeshModelImplementation::UpdateCapeMesh() { GetInstance()->UpdateCapeMesh(); }


bool TMeshModelImplementation::LightMesh(signed char mesh, int nLights, TLightDescriptor** pLights)
{

	GetInstance()->LightMesh(mesh, nLights, pLights);
	return true;
}

TRLight* TMeshModelImplementation::QueryRenderLighting(int& nLight, TRGBA& ambient)
{
	TMeshModelFullInstance* pModelInstance = rtti_cast<TMeshModelFullInstance>(GetInstance());

	nLight = pModelInstance->m_nLights;
	ambient = pModelInstance->m_lightAmbient;
	return pModelInstance->m_dLights;
}

bool TMeshModelImplementation::LightMesh_ApplyFixedDirectionLight(const TVector& direction, const TRGB&) // NONMATCHING: needs VU0 normalization and light color arithmetic
{
	TMeshModelFullInstance* pModelInstance = rtti_cast<TMeshModelFullInstance>(GetInstance());
	if (!pModelInstance || !pModelInstance->m_nLights)
		return false;
	if (pModelInstance->m_nLights != 4)
		++pModelInstance->m_nLights;

	TMatrix4& matrix = pModelInstance->m_model2World;
	TVector localDirection;
	Matrix3Transform(&localDirection, reinterpret_cast<TMatrix3*>(&matrix), &direction);
	localDirection.Normalize();
	TLightColor applyColor = { 0, 0, 0 };
	for (int i = 0; i < pModelInstance->m_nLights - 1; ++i)
		applyColor += pModelInstance->m_dLights[i].color;

	applyColor *= 1.0f / (pModelInstance->m_nLights - 1);

	int idx = pModelInstance->m_nLights - 1;
	TLightDir dir = { short(32767.5f * localDirection.x), short(32767.5f * localDirection.y), short(32767.5f * localDirection.z) };
	pModelInstance->m_dLights[idx].direction = dir;
	pModelInstance->m_dLights[idx].color = applyColor;
	return true;
}



bool TMeshModelImplementation::StreamLoaded()
{
	return GetInstance()->pTemplate->Loaded();
}

bool TMeshModelImplementation::Render(signed char mesh, const TRGBA& ambient, unsigned int flags, TColor* _overWriteColor) // NONMATCHING: needs PS2 packed color conversion and light setters
{
	TIF_EngineAPI_Implement* pIF = static_cast<TIF_EngineAPI_Implement*>(gI->pEngine);
	TMeshModelFullInstance* pModelInstance = static_cast<TMeshModelFullInstance*>(GetInstance());

	bool rendered;





	RenderFlags_Set(flags);



	if ((flags & 0x400000) && _overWriteColor)
	{




		int nLights = pModelInstance->m_nLights;
		TRGBA amb = pModelInstance->m_lightAmbient;
		TRLight dLights[4];
		for (unsigned int i = 0; i < 4; ++i)
		{
			dLights[i] = pModelInstance->m_dLights[i];
		}

		pModelInstance->m_nLights = 2;

		if (_overWriteColor)
		{
			TRGBA color(*_overWriteColor);

			pModelInstance->m_lightAmbient.Set(amb.a, 0.8f * color.r, 0.8f * color.g, 0.8f * color.b);

			pModelInstance->m_dLights[0].SetColor(color);
			pModelInstance->m_dLights[0].SetDirection(TVector(0, -1, 0));

			pModelInstance->m_dLights[1].SetColor(color);
			pModelInstance->m_dLights[1].SetDirection(TVector(0.707f, -0.707f, 0));
		}





		rendered = pModelInstance->RenderMesh(mesh, pIF->cameraMatrix.forward, TRGBA(ambient.a, 0, 0, 0), flags, TIF_EngineAPI_Implement::Context_DebugRenderUnloadedMesh);


		pModelInstance->m_nLights = nLights;
		pModelInstance->m_lightAmbient = amb;

		for (unsigned int i = 0; i < 4; ++i)
		{
			pModelInstance->m_dLights[i] = dLights[i];
		}

	}
	else
	{
		rendered = pModelInstance->RenderMesh(mesh, pIF->cameraMatrix.forward, ambient, flags, TIF_EngineAPI_Implement::Context_DebugRenderUnloadedMesh);
	}

	RenderFlags_Restore(flags);





	return rendered;
}



int TMeshModelImplementation::GetMeshCount()
{
	return GetInstance()->m_nMeshes;
}

















void* TMeshModelImplementation::Bone_GetAnimHdl()
{
	return static_cast<TSceneBoneAnimImp*>(gI->pBoneAnim)->GetModel((unsigned int)this);
}
bool TMeshModelImplementation::Bone_GetOwnedVertexIndices(short bone, signed char mesh, TArray<int>& indexArrayOut)
{
	TMeshModelInstance* pModelInstance = GetInstance();

	if (pModelInstance->pTemplate->UsesBones())
	{

		return static_cast<TMeshAnimModelInstance*>(pModelInstance)->GetOwnedVertexIndices(bone, mesh, indexArrayOut);
	}
	return false;

}

bool TMeshModelImplementation::Bone_SetScaleFactor(float scaleFactor)
{



	GetInstance()->SetScaleFactor(scaleFactor);
	return true;
}






float TMeshModelImplementation::Bone_GetScaleFactor() { return GetInstance()->GetScaleFactor(); }


bool TMeshModelImplementation::BoneAnim_SetBoneRotation(const TIDString& boneName, TCBoneRotType rotType, const TMatrix4& rotTM, float tweenVal) // NONMATCHING: template bone lookup has an extra source row
{

	TMeshAnimModelInstance* pMeshInstance = static_cast<TMeshAnimModelInstance*>(GetInstance());



	for (int i = 0; i < pMeshInstance->nBones; ++i)
	{
		TCBone* pBone = pMeshInstance->bones[i].pTemplateBone;
		if (pBone->pNodeName.m_CRC == boneName.m_CRC)
		{
			return BoneAnim_SetBoneRotation(pBone->id, rotType, rotTM, tweenVal);
		}
	}

	return false;
}

bool TMeshModelImplementation::BoneAnim_SetBoneRotation(short boneIndex, TCBoneRotType rotType, const TMatrix4& rotTM, float tweenVal)
{

	TMeshAnimModelInstance* pMeshInstance = static_cast<TMeshAnimModelInstance*>(GetInstance());

	if (boneIndex < 0 || boneIndex >= pMeshInstance->nBones)
		return false;

	TCIBone& pBone = pMeshInstance->bones[boneIndex];
	if (!pMeshInstance->m_pRotationTMs[boneIndex])
		pMeshInstance->m_pRotationTMs[boneIndex] = new TMatrix4;
	*pMeshInstance->m_pRotationTMs[boneIndex] = rotTM;

	pBone.rotationType = rotType;
	pBone.rotationTM = pMeshInstance->m_pRotationTMs[boneIndex];
	pBone.tweenVal = tweenVal;
	pBone.m_LastUpdate = pMeshInstance->m_UpdateCount - 1;

	return true;
}

bool TMeshModelImplementation::BoneAnim_GetBoneRotation(const TIDString& strBone, TMatrix4* lpmRot, TCBoneRotType* lpeRotType) // NONMATCHING: template bone lookup has an extra source row
{


	TMeshAnimModelInstance* lpMeshInst = static_cast<TMeshAnimModelInstance*>(GetInstance());
	for (int i = 0; i < lpMeshInst->nBones; ++i)
	{
		TCBone* pBone = lpMeshInst->bones[i].pTemplateBone;
		if (pBone->pNodeName.m_CRC == strBone.m_CRC)
		{
			return BoneAnim_GetBoneRotation(pBone->id, lpmRot, lpeRotType);
		}
	}

	return false;
}


bool TMeshModelImplementation::BoneAnim_GetBoneRotation(short idxBone, TMatrix4* lpmRot, TCBoneRotType* lpeRotType)
{
	TMeshAnimModelInstance* lpMeshInst = static_cast<TMeshAnimModelInstance*>(GetInstance());
	if (idxBone < 0 || idxBone >= lpMeshInst->nBones)
		return false;

	if (lpMeshInst->bones[idxBone].rotationTM)
		*lpmRot = *lpMeshInst->bones[idxBone].rotationTM;
	else
		*lpmRot = m4Identity;

	if (lpeRotType)
		*lpeRotType = lpMeshInst->bones[idxBone].rotationType;

	return true;
}

void TMeshModelImplementation::BoneAnim_GetBoneSnapShot(TBoneSnapshot* boneSnapshots)
{
	TMeshAnimModelInstance* pMAMInst = static_cast<TMeshAnimModelInstance*>(GetInstance());

	boneSnapshots->transCur = pMAMInst->rootAnim[0]->m_rootKeys.cur.translation;
	boneSnapshots->rotCur = pMAMInst->rootAnim[0]->m_rootKeys.cur.rotation;
	++boneSnapshots;

	for (int i = 0; i < pMAMInst->nBones; ++i, ++boneSnapshots)
	{
		TCIBone& bone = pMAMInst->bones[i];
		boneSnapshots->transCur = bone.transCur;
		boneSnapshots->rotCur = bone.rotCur;
	}
}

void TMeshModelImplementation::BoneAnim_SetBoneSnapShot(TBoneSnapshot* boneSnapshots)
{
	TMeshAnimModelInstance* pMAMInst = static_cast<TMeshAnimModelInstance*>(GetInstance());

	pMAMInst->rootAnim[0]->m_rootKeys.cur.translation = boneSnapshots->transCur;
	pMAMInst->rootAnim[0]->m_rootKeys.cur.rotation = boneSnapshots->rotCur;
	++boneSnapshots;

	for (int i = 0; i < pMAMInst->nBones; ++i, ++boneSnapshots)
	{
		TCIBone& bone = pMAMInst->bones[i];
		bone.transCur = boneSnapshots->transCur;
		bone.rotCur = boneSnapshots->rotCur;
	}
}


TMatrix4& TMeshModelImplementation::Mesh_GetModel2World() const
{
	TMeshModelInstance* pModelInstance = GetInstance();

	pModelInstance = rtti_cast<TMeshModelFullInstance>(pModelInstance);
	if (!pModelInstance)
		return m4Identity;

	return pModelInstance->m_model2World;
}


void TMeshModelImplementation::Mesh_SetModel2World(const TMatrix4& Model2World)
{
	TMeshModelInstance* pModelInstance = GetInstance();
	pModelInstance = rtti_cast<TMeshModelFullInstance>(pModelInstance);
	if (!pModelInstance)
		return;

	pModelInstance->m_model2World = Model2World;
}


TColor& TMeshModelImplementation::Mesh_GetAveragedStaticLighting(signed char MeshIndex) const
{
	TMeshModelInstance* pModelInstance = GetInstance();

	if (TEMMeshInst* pMeshes = pModelInstance->m_pMeshes)
	{
		return pMeshes[MeshIndex].Template()->averageStaticLighting;
	}
	return pModelInstance->pTemplate->QueryMesh(MeshIndex)->averageStaticLighting;
}


void TMeshModelImplementation::Mesh_GetCurrentBoundSphere(TVector& center, float& radius, signed char MeshIndex) const
{
	TMeshModelInstance* pModelInstance = GetInstance();
	TEMMeshInst* pMeshes = pModelInstance->m_pMeshes;
	if (!pMeshes)
	{
		pModelInstance->pTemplate->m_basis.Mesh_BoundSphere(MeshIndex, center, radius);
		return;
	}

	center = pMeshes[MeshIndex].m_boundSphereCenter;
	radius = pMeshes[MeshIndex].m_boundSphereRadius;

}


bool TMeshModelImplementation::Mesh_RenderUnlinkAll()
{
	TMeshModelInstance* pModelInstance = GetInstance();

	TEMMeshInst* pInstList = pModelInstance->m_pMeshes;
	if (!pInstList)
		return false;

	int nInst = pModelInstance->m_nMeshes;

	for (int i = 0; i < nInst; ++i)
	{
		if (pInstList[i].m_pCustomized)
			pInstList[i].GetCustomized()->m_pLinkRenderNext = 0;
	}
	return true;
}
bool TMeshModelImplementation::Mesh_RenderLink(signed char base, signed char& linkTo)
{

	TEMMeshInst* pInstList = GetInstance()->m_pMeshes;
	if (!pInstList)
		return false;

	if (base == -1)
	{
		TEMMeshInst* pInst = pInstList;
		while (pInst->m_pCustomized != 0 && pInst->GetCustomized()->m_pLinkRenderNext != 0)
			pInst = pInst->GetCustomized()->m_pLinkRenderNext;


		pInst->GetCustomized()->m_pLinkRenderNext = &pInstList[linkTo];


		base = 0;
	}
	else
	{
		pInstList[linkTo].GetCustomized()->m_pLinkRenderNext = pInstList[base].GetCustomized()->m_pLinkRenderNext;
		pInstList[base].GetCustomized()->m_pLinkRenderNext = &pInstList[linkTo];
	}


	int count = 0;
	for (TEMMeshInst* pScan = &pInstList[base]; pScan; pScan = pScan->GetCustomized()->m_pLinkRenderNext)
	{
		if (count++ > 50)

			IStandard->base.pAbort(*TString("You have a 'loop' in your linked mesh rendering! (attempting to add mesh '%s')", pInstList[linkTo].Template()->name));

	}

	return true;
}
bool TMeshModelImplementation::Mesh_RenderLink(signed char base, TMeshModelInterface* otherInterface, signed char& linkTo) // NONMATCHING: mesh lists allocated to opposite saved registers
{

	TMeshModelInstance* pModelInstance_linkto = static_cast<TMeshModelInstance*>(otherInterface->m_pEngineInstance);

	TEMMeshInst* pInstList = GetInstance()->m_pMeshes;
	if (!pInstList)
		return false;

	TEMMeshInst* pInstList_linkto = pModelInstance_linkto->m_pMeshes;
	if (!pInstList_linkto)
		return false;

	pInstList_linkto[linkTo].GetCustomized()->m_pLinkRenderNext = pInstList[base].GetCustomized()->m_pLinkRenderNext;
	pInstList[base].GetCustomized()->m_pLinkRenderNext = &pInstList_linkto[linkTo];


	int count = 0;
	for (TEMMeshInst* pScan = &pInstList[base]; pScan; pScan = pScan->GetCustomized()->m_pLinkRenderNext)
	{
		if (count++ > 50)

			IStandard->base.pAbort(*TString("You have a 'loop' in your linked mesh rendering! (attempting to add mesh '%s')", pInstList_linkto[linkTo].Template()->name));

	}

	return true;
}
bool TMeshModelImplementation::Mesh_RenderUnlink(signed char base, signed char& linkTo)
{


	TEMMeshInst* pInstList = GetInstance()->m_pMeshes;
	if (!pInstList)
		return false;

	TEMMeshInst* pScan = &pInstList[base];
	while (pScan)
	{
		if (pScan->GetCustomized()->m_pLinkRenderNext == &pInstList[linkTo])
		{

			pScan->GetCustomized()->m_pLinkRenderNext = pScan->GetCustomized()->m_pLinkRenderNext->GetCustomized()->m_pLinkRenderNext;
			pInstList[linkTo].GetCustomized()->m_pLinkRenderNext = 0;
			return true;
		}
		pScan = pScan->GetCustomized()->m_pLinkRenderNext;
	}
	return false;
}



void TMeshModelImplementation::SetVertexStaining(const TRGBA& color, int count, const TVector4* pArrayOf_Position_and_radius) { gI->pRender->SetVertexStaining(color, count, pArrayOf_Position_and_radius); }




void TMeshModelImplementation::SetVertexStainingOff() { gI->pRender->SetVertexStainingOff(); }
