#ifndef PS2_RENDERMATERIAL_H
#define PS2_RENDERMATERIAL_H

#include "StdGlobalMaterial.hpp"

class TMaterial;
class TMaterialSortUnit;
class TRGBA;
union TMaterialDataCache
{
	struct
	{
		TMaterial* m_pMaterial;
		unsigned short m_descriptorID;
		unsigned short m_paletteIdx;
	};
	struct
	{
		void* m_pTexture1;
		void* m_pTexture2;
	};
	unsigned long m_data;
};

class TPlatformMaterialDescriptorTable;
class TMaterialDescriptor;
class TPlatformRenderMaterial
{
public:
	TPlatformRenderMaterial();
	~TPlatformRenderMaterial();
	static bool ValidateDescriptor(TMaterialDescriptor* descriptor, bool forceValidate = false);
	static void ReleaseDescriptor(TMaterialDescriptor* descriptor);
	static void AddDefaultMaterial();
	static void AddDefaultDescriptor();
	static void Reset()
	{
		for (unsigned int i = 0; i < m_dynamicMaterialCount; ++i)
		{
			TMaterial& material = m_dynamicMaterialPool[i];
			material.m_flags = 0;
			material.m_category = 0;
			material.m_renderData = 0;
			material.m_renderLayer.m_numTextures = 0;
			material.m_renderLayer.m_descriptor = 0;
			material.m_renderLayer.m_dLayer[0].m_texture = 0;
		}
		m_dynamicMaterialCount = 0;
		s_lastMaterial.m_data = 0;
		s_globalControlStates = 0;
		s_pLastTexture = 0;
		s_lastProjTex.m_data = 0;
	}
	static void ResetCache()
	{
		s_pLastTexture = 0;
		s_lastMaterial.m_data = 0;
		s_lastProjTex.m_data = 0;
	}
	static bool SetShadowMaterial(const TMaterial* material);
	static TMaterial* m_globalMaterials;
	static TMaterialDescriptor* m_defaultDescriptorList;
	static TPlatformMaterialDescriptorTable* m_platformDescriptorTable;
	static void Set(const TMaterialSortUnit*, const TRGBA&, bool, bool, bool);
	static void SetMaterialDistortion(const TMaterialSortUnit*, const TRGBA&, bool, bool, bool);
	static void SetMaterialProjected(const TMaterialSortUnit*, const TRGBA&, bool, bool, bool);
	static TMaterialDataCache s_lastMaterial;
	static TMaterialDataCache s_lastProjTex;
	static void* s_pLastTexture;
	static unsigned int s_globalControlStates;
	static TMaterial* m_dynamicMaterialPool;
	static unsigned int m_dynamicMaterialCount;
};

#endif
