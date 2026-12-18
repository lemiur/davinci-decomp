// Line table: StdCinematics.h, StdStringTable.h, StdDynArray.h, StdDynArray.hpp, StdSequenceOptimizers.hpp, EMResourceHeader.h

#include "CBoneAnim.h"
#include "StdCinematics.h"
#include "EMResourceHeader.h"
#include "StdSimpleMemoryImageManager.h"
#include "EMBoneName.h"
bool TCBoneAnim::s_fixupBonenames = true;






















































































































































































void TCBoneAnim::MemImage_Define(TSimpleMemoryImageManager* pImage)
{
	pImage->Block_Range_Define(this, size);
}
void TCBoneAnim::MemImage_Loaded(int)
{


	GetBone(0)->pTranRange = &rootTranRange;


	GetBone(1)->pTranRange = &rootTranRange;

	for (unsigned short i = 2; i < nBones; i++)
	{

		GetBone(i)->pTranRange = &bonesTranRange;
	}


	// pNode: CodeWarrior records no local for it (our own object omits it too); its name is not recorded.
	if (s_fixupBonenames)
	{
		for (int i = 0; i < nBones; i++)
		{
			TCBoneNodeAnim* pNode = GetBone(i);
			TIDString& str = TMBoneName::GetName(pNode->boneNameIndex);
			pNode->boneNameIndex = TMBoneName::GetIndex(str);
		}
	}
}






















































































































// UNWRITTEN: /* static */ TCBoneAnim* TCBoneAnim::LoadAnim(TArchive& archive, bool loadHeader)
// {
//   TCBoneAnim* pAnim;
//   TEMResourceHeader header;
//   unsigned int version;
//   int size;
//   unsigned char* pBuffer;
//   unsigned short i;
//   int size;
//   unsigned char* pBuffer;
//   int i;
//   int i;
//   int i;
//   unsigned short i;
//   int size;
//   unsigned char* pBuffer;
//   unsigned short i;
//   int i;
//   TIDString& str;

































































































































































// }



















// UNWRITTEN: unsigned char TMCINFile::Serialize(TArchive& archive)
// {
//   unsigned int magicNumber;
//   unsigned int versionNum;
//   unsigned int tmp;
//   TArray dHeader;
//   int i;
//   TArray dLegacy;
//   float downSampleFactorF;
//   TArray dPaths;
//   int i;
//   int numObjs;
//   int i;
//   int numObjs;
//   int i;
//   TArray dCamera;
//   TArray archiveCam;
//   TGExpCameraCompact compact;
//   int i;
//   int i;



































































































































































































// }

/* static */ TMCINFile* TMCINFile::CreateFromArchive(TArchive& archive)
{
	TMCINFile* pFile = new TMCINFile;
	pFile->Serialize(archive);
	return pFile;
}

























































// UNWRITTEN: void TMCINFileData::MemImage_Define(TSimpleMemoryImageManager* pImage)
// {
















// }
void TMCINFileData::MemImage_Loaded(int length)
{
	size = length;
	memoryImage = true;

	for (int i = 0; i < dObjects.Length(); i++)
		dObjects[i]->MemImage_Loaded(dObjects[i]->size);
}
