#ifndef EMCLASSES_H
#define EMCLASSES_H

#include "GameAPIRender.h"

class TRDefIndex;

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

class TMSlayerShaderMaterial : public TMaterial // size 0x104
{
public:
	unsigned char unk78[0x3c];   // +0x78 TMaterialDescriptor aMaterialDescriptor
	TArray<TMGroup*> dGroupList; // +0xb4
	unsigned char unkC0[0x44];   // +0xc0 TMeshVertexGroup vertexGroup; TArray dTextureName; TString materialName; TMMaterialShadowData* pShadowData
};

#endif
