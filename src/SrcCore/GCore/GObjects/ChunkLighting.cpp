#include "ChunkSystemHelpers.h"
#include "GO.h"
#include "StdMathTrig.h"

using namespace ChunkSystem;






TChunkLightSet::TChunkLightSet()
{ m_numLights = 0;

}

void TChunkLightSet::Update(const TVector& boundCenter, float boundRadius)
{
	static TArray<unsigned int> tempList;
	tempList.Clear();
	TGOLight::Light_GatherInRange(tempList, 1, boundCenter, boundRadius, false, false, true);

	m_numLights = 0;
	for (int i = 0; i < MMin(tempList.Length(), 4); i++)
		m_lights[m_numLights++] = tempList[i];
}
