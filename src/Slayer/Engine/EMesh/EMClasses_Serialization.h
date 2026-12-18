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

// DWARF places these legacy types in EMClasses.cpp; they live here so the archive templates see them before the mesh serializer.
class TPS2EmissionData_Legacy
{
public:
	unsigned int m_uiPacked0;
	unsigned int m_uiPacked1;
	TPS2EmissionData_Legacy() {}
};

class TMMeshAnim_Legacy
{
public:
	TString name;
	float length;
	TArray<TMMeshFrame_Legacy*> dFrames;
	TArray<unsigned short> dClusterToVertMapping;
	~TMMeshAnim_Legacy() { ClearAndDelete(dFrames); }
};

class TLegacy_VertexDataChannel
{
public:
	TArray<unsigned char> dData;
};

inline TArchive& operator<<(TArchive& archive, TPS2EmissionData_Legacy& V)
{
	archive << V.m_uiPacked0;
	archive << V.m_uiPacked1;
	return archive;
}

inline TArchive& operator<<(TArchive& archive, TMMesh::TEmissionData& V)
{
	archive << V.m_packed[0];
	archive << V.m_packed[1];
	archive << V.m_packed[2];
	return archive;
}

inline TArchive& operator<<(TArchive& archive, TMMeshAnim_Legacy& V)
{
	archive << V.name;
	archive << V.length;
	archive << V.dFrames;
	archive << V.dClusterToVertMapping;
	return archive;
}

inline TArchive& operator<<(TArchive& archive, TMMeshAnim_Legacy*& V)
{
	if (archive.IsReading())
		V = new TMMeshAnim_Legacy;
	archive << *V;
	return archive;
}

inline void L_ResetVertexGroup(TMeshVertexGroup& V)
{
	V.dVertex.Reset();
	V.dVertexRigid.Reset();
	delete[] V.dSecondaryUV;
	V.dSecondaryUV = 0;
	V.nTotalVertex = 0;
	V.dBoneAssoc.Reset();
	V.hndStaticVertex = 0;
}

inline bool L_IsBoundBoxValid(const TBoundBox& box)
{
	return box.m_vMin.x <= box.m_vMax.x && box.m_vMin.y <= box.m_vMax.y && box.m_vMin.z <= box.m_vMax.z;
}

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

inline TArchive& operator<<(TArchive& archive, TNewMaterialAttributes& A)
{
	TVector2 tempVector;
	TRGBA tempColorA;
	TRGB tempColor;
	float value;
	unsigned int effectValue;
	unsigned char charValue;
	bool boolValue;

	if (archive.version < 0x48005)
	{
		TString str;
		archive << str;
		StrCpy(A.name, str.GetBufPtr());
	}
	else
		archive.Serialize(A.name, 32);

	if (archive.IsReading())
	{
		if (archive.version >= 0x5203e)
		{
			if (archive.version >= 0x52043)
				archive << tempColor;
			else
			{
				archive << tempColorA;
				tempColor = tempColorA;
			}
			A.SetAmbient(tempColor);
		}
		archive << value; A.SetDiffuse(value);
		archive << value; A.SetSpecular(value);
		archive << value; A.SetRim(value);
		archive << value; A.SetEnvironment(value);
		archive << value; A.SetShininess(value);
		archive << value; A.SetAlphaCutoff(value);
		archive << charValue; A.SetCombine(charValue);
		archive << boolValue; A.SetTwoSided(boolValue);
		if (archive.version >= 0x52045)
		{
			archive << boolValue;
			bool unlit = true;
			if (!boolValue)
			{
				bool found = StrIStr(A.name, "unlit") != 0;
				if (!found)
					unlit = false;
			}
			A.SetUnlit(unlit);
		}
		else
			A.SetUnlit((int)(StrIStr(A.name, "unlit") != 0));
		archive << tempVector; A.SetUVVelocity(tempVector);
		archive << tempVector; A.SetUVBias(tempVector);
		archive << charValue; A.SetDepthCompare(charValue);
		archive << boolValue; A.SetDepthWrite(boolValue);
		archive << charValue; A.SetTextureClamp(charValue);
		archive << boolValue; A.SetWireframe(boolValue);
		archive << effectValue; A.SetRenderingEffect(effectValue);
		if (archive.version >= 0x80002)
		{
			archive << boolValue;
			A.SetLightBloom(boolValue);
		}
		else
			A.SetLightBloom(false);
	}
	else
	{
		tempColor = A.GetAmbient(); archive << tempColor;
		value = A.GetDiffuse(); archive << value;
		value = A.GetSpecular(); archive << value;
		value = A.GetRim(); archive << value;
		value = A.GetEnvironment(); archive << value;
		value = A.GetShininess(); archive << value;
		value = A.GetAlphaCutoff(); archive << value;
		charValue = A.GetCombine(); archive << charValue;
		boolValue = A.GetTwoSided(); archive << boolValue;
		boolValue = A.GetUnlit(); archive << boolValue;
		tempVector = A.GetUVVelocity(); archive << tempVector;
		tempVector = A.GetUVBias(); archive << tempVector;
		charValue = A.GetDepthCompare(); archive << charValue;
		boolValue = A.GetDepthWrite(); archive << boolValue;
		charValue = A.GetTextureClamp(); archive << charValue;
		boolValue = A.GetWireframe(); archive << boolValue;
		effectValue = A.GetRenderingEffect(); archive << effectValue;
		boolValue = A.GetLightBloom(); archive << boolValue;
	}
	return archive;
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
