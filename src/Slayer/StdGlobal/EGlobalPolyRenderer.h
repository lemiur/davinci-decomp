#ifndef EGLOBALPOLYRENDERER_H
#define EGLOBALPOLYRENDERER_H

#include "StdArchive.h"
#include "StdSimple.h"
#include "StdString.h"
#include "StdFileName.h"
#include "StdDynArray.h"
#include "StdMathVector.h"
#include "StdColor.h"

enum EnumPolyRendererGroup { POLYRENDERER_GROUP_ALPHA = 2 };

class TPolyRenderer_MeshData
{
public:
	TString m_createdFromMesh;
	TFileName m_serializedFilename;
	TArray<TString> m_textureFiles;
	TArray<class TPolyRenderer_StripData*> m_strips;
	TVector m_boundCenter;
	float m_boundRadius;

	void Serialize(TArchive& archive);
	static void* ResourceSerialize(TArchive& archive, int, const TFileName& filename);
	static void ResourceFree(void* pData);
};
























































































































class TPolyRenderer_StripData
{
public:
	enum { HAS_UVS = 2, STATIC_STORAGE = 0x1000, BREAKABLE = 0x08000000 };

	unsigned int m_flags;
	EnumPolyRendererGroup m_renderHint;
	int m_textureIndex;
	TVector2 m_uvBias;
	char m_materialName[32];
	TVector m_boundCenter;
	float m_boundRadius;
	TArray<TVector> m_positions;
	TArray<TColor> m_colors;
	TArray<TVector2> m_uvs;
	TArray<unsigned short> m_breakPoints;

	void Serialize(TArchive& archive);
	bool Invalidate(bool doAsserts, void (*warningCallback)(TWarningCategory, const TString&)) const;

	TPolyRenderer_StripData()
		: m_flags(STATIC_STORAGE), m_renderHint(POLYRENDERER_GROUP_ALPHA), m_textureIndex(-1), m_uvBias(0, 0) {}
};

#endif
