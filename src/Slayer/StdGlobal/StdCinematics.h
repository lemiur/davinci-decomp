#ifndef STDCINEMATICS_H
#define STDCINEMATICS_H

#include "StdDynArray.h"
#include "StdStringTable.h"
#include "StdMathQuat.h"

class TArchive;
class TSimpleMemoryImageManager;
class TCBoneAnim;

// TMCINFileStub -- The part of a cinematic file that streaming needs before the animation data: the frame ranges,
// which animation each object plays in each range, and the object names.
class TMCINFileStub
{
public:
	class TObjectAnimReference
	{
	public:
		unsigned char iObject;
		unsigned char iFrameRange;
		unsigned short iAnimation;
	};

	class TSubframeRange
	{
	public:
		unsigned short iStartTick;
		unsigned short nTick;
		unsigned short iCameraDataStart;
		unsigned short iCameraDataCount;
		unsigned short iCameraFOVStart;
		unsigned short iCameraFOVCount;
	};

	int size;
	unsigned int _fileSize;
	unsigned int _fileChecksum;
	int numTicks;
	int nodeCount;
	int downSampleFactor;
	bool containsCamera;
	bool stubOnly;
	TArray<TObjectAnimReference> m_dAnimLookup;
	TArray<TSubframeRange> m_dFrameRange;
	TStrTable m_stringTable;
	int iStringList_ObjectHeaders;
	int nStringList_ObjectHeaders;
	int iStringList_FullPathMeshNames;
	int nStringList_FullPathMeshNames;
	TArray<bool> dObjectSkinned;
	char loadedFilename[128];

	TMCINFileStub()
	{
		size = 0;
		containsCamera = false;
		loadedFilename[0] = 0;
		downSampleFactor = 1;
		nodeCount = 0;
		stubOnly = true;
		_fileChecksum = 0;
		_fileSize = 0;
	}



















































































































	int GetFrameRangeIndexFromTick(int iTick) const
	{
		if (m_dFrameRange.Length() == 0)
			return 0;
		for (int i = 0; i < m_dFrameRange.Length(); i++)
		{
			if (iTick >= m_dFrameRange[i].iStartTick &&
				iTick < m_dFrameRange[i].iStartTick + m_dFrameRange[i].nTick)
				return i;
		}

		return 0;
	}
};

// TMCINFileData -- A loaded cinematic: the stub plus the camera tracks and the bone animation of every object.
class TMCINFileData : public TMCINFileStub
{
public:
	bool memoryImage;
	TArray<TQuat> dCameraWorldRot;
	TArray<TVector> dCameraWorldTrans;
	TArray<float> dCameraFOV;
	bool framesOptimized;
	TArray<TCBoneAnim*> dObjects;
	unsigned short* dNodeOffset;
	short* dNodeBinding;

	void MemImage_Loaded(int length);
	void MemImage_Define(TSimpleMemoryImageManager* pImage);


















	TMCINFileData() { dNodeOffset = 0; dNodeBinding = 0; framesOptimized = false; memoryImage = false; stubOnly = false; }
	~TMCINFileData() // NONMATCHING: retail destroys dCameraWorldRot as plain memory, so IsPOD<TQuat> is true (IsPOD.h, puzzles lane)
	{
		delete [] dNodeOffset;
		delete [] dNodeBinding;

		for (int i = 0; i < dObjects.Length(); i++)
			delete [] (unsigned char*)dObjects[i];
	}
};

// TMCINFile -- A cinematic file read from an archive.
class TMCINFile : public TMCINFileData
{
public:
	static TMCINFile* CreateFromArchive(TArchive& archive);
	bool Serialize(TArchive& archive);
};

#endif
