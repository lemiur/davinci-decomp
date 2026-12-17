// Line table: StdDynArray.h, StdMathMatrix.h, StdDynArray.hpp, StdFileName.h, StdStringTable.h, EMClasses.h, _Legacy_Data.h, StdColor.h, stdGlobalProjectorLight.h, StdMathBound.h, StdNormal.h, StdMathVector.h, Std3DGeneric.h, StdPlacementNew.h, StdSequenceOptimizers.hpp
#include "EMClasses.h"
#include "_Legacy_Data.h"
#include "StdString.h"
#include "StdSimple.h"
#include "SceneResStream.h"
#include "EMClasses_Serialization.h"

TArray<TMNewRenderableMaterial*> s_dLegacyMaterial;
unsigned char TMMesh::s_serializingScenery;
int TMMesh::s_serializingSegmentIndex = -1;














// flags: -O4 -char unsigned -inline auto,level=8,bottomup -Cpp_exceptions off -RTTI off -str pool -g -lang=c++



















































































































TArchive& operator<<(TArchive& archive, TMMeshFrame_Legacy& V)
{

	archive << V.time;

	if (archive.version < 0x48002)
	{
		TArray<TVector> vects;
		archive << vects;
		V.SetVectors(vects, V.time);
	}
	else
	{
		archive << V.dVectors;
		archive.Serialize(&V.range.m_vMin, 12); archive.Serialize(&V.range.m_vMax, 12);
	}

	return archive;
}


TArchive& operator<<(TArchive& archive, TMMeshFrame_Legacy*& V)
{
	if (archive.IsReading())
		V = new TMMeshFrame_Legacy;

	archive << *V;
	return archive;
}






















































TMVertex::TMVertex() // NONMATCHING: third F2I result register (60/62 words)
{
	position = TVectorP(0.0f, 0.0f, 0.0f);
	m_normal = TRFNormal(TVector(0.0f, 0.0f, 0.0f));
	uv = TVector2(0.0f, 0.0f);
	*(int*)&weight = 0;
	*(int*)&index = 0;
}

TMVertexRigid::TMVertexRigid()
{
	position = TVectorP(0.0f, 0.0f, 0.0f);
	m_normal.x = 128; m_normal.y = 128; m_normal.z = 128;
	uv = TVector2(0.0f, 0.0f);
	color = TColor(0, 0, 0, 0);
}

TArchive& operator<<(TArchive& archive, TMVertexRigid& V)
{
	archive.Serialize(&V.position, 12);
	archive << V.m_normal;
	archive.Serialize(&V.uv, 8);

	if (archive.version < 0x48003)
	{
		TVector2 uvTmp;
		archive.Serialize(&uvTmp, 8);
		TColor colTmp;
		colTmp.Set(255, 0, 0, 0);
		archive << colTmp;
	}

	if (archive.version >= 0x52037)
	{
		archive << V.color;
	}
	else
	{
		V.color.Set(255, 0, 0, 0);
	}

	return archive;
}

TArchive& operator<<(TArchive& archive, TMVertex& V)
{
	archive.Serialize(&V.position, 12);
	archive << V.m_normal;
	archive.Serialize(&V.uv, 8);

	if (archive.version < 0x48003)
	{
		TVector2 uvTmp;
		archive.Serialize(&uvTmp, 8);
	}

	archive.Serialize(&V.weight, 4);
	archive.Serialize(&V.index, 4);
	TColor colTmp;













	if (archive.version < 0x48003)
	{
		colTmp.Set(255, 0, 0, 0);
		archive << colTmp;
	}

	return archive;
}






















































TArchive& operator<<(TArchive& archive, TMTriStrip*& V)
{
	if (archive.IsReading())
		V = new TMTriStrip;

	TrivialSerialize(archive, V->dVertexList);
	return archive;
}



























































































TArchive& operator<<(TArchive& archive, TMGroup& V)
{
	TrivialSerialize(archive, V.dTriIndices);
	archive << V.dTriStrips;
	TrivialSerialize(archive, V.dBoneIndices);
	int i;
	if (archive.version >= 0x48007)
	{
		archive << V.dmaPacketSize;

		if (archive.IsReading())
			V.hndIndex = new char[V.dmaPacketSize];

		if (V.dmaPacketSize)
			archive.Serialize(V.hndIndex, V.dmaPacketSize);

	}
	for (i = V.dTriStrips.Length() - 1; i >= 0; i--)
		if (V.dTriStrips[i]->dVertexList.Length() <= 0)
			V.dTriStrips.Remove(i);







	if (archive.IsReading())
	{
		V.nPrim = V.dTriStrips.Length() + (V.dTriIndices.Length() != 0);
	}

	return archive;
}























TArchive& operator<<(TArchive& archive, TMModel& V);
TArchive& operator<<(TArchive& archive, TMMesh& V);




TArchive& operator<<(TArchive& archive, TMMesh*& V)
{
	if (archive.IsReading())
		V = new TMMesh;

	archive << *V;
	return archive;
}


















































void SerializeMaterials(TArchive& archive, TMMesh& V)
{
	TMNewRenderableMaterial* pNewMaterial;
	TArray<TMOldRenderableMaterial*> dOldMaterialList;

	if (archive.IsReading())
	{

		bool bUseNewMaterials = 0;
		if (archive.version >= 0x52033)
			archive << bUseNewMaterials;

		if (bUseNewMaterials)
		{
			archive << s_dLegacyMaterial;
		}
		else
		{
			archive << dOldMaterialList;

			for (int i = 0; i < dOldMaterialList.Length(); i++)
			{
				pNewMaterial = new TMNewRenderableMaterial;
				L_CopyRenderableMaterialHeader(pNewMaterial, dOldMaterialList[i]);

				L_TempConvertMaterialAttributes(*dOldMaterialList[i], pNewMaterial->defaultAttributes);

				s_dLegacyMaterial.Add(pNewMaterial);

				dOldMaterialList[i]->dGroupList.Clear();
				dOldMaterialList[i]->pOverrideMaterial = 0;
			}

			ClearAndDelete(dOldMaterialList);
		}


		for (int i = 0; i < s_dLegacyMaterial.Length(); i++)
		{
			s_dLegacyMaterial[i]->defaultAttributes.SetEnvironment(0.0f);
		}

	}
	else
	{
		bool bUseNewMaterials = 1;
		archive << bUseNewMaterials;
		TArray<bool> dNothing;
		archive << dNothing;
	}

	if (archive.version >= 0x90003)
	{
		archive << V.m_dMaterial;

		if (TMMesh::s_serializingScenery)
			((TResourceManager*)IStandard->base.pIF->pRes)->BeginTrackMemoryAllocation("Lightmaps", TMMesh::s_serializingSegmentIndex, TMMesh::s_serializingSegmentIndex + 1, EMEMTYPE_LIGHTMAPS);

		archive << V.m_materialManager;

		if (TMMesh::s_serializingScenery)
			((TResourceManager*)IStandard->base.pIF->pRes)->EndTrackMemoryAllocation();
	}
}

































































































































TArchive& operator<<(TArchive& archive, TMeshVertexGroup& V)
{
	archive << V.dVertex;
	archive << V.dVertexRigid;

	if (archive.version >= 0x90001) {
		int nStaticVertex;
		nStaticVertex = MaxInt(V.dVertexRigid.Length(), V.dVertex.Length());
		bool secondaryUV = V.dSecondaryUV != 0;
		archive << secondaryUV;
		if (secondaryUV)
		{
			if (archive.IsReading())
			{
				V.dSecondaryUV = new TVector2[nStaticVertex];
				archive.Serialize(V.dSecondaryUV, nStaticVertex * sizeof(TVector2));
			}
			else
			{
				archive.Serialize(V.dSecondaryUV, nStaticVertex * sizeof(TVector2));
			}
		}
	}
	else if (archive.version >= 0x52025)
	{
		TArray<TVector2> dUV;
		archive << dUV;
		if (dUV.Length())
		{
			V.dSecondaryUV = new TVector2[dUV.Length()];
			MemCpy(V.dSecondaryUV, dUV.Data(), dUV.Length() * sizeof(TVector2));
		}
	}
	int nStaticVertex;
	if (archive.version < 0x90001)
	{

		archive << nStaticVertex;
	}
	archive << V.nTotalVertex;



	if (archive.version < 0x90001)
	{

		TArray<unsigned short> dUniqueVectorPosition;
		archive << dUniqueVectorPosition;
		TArray<TVector> dBaseVectors;
		archive << dBaseVectors;
		TArray<unsigned short> dVertToVectorMapping;
		archive << dVertToVectorMapping;
	}

	archive << V.dBoneAssoc;
	return archive;
}




// UNWRITTEN: TArchive& operator<<(TArchive& archive, TMMesh& V)
// {
//   TString _name;
//   TArray dUseless;
//   TArray dDummy;
//   TArray dDummy;
//   TArray dRTOList;
//   unsigned char whatever;
//   TString appearanceName;
//   unsigned short dummyGroupSource;
//   unsigned int i;
//   unsigned char bPresent;
//   TLegacy_VertexDataChannel temp;
//   unsigned char present;
//   TArray dLegacy;
//   TArray dPS2EmissionData;
//   TBoundBox PS2EmissionData_boundbox;
//   int count;
//   int i;
















































































































































































































// }



TMMesh::~TMMesh()
{
	for (int i = 0; i < m_dMaterial.Length(); i++)
	{
		if (IStandard->base.pIF && IStandard->base.pIF->pScene)
			IStandard->base.pIF->pScene->UnregisterMaterial(&m_dMaterial[i]);
		TPlatformRenderData::UninitializeRenderableData(m_dMaterial[i].m_renderData);
		TPlatformRenderData::Delete(m_dMaterial[i].m_renderData);
	}

	ClearAndDelete(m_materialManager.m_dLightmap);

	if (m_pModel && !m_pModel->isDeleting)
	{
		TArray<TMMesh*>& dMeshes = m_pModel->dMeshes; dMeshes.Remove(dMeshes.Idx(this));
		if (m_pModel->dMeshes.Length() == 0)
			delete m_pModel;
	}








}




















































































void L_ConvertLegacyBones(TArray<TMBone>& dOut, TArray<TMBone_Legacy*>& dIn)
{

	dOut.SetLength(dIn.Length());
	for (int i = 0; i < dIn.Length(); i++)
	{
		dOut[i].name = TIDString(dIn[i]->name);
		dOut[i].parentIndex = -1;
		dOut[i].baseTMInv = dIn[i]->baseTMInv;
	}

	for (int i = 0; i < dIn.Length(); i++)
	{
		for (int j = 0; j < dIn[i]->dChildIndices.Length(); j++)
			dOut[dIn[i]->dChildIndices[j]].parentIndex = i;
	}

	ClearAndDelete(dIn);
}












































































TArchive& operator<<(TArchive& archive, TMModel*& V)
{
	if (archive.IsReading())
		V = new TMModel;

	archive << *V;








	return archive;
}



































































































void TMMSHFile::Serialize(TArchive& archive)
{
	TMaterial::s_Serialize = TPlatformRenderData::Serialize;

	TTrivialMemoryPool* pTempPool = IStandard->base.m_pMemoryPool;

	IStandard->base.m_pMemoryPool = 0; Header.Serialize(archive);

	IStandard->base.m_pMemoryPool = pTempPool;

	if (archive.errorMessage)
		errorMessage = *archive.errorMessage;
	else
	{
		int nItem = ModelList.Length();
		archive << nItem;
		archive << nItem;
		TTrivialMemoryPool* pTempPool = IStandard->base.m_pMemoryPool; IStandard->base.m_pMemoryPool = 0;
		ModelList.SetLength(nItem);
		IStandard->base.m_pMemoryPool = pTempPool;
		for (int i = 0; i < ModelList.Length(); i++)
			archive << ModelList[i];


		if (archive.version >= 0x5202f)
		{
			for (int iModel = 0; iModel < ModelList.Length(); iModel++)
			{
				for (int iMesh = 0; iMesh < ModelList[iModel]->dMeshes.Length(); iMesh++)
					archive << ModelList[iModel]->dMeshes[iMesh]->bIsMaya;
			}
		}

		if (archive.IsReading())
			for (int i = 0; i < ModelList.Length(); i++)
				ModelList[i]->filename = TFileName(archive.GetName());
	}


	if (IStandard && IStandard->base.pIF && IStandard->base.pIF->pStaticParams && IStandard->base.pIF->pStaticParams->logPS2emissionMesh)
	{



		for (int iModel = 0; iModel < ModelList.Length(); iModel++)
		{
			for (int iMesh = 0; iMesh < ModelList[iModel]->dMeshes.Length(); iMesh++)
			{
				ModelList[iModel]->dMeshes[iMesh]->RequiresPolygonEmissionData(ModelList[iModel]);















			}
		}
	}
}











void TMMSHFileHeader::Serialize(TArchive& archive)
{
	if (archive.IsReading())
	{
		unsigned int magicNumber;
		unsigned int versionNum;
		archive << magicNumber;

		if (magicNumber != 0xf8c203a1)
		{

			archive.errorMessage = new TString("Obsolete msh file format.");
			return;
		}



		archive << versionNum;

		archive.version = versionNum;
		if (archive.version > Version_GetTech())
		{

			archive.errorMessage = new TString("This file has a newer version number than this build. Get the latest build.");


			IStandard->base.pAbort(*TString("Attempting to load mesh '%s' which is newer than the engine tech version!  You need a newer build, or to get an older mesh asset!", archive.GetName()));

			return;
		}
	}
	else
	{
		unsigned int tmp;
		tmp = 0xf8c203a1;
		archive << tmp;

		tmp = Version_GetTech();
		archive << tmp;

		archive.version = tmp;
	}

	archive << dModels;
}
