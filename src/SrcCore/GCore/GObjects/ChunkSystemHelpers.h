#ifndef CHUNKSYSTEMHELPERS_H
#define CHUNKSYSTEMHELPERS_H

#include "StdMathVector.h"

namespace ChunkSystem
{
	// TChunkLightSet -- Up to four world lights near a chunk, by handle.
	class TChunkLightSet
	{
	public:
		TChunkLightSet();
		void Update(const TVector& boundCenter, float boundRadius);

		unsigned int m_lights[4];
		int m_numLights;
	};

	class THelpers
	{
	public:
		static TChunkLightSet* CreateNearbyLights(const TVector& position, float radius);
	};
}

#endif
