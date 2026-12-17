#ifndef SCENERESSTREAM_H
#define SCENERESSTREAM_H

#include "StdDynArray.h"
#include "StdIDString.h"
#include "StdMathMatrix.h"

class TResourceManager;

class TMBone
{
public:
	TIDString name;
	TMatrix4 baseTMInv;
	short parentIndex;
};

inline TArchive& operator<<(TArchive& archive, TMBone& V)
{
	if (archive.IsReading())
	{
		char buffer[32];
		archive.Serialize(buffer, 32);
		V.name = TIDString(buffer);
	}
	archive << V.baseTMInv;
	archive << V.parentIndex;
	return archive;
}

// Members are named and placed as the debug info records them. The unk spans stand for members whose types
// are not reconstructed yet, named in the comments; the members after m_dStreamSegmentRegistration
// (m_segmentLoaded at +0x584 through m_systemEmulation at +0x5c0) are not declared yet.
class TStreamManager
{
public:
	void Segment_Register(int index, int requiredSegmentBuffers);

	bool m_encounteredStreamingAssets;
	char unk004[0x558 - 0x004]; // m_dStreamableInstance, m_pMemoryPool, m_pAsyncBindingMemoryPool, m_asyncDiskReader, m_synchronousReadHeader
	TResourceManager* m_pManager;
	char unk55C[0x570 - 0x55c]; // m_loadTiming (TSegmentLoadTiming)
	bool m_streamingLastFrame;
	bool m_tripleSegmentMode;
	bool m_pauseIfPossible;
	float m_timeSinceBeginning;
	TArray<int> m_dStreamSegmentRegistration;
};

#endif
