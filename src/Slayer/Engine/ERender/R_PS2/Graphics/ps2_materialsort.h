#ifndef PS2_MATERIALSORT_H
#define PS2_MATERIALSORT_H

class TMaterial;
class TMaterialSortUnit;
class qwd128;

namespace TMaterialSortManager
{
	extern qwd128* s_alnMemPools;
	extern int s_alnCurMem;
	extern int s_localRenderGroup;
	extern int s_materialPassIdx;
	extern unsigned short s_curPalIndex;
	extern TMaterial* s_curMaterial;
	extern TMaterialSortUnit* s_activeUnit;
	TMaterialSortUnit* SetMaterial();

	inline void SetMaterial(TMaterial* material, int group)
	{
		s_localRenderGroup = group;
		s_curMaterial = material;
		s_activeUnit = 0;
		s_materialPassIdx = 0;
		s_curPalIndex = 0;
	}
}

#endif
