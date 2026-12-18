#ifndef MESHRENDERDATA_H
#define MESHRENDERDATA_H

#include "GameAPIRender.h"
#include "StdNormal.h"

class TRTriplet
{
public:
	unsigned char dValue[3];
	unsigned char pad; // DWARF: unsigned char pad at +0x3.
};

class TVertexMatrixAssoc
{
public:
	unsigned char boneIndex[3];
	unsigned char pad; // DWARF: unsigned char pad at +0x3.
};

inline TArchive& operator<<(TArchive& archive, TVertexMatrixAssoc& V)
{
	archive.Serialize(&V, 3);
	return archive;
}

class TLayer
{
public:
	unsigned char textureColor;
	unsigned char textureAlpha;
	unsigned char useOffsetTextureCoordinate;
	unsigned char bTextureClamp;
	unsigned char textureTransformMode;
};

class TRDefMaterial
{
public:
	unsigned char depthRead;
	unsigned char depthWrite;
	unsigned char srcBlend;
	unsigned char dstBlend;
	unsigned char colorSource;
	unsigned char alphaSource;
	TLayer dTextureLayer[4];
	unsigned int flags;
	unsigned char nTextureLayer;
	unsigned char referenceAlpha;
};

class TRFVertex_Skinned
{
public:
	TVectorP position;
	TRFNormal m_normal;
	TVector2 uv;
	TRTriplet weight;
	TRTriplet index;
	TRFNormal bump_tangent;
};

class TRFVertex_Rigid
{
public:
	TVectorP position;
	TRFNormal m_normal;
	TVector2 uv;
	TColor color;
};

class TMVertex : public TRFVertex_Skinned
{
public:
	TMVertex();
};

class TMVertexRigid : public TRFVertex_Rigid
{
public:
	TMVertexRigid();
};

class TArchive;
class TPS2ColorStreamTable;
class TMeshWorld;

class TMeshLightInfo
{
public:
	int iSegment;
	int handle;
	unsigned char pcData;
	unsigned char valid;
	TColor estimate;
	int nColor;
	TColor* dColor;
	TArray<int> dMaterialCount; // DWARF: element type not recorded
	TArray<int> dVertexDataHandle; // DWARF: element type not recorded
	unsigned char ps2Initialized;
	TArray<TPS2ColorStreamTable*> dColorStream;
	~TMeshLightInfo();
};

class TMeshLightInstanceRef
{
public:
	int m_handle;
	TIDString m_meshName;
	short m_segment;
	int m_archivePos;
	unsigned char m_presentlyInMemory;
	TMeshLightInfo* m_pInfo;
};

namespace TPlatformRenderData
{
	extern int s_platform;
	extern TMeshWorld* s_pWorld;
	extern TMeshAttributes s_defaultMeshAttributes;
	extern unsigned char s_bRenderAsOjectGlow;

	int __Util_BinarySearch(TArray<TMeshLightInstanceRef>& dRef, int handle);

	void ReleaseMeshLight(TMeshLightInfo* pLight);
	int TriangleCount(const TMaterial& material);
	void InitializeRenderableData(void* handle, bool bUseBones);
	void UninitializeRenderableData(void* handle);
	void Serialize(TArchive& archive, void*& handle);
	void Delete(void*& handle);

	void PS2_InitializeRenderableData(void* handle);
	void PS2_UninitializeRenderableData(void* handle);
	void PS2_Serialize(TArchive& archive, void*& handle);
	int PS2_TriangleCount(const TMaterial& material);
	void PS2_Delete(void*& handle);
	void* PS2_BindMeshLight(int id, const TMMesh* pMesh, int iMaterial, TColor& ambientIfFail);
	void PS2_Render(const TMaterial& material, const TMeshAttributes* pAttributes, bool wireframe, const TMMesh* pMesh, int iMaterial, bool, bool bSectorMesh);
}

#endif
