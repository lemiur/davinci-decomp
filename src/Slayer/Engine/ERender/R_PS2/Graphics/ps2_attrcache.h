#ifndef PS2_ATTRCACHE_H
#define PS2_ATTRCACHE_H

#include "gamePolyRender.h"

class TProjectorLight;
class TMaterialDescriptorData;

class TMaterialPassData
{
public:
	int m_numProjectors;
	qwd128* m_pVUData;
	void* m_projTexture[2];
};

class TProjectorPassData
{
public:
	int m_numProjectors;
	TProjectorLight* m_projector[2];
	union
	{
		TMaterialDescriptorData* m_pDescriptor;
		int m_projIndex;
	};
};

namespace PS2AttrCacheSystemAPI
{
	extern qwd128 s_particleConstants[6];
	extern TProjectorPassData s_projectorData[4];
	extern int s_currentProjectorCount;
	extern int s_numProjectorPasses;

	void Init();
	qwd128* PreCacheParticleVUData(const TMatrix4* pWorldMtx, bool bIncludeConstants);
	void CacheProjectors(TProjectorLight** ppProjector);
}

#endif
