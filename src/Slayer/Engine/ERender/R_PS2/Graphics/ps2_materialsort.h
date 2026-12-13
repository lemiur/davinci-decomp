#ifndef PS2_MATERIALSORT_H
#define PS2_MATERIALSORT_H

class TMaterial;
class TMaterialSortUnit;
class qwd128;

class PS2Surface;
class TProjectorPassData;
class TMaterialDescriptorData;
class TMatrix4;

typedef void (*TRenderDataFunction)(const TMaterialSortUnit*);

namespace TRenderImplementation
{
	extern TRenderDataFunction s_RenderData[9];
}

class TMaterialSortUnit
{
public:
	TRenderDataFunction m_callRenderFunction;
	TMaterial* m_Material;
	TMaterialDescriptorData* m_curDescriptor;
	TMaterialSortUnit* m_Next;
	void* m_texture;
	void* m_Attributes;
	TMatrix4* m_MatrixArray;
	void* m_renderData;
	unsigned short m_passIndex;
	unsigned short m_paletteIdx;
	unsigned int m_iMaterial;
	void* m_mesh;
	void* m_group;

	static TProjectorPassData* s_pProjectorData;

	void SetType(unsigned int type);
	void SetDescriptor(const TMaterial* pMaterial);
};

class TMaterialSortGroup
{
public:
	PS2Surface* m_Textures[4];
	unsigned short m_NumTextures;
	unsigned short m_NumUnits;
	unsigned int m_PassIndex;
	TMaterialSortUnit* m_ListHead;
	TMaterialSortUnit* m_ListTail;
	TMaterialSortGroup* m_Next;

	void Reset()
	{
		m_ListHead = m_ListTail = 0;
		m_NumTextures = 0;
		m_NumUnits = 0;
		m_Next = 0;
		m_PassIndex = 0;
	}

	TMaterialSortUnit* GetUnit(TMaterial* material);
	TMaterialSortUnit* AddUnit(TMaterialSortUnit* activeUnit, TMaterial* material, int category);
	TMaterialSortUnit* GetOpaqueUnit(TMaterial* material, int category);
	void Clear(bool);
	void Render();
	bool AddTextures(PS2Surface** textures, unsigned int numTextures);
};

class TMaterialSortGroupSurface
{
public:
	TMaterialSortGroup* m_Group;
	TMaterialSortGroupSurface* m_Next;
};

class TMaterialSortGroupSurfaceList
{
public:
	TMaterialSortGroupSurface* m_Head;
	TMaterialSortGroupSurface* m_Tail;

	bool Contain(TMaterialSortGroup* group);
	void AddGroup(TMaterialSortGroup* group);
};

class TMaterialSortCategory
{
public:
	unsigned short m_NumGroups;
	unsigned short m_bIsSortable;
	TMaterialSortGroup* m_ListHead;
	TMaterialSortGroup* m_ListTail;
	void (*m_FuncPreProcess)();
	void (*m_FuncPostProcess)();

	void Combine();
	void Render();
	TMaterialSortGroup* AddGroup(unsigned int pass, int numTextures, PS2Surface** ppTextureList);
};

class TPrevGroupMaterial
{
public:
	TMaterial* m_curMaterial;
	TMaterialSortGroup* m_curGroup;
	void* m_curTexture;
};

namespace TMaterialSortManager
{
	void Init();
	void Render(bool fastRenderStateCaching);
	TMaterialSortUnit* SetNotSortedMaterial(TMaterial* material, unsigned int category);
	extern TMaterialSortCategory mCategorys[16];
	inline void SetCategoryCallbacks(unsigned int category, void (*pre)(), void (*post)())
	{
		mCategorys[category].m_FuncPreProcess = pre;
		mCategorys[category].m_FuncPostProcess = post;
	}

	extern qwd128* s_alnMemPools;
	extern int s_alnCurMem;
	extern int s_forceCategory;
	extern int s_curCategory;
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

	extern unsigned int categoryRemapTbl[16];
	extern TMaterialSortUnit* s_curUnit;
	extern TMaterialSortGroup* s_CurGroup;
	extern TMaterialSortGroupSurface* s_curSurface;
	extern TMaterialSortGroupSurfaceList* s_CurSurfaceList;

	inline TMaterialSortGroup* GetGroup()
	{
		TMaterialSortGroup* group = s_CurGroup++;
		group->Reset();
		return group;
	}

	inline TMaterialSortGroupSurface* GetSurface()
	{
		TMaterialSortGroupSurface* surface = s_curSurface++;
		surface->m_Next = 0;
		return surface;
	}

	inline TMaterialSortUnit* GetUnit()
	{
		TMaterialSortUnit* unit = s_curUnit++;
		unit->m_Next = 0;
		unit->m_renderData = 0;
		return unit;
	}

}

// Pending PS2Surface::m_desc and m_materialSortGroupList in StdMoviePS2.h.
extern unsigned short GetSurfaceBufferSize(const PS2Surface* texture);
extern TMaterialSortGroupSurfaceList*& GetMaterialSortGroupList(PS2Surface* texture, unsigned int index);

class TColor;
// Pending CHardwareRenderDevice::Clear and PS2Surface::CacheTextureGroup in StdMoviePS2.h.
extern void ClearHardwareDevice(TColor color, bool clearColor, float depth, bool clearDepth);
extern void CacheTextureGroup(int count, PS2Surface** textures);

namespace TSFXManager
{
	extern bool s_bPostFrameFXEnabled;
}

namespace TMaterialSortManager
{


























































































	inline TMaterialSortGroupSurfaceList* GetSurfaceList()
	{
		TMaterialSortGroupSurfaceList* surfaceList = s_CurSurfaceList++;
		surfaceList->m_Head = surfaceList->m_Tail = 0;

		return surfaceList;
	}
}

#endif
