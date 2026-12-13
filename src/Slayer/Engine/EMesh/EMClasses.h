#ifndef EMCLASSES_H
#define EMCLASSES_H

#include "GameAPIRender.h"

class TRDefIndex;
class TVector2;
class TMMaterialShadowData;

// EMesh material-processing data classes. Retail DWARF attributes these to
// C:\Slayer\DVC\Slayer\Engine\EMesh\EMClasses.cpp and EMClasses_Process.cpp;
// EMClasses.h is the shared header EMClasses.cpp's line table records.

class TMGroup // size 0x38
{
public:
	TArray<int> dTriIndices;  // +0x00 DWARF: TArray arg not recorded (unsigned short indices)
	TArray<int> dTriStrips;   // +0x0c DWARF: TArray arg not recorded; Length() is the strip count CheckDraw tests
	TArray<int> dBoneIndices; // +0x18 DWARF: TArray arg not recorded
	TRDefIndex* pDefIndex;    // +0x24
	void* hndIndex;           // +0x28
	void* hndIndexStripChain; // +0x2c
	int dmaPacketSize;        // +0x30
	int nPrim;                // +0x34
};

// Retail TU MeshRenderData.cpp. Static vertex data uploaded for a material group.
class TMeshVertexGroup // size 0x30
{
public:
	TArray<int> dVertex;      // +0x00 DWARF: TArray arg not recorded
	TArray<int> dVertexRigid; // +0x0c DWARF: TArray arg not recorded
	TVector2* dSecondaryUV;   // +0x18
	int nTotalVertex;         // +0x1c
	TArray<int> dBoneAssoc;   // +0x20 DWARF: TArray arg not recorded
	void* hndStaticVertex;    // +0x2c
};

class TMSlayerShaderMaterial : public TMaterial // size 0x104
{
public:
	TMaterialDescriptor aMaterialDescriptor; // +0x78, size 0x3c
	TArray<TMGroup*> dGroupList;              // +0xb4
	TMeshVertexGroup vertexGroup;             // +0xc0, size 0x30
	TArray<int> dTextureName;                 // +0xf0 DWARF: TArray arg not recorded (texture name strings)
	TString materialName;                     // +0xfc, char* pData string wrapper
	TMMaterialShadowData* pShadowData;        // +0x100
};

#endif
