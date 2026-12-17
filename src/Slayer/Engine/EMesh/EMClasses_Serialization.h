#ifndef EMCLASSES_SERIALIZATION_H
#define EMCLASSES_SERIALIZATION_H

#include "EGInterface.h"
#include "StdAssert.h"
#include "GameAPIScene.h"
#include "EngineMain.h"
#include "SceneRes.h"

void L_ConvertLegacyBones(TArray<TMBone>& dOut, TArray<TMBone_Legacy*>& dIn);
TArchive& operator<<(TArchive& archive, TMOldRenderableMaterial& V);
TArchive& operator<<(TArchive& archive, TMNewRenderableMaterial& V);

inline TArchive& operator<<(TArchive& archive, TMOldRenderableMaterial*& V)
{
	if (archive.IsReading())
		V = new TMOldRenderableMaterial;
	archive << *V;
	return archive;
}

inline TArchive& operator<<(TArchive& archive, TMNewRenderableMaterial*& V)
{
	if (archive.IsReading())
		V = new TMNewRenderableMaterial;
	archive << *V;
	return archive;
}

inline void L_CopyRenderableMaterialHeader(TMNewRenderableMaterial* pNew, TMOldRenderableMaterial* pOld)
{
	pNew->textureMapName = pOld->textureMapName;
	if (pOld->pOverrideMaterial)
		pNew->pOverrideMaterial = pOld->pOverrideMaterial;
	else
		pNew->pOverrideMaterial = 0;
	pNew->lightmapIndex = pOld->lightmapIndex;
	pNew->dGroupList = pOld->dGroupList;
}

inline int MaxInt(int a, int b) { return a < b ? b : a; }

inline void L_TempConvertMaterialAttributes(const TOldMaterialAttributes& oldMat, TNewMaterialAttributes& newMat)
{
	TRenderingEffectData effectData;
	MemCpy(newMat.GetName(), oldMat.GetName(), 32);
	newMat.SetDiffuse(oldMat.GetDiffuse());
	newMat.SetSpecular(oldMat.GetSpecularAmnt());
	newMat.SetRim(oldMat.GetBumpAmnt());
	newMat.SetEnvironment(oldMat.GetReflectionAmnt());
	newMat.SetEnvironment(oldMat.GetReflectionAmnt() > 0.2f ? oldMat.GetReflectionAmnt() : 0.0f);
	newMat.SetTexture(oldMat.GetTexture());
	newMat.SetCombine(oldMat.GetCombine());
	newMat.SetDepthCompare(oldMat.GetDepthCompare());
	newMat.SetDepthWrite(oldMat.GetDepthWrite() ? 1 : 0);
	newMat.SetUVBias(oldMat.GetUVBias());
	if (oldMat.GetApplyCrystalGlow())
	{
		newMat.SetRenderingEffect(0x80000001);
		effectData.crystalGlowTexture = oldMat.GetCrystalGlowTexture();
		effectData.crystalUVScale = oldMat.GetUVScale();
		effectData.crystalUVBias = oldMat.GetUVBias();
		newMat.SetRenderingEffectData(&effectData);
	}
	newMat.SetUnlit((int)(StrIStr(newMat.GetName(), "unlit") != 0));
	newMat.SetSecondaryTextureMipmap(oldMat.GetSecondaryTextureMipmap());
	newMat.SetLightBloom(oldMat.GetLightBloom());
}

inline TArchive& operator<<(TArchive& archive, TMModel& V)
{
	archive << V.name;
	archive << V.bUseRigidVertexLists;
	archive << V.dMeshes;
	if (archive.IsReading())
	{
		for (int i = 0; i < V.dMeshes.Length(); i++)
			V.dMeshes[i]->m_pModel = &V;
		V.useCount = V.dMeshes.Length();
	}
	if (archive.IsReading())
	{
		for (int i = 0; i < V.dMeshes.Length(); i++)
		{
			if (V.dMeshes[i]->RequiresPolygonEmissionData(&V))
				V.dMeshes[i]->ComputeTriWeights();
			if (IStandard->base.pIF && IStandard->base.pIF->pRender)
			{
				if (!V.dMeshes[i]->bShadowMesh)
					V.dMeshes[i]->ComputeTangentVectors();
				static bool alreadyWarned = false;
				if (!alreadyWarned)
				{
					if (V.dMeshes[i]->CheckDrawPrimitiveCalls())
					{
						_Warning();
						alreadyWarned = true;
					}
				}
			}
		}
	}
	if (archive.version < 0x48001)
	{
		TArray<TMBone_Legacy*> dBonesLegacy;
		archive << dBonesLegacy;
		L_ConvertLegacyBones(V.dBones, dBonesLegacy);
	}
	else
		archive << V.dBones;
	archive << V.OrigRootTM;
	if (archive.version >= 0x9000f)
		archive << V.m_tmInstancedMesh;
	if (archive.version >= 0x52030)
	{
		TArray<bool> dNothing;
		archive << dNothing;
	}
	return archive;
}

#endif
