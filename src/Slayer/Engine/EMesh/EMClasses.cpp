// Line table: StdDynArray.h, StdMathMatrix.h, StdDynArray.hpp, StdFileName.h, StdStringTable.h, EMClasses.h, _Legacy_Data.h, StdColor.h, stdGlobalProjectorLight.h, StdMathBound.h, StdNormal.h, StdMathVector.h, Std3DGeneric.h, StdPlacementNew.h, StdSequenceOptimizers.hpp
#include "EMClasses.h"
#include "_Legacy_Data.h"
#include "StdString.h"
#include "StdSimple.h"








































































































































// UNWRITTEN: TArchive& operator<<(TArchive& archive, TMMeshFrame_Legacy& V)
// {
//   TArray vects;















// }


// UNWRITTEN: TArchive& operator<<(TArchive& archive, TMMeshFrame_Legacy*& V)
// {





// }























































// UNWRITTEN: TMVertex::TMVertex()
// {




// }

// UNWRITTEN: TMVertexRigid::TMVertexRigid()
// {




// }

// UNWRITTEN: TArchive& operator<<(TArchive& archive, TMVertexRigid& V)
// {
//   TVector2 uvTmp;
//   TColor colTmp;





















// }

// UNWRITTEN: TArchive& operator<<(TArchive& archive, TMVertex& V)
// {
//   TVector2 uvTmp;
//   TColor colTmp;































// }






















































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





























// UNWRITTEN: TArchive& operator<<(TArchive& archive, TMMesh*& V)
// {





// }


















































// UNWRITTEN: void SerializeMaterials(TArchive& archive, TMMesh& V)
// {
//   TMNewRenderableMaterial* pNewMaterial;
//   TArray dOldMaterialList;
//   unsigned char bUseNewMaterials;
//   int i;
//   int i;
//   unsigned char bUseNewMaterials;
//   TArray dNothing;






















































// }

































































































































// UNWRITTEN: TArchive& operator<<(TArchive& archive, TMeshVertexGroup& V)
// {
//   unsigned char secondaryUV;
//   TArray dUV;
//   int nStaticVertex;
//   TArray dUniqueVectorPosition;
//   TArray dBaseVectors;
//   TArray dVertToVectorMapping;
















































// }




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



// UNWRITTEN: TMMesh::~TMMesh()
// {
//   int i;























// }




















































































// UNWRITTEN: void L_ConvertLegacyBones(TArray<TMBone>& dOut, TArray<TMBone_Legacy*>& dIn)
// {
//   int i;
//   int i;
//   int j;













// }












































































// UNWRITTEN: TArchive& operator<<(TArchive& archive, TMModel*& V)
// {













// }



































































































// UNWRITTEN: void TMMSHFile::Serialize(TArchive& archive)
// {
//   TTrivialMemoryPool* pTempPool;
//   int nItem;
//   TTrivialMemoryPool* pTempPool;
//   int i;
//   int i;
//   int j;
//   int i;
//   int iModel;
//   int iMesh;
























































// }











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
