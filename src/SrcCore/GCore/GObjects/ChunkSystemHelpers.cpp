#include "ChunkSystemHelpers.h"
#include "ObjectLightingState.h"

using namespace ChunkSystem;


































// The debug info records no local in this function; pLights is the only way found to write it.
TChunkLightSet* THelpers::CreateNearbyLights(const TVector& position, float radius)
{
	TChunkLightSet* pLights = new TChunkLightSet;
	pLights->Update(position, radius);
	return pLights;
}
