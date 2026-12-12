#include "EGlobalPolyRenderer.h"

inline TArchive& operator<<(TArchive& archive, TPolyRenderer_StripData*& pStrip)
{
	if (archive.IsReading())
		pStrip = new TPolyRenderer_StripData;
	pStrip->Serialize(archive);
	return archive;
}

inline void TPolyRenderer_MeshData::Serialize(TArchive& archive)
{
	unsigned int version = 2;
	unsigned int tech = Version_GetTech();
	archive << m_createdFromMesh;
	archive << tech;
	archive << version;
	archive.IsReading(); // QUIRK: retail calls IsReading after the version fields and discards the result.

	archive.Serialize(&m_boundCenter, 3 * sizeof(float));
	archive << m_boundRadius;
	archive << m_textureFiles;
	archive << m_strips;
}

static const TWarningCategory WARNING_POLY_RENDERER = (TWarningCategory)10;
#define CHECK_STRIP(condition, message) \
	if (!doAsserts && !(condition)) \
	{ \
		ret = false; \
		warningCallback(WARNING_POLY_RENDERER, TString("[TPolyRenderer_StripData::Invalidate] " message)); \
	}

void TPolyRenderer_StripData::Serialize(TArchive& archive)
{
	archive << m_flags;
	archive << m_textureIndex;
	archive.Serialize(&m_uvBias, sizeof(m_uvBias));
	archive.Serialize(&m_boundCenter, 3 * sizeof(float));
	archive << m_boundRadius;

	TrivialSerialize(archive, m_positions);
	TrivialSerialize(archive, m_colors);
	TrivialSerialize(archive, m_uvs);

	archive << m_breakPoints;

	archive.Serialize(m_materialName, sizeof(m_materialName));


	Invalidate(false, 0); // BUG: invalid strips can call the null warning callback.
}



bool TPolyRenderer_StripData::Invalidate(bool doAsserts, void (*warningCallback)(TWarningCategory, const TString&)) const
{
	bool ret = true;



	CHECK_STRIP(m_positions.Length() > 0, "Strip contains no verts!")

	if ((m_flags & BREAKABLE) && m_breakPoints.Length() <= 0)
		CHECK_STRIP(false, "Strip flagged as breakable but contains no break points!")

	if (!(m_flags & BREAKABLE) && m_breakPoints.Length() > 0)
		CHECK_STRIP(false, "Strip contains break points but not flagged as breakable!")

	if ((m_flags & HAS_UVS) && m_textureIndex == -1)
		CHECK_STRIP(false, "Strip flagged as having UVs but does not have a texture!")

	if (m_colors.Length() > 0)
		CHECK_STRIP(m_positions.Length() == m_colors.Length(), "Mismatch in number of colors to verts!")

	if (m_uvs.Length() > 0)
		CHECK_STRIP(m_positions.Length() == m_uvs.Length(), "Mismatch in number of uvs to verts!")



	return ret;
}

#undef CHECK_STRIP































































































































































































































































































































void* TPolyRenderer_MeshData::ResourceSerialize(TArchive& archive, int, const TFileName& filename)
{
	TPolyRenderer_MeshData* pMesh = new TPolyRenderer_MeshData;
	pMesh->Serialize(archive);
	pMesh->m_serializedFilename = filename;
	return pMesh;
}



void TPolyRenderer_MeshData::ResourceFree(void* pData) // NONMATCHING: array and filename destructors inline instead of being called
{
	TPolyRenderer_MeshData* pMesh = static_cast<TPolyRenderer_MeshData*>(pData);
	delete pMesh;
}
