#ifndef EMCLASSES_H
#define EMCLASSES_H

#include "GameAPIRender.h"
#include "MeshRenderData.h"
#include "StdString.h"

class TRDefIndex;
class TVector2;
class TMMaterialShadowData;
class TRDefMaterial;

class TMTriStrip // size 0x14
{
public:
	TArray<unsigned short> dVertexList; // +0x00
	TRDefIndex* pDefIndex;              // +0x0c
	void* hndIndex;                     // +0x10
	TMTriStrip() : pDefIndex(0), hndIndex(0) {}
};

class TMMSHModelHeader // size 0x10
{
public:
	TString modelName;
	TArray<TString> dMeshNames;
};

inline TArchive& operator<<(TArchive& archive, TMMSHModelHeader& V)
{
	archive << V.modelName;
	archive << V.dMeshNames;
	return archive;
}

class TMMSHFileHeader // size 0x0c
{
public:
	TArray<TMMSHModelHeader> dModels;
	void Serialize(TArchive& archive);
};

class TMMSHFile // size 0x1c
{
public:
	TMMSHFileHeader Header;
	TArray<TMModel*> ModelList;
	TString errorMessage;
	void Serialize(TArchive& archive);
};

class TMGroup // size 0x38
{
public:
	TArray<unsigned short> dTriIndices; // +0x00
	TArray<TMTriStrip*> dTriStrips;     // +0x0c
	TArray<unsigned short> dBoneIndices; // +0x18 DWARF: TArray arg not recorded
	TRDefIndex* pDefIndex;    // +0x24
	void* hndIndex;           // +0x28
	void* hndIndexStripChain; // +0x2c
	int dmaPacketSize;        // +0x30
	int nPrim;                // +0x34
	~TMGroup() { ClearAndDelete(dTriStrips); if (hndIndex && dmaPacketSize) delete[] hndIndex; else hndIndex = 0; }
};

class TMeshVertexGroup // size 0x30
{
public:
	TArray<TMVertex> dVertex; // +0x00
	TArray<TMVertexRigid> dVertexRigid; // +0x0c
	TVector2* dSecondaryUV;   // +0x18
	int nTotalVertex;         // +0x1c
	TArray<TVertexMatrixAssoc> dBoneAssoc;   // +0x20
	void* hndStaticVertex;    // +0x2c
	TMeshVertexGroup();
	~TMeshVertexGroup();
};

class TMSlayerShaderMaterial : public TMaterial // size 0x104
{
public:
	TMaterialDescriptor aMaterialDescriptor; // +0x78, size 0x3c
	TArray<TMGroup*> dGroupList;              // +0xb4
	TMeshVertexGroup vertexGroup;             // +0xc0, size 0x30
	TArray<int> dTextureName;                 // +0xf0 DWARF: TArray arg not recorded
	TString materialName;                     // +0xfc, char* pData string wrapper
	TMMaterialShadowData* pShadowData;        // +0x100
};





































































































































































inline TMeshVertexGroup::TMeshVertexGroup()
{
	dSecondaryUV = 0;
	nTotalVertex = 0;
	hndStaticVertex = 0;
}
inline TMeshVertexGroup::~TMeshVertexGroup()
{
	delete[] dSecondaryUV;
}
















































































































































































































































































































































































































































inline TMMesh::TMMesh()
{
	bParticleChannel = 0;
	bAlphaChannel = 0;
	bShadowMesh = 0;
	bFullShadowMeshData = 1;
	bWarnedOnEmissions = 0;
	bDataStripped = 0;
	averageStaticLighting.Set(255, 0, 0, 0);
	m_buffersLocked = 0;
	bMaterialDescriptorFormat = 0;
	bLoadTimeConvertedToNewMaterials = 0;

	triangleCount = 0;
	relativeTexturePaths = 1;


	bPs2Format = 0;
	bUnlit = 0;
	m_noSort = -1;

	m_pModel = 0;
}

class TMNewRenderableMaterial;
extern TArray<TMNewRenderableMaterial*> s_dLegacyMaterial;

// invented name: inline helper reconstructed from the four identical remap sites in EMClasses_Process.cpp.
inline void L_RemapVertexIndex(unsigned short& index, int* dRemap, const TMeshVertexGroup& src, TMeshVertexGroup& dst)
{
	if (dRemap[index] == -1)
	{
		if (src.dVertexRigid.Length())
			dRemap[index] = dst.dVertexRigid.Add(src.dVertexRigid[index]);
		else
			dRemap[index] = dst.dVertex.Add(src.dVertex[index]);
		if (src.dBoneAssoc.Length())
			dst.dBoneAssoc.Add(src.dBoneAssoc[index]);
	}
	index = dRemap[index];
}

#endif
