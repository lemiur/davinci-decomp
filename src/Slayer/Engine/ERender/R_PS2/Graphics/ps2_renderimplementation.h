#ifndef PS2_RENDERIMPLEMENTATION_H
#define PS2_RENDERIMPLEMENTATION_H

#include "ps2_materialsort.h"
#include "StdDynArray.h"

#include "StdOctTree.h"
#include "ps2_vu0.h"
#include "MeshRenderData_PS2.h"

// The sector pointer is declared in GameAPIRender.h. No defining header survives for its visibility nodes.
class TSplitNodeOctTreeExportData : public TOctTreeDataInterface
{
public:
	unsigned int m_materialID;
	unsigned int m_segmentID;
	unsigned char m_visiblityFlag;
	bool IsClipped() const { return m_visiblityFlag == 2; }
};

class TOctTreeVisibilityMap
{
public:
	struct TNodeTable
	{
		TSplitNodeOctTreeExportData** m_dNodes;
		unsigned int m_nNodes;
	};
	TNodeTable** m_dMaterialTable;
	unsigned int m_nMaterialTable;
	TSplitNodeOctTreeExportData* FindNode(unsigned int materialID, unsigned int segmentID) const;
};

class TPS2VertexData
{
public:
	TArray<TPS2RenderGroup*> dGroup;
};

// Pending the definition in Standard/ps2/ps2_sprmanager.h.
void* PS2SPRMem();

void RenderImplementNormalStaticMesh(const TMaterialSortUnit* unit);
void RenderImplementInstancedMesh(const TMaterialSortUnit* unit);
void RenderImplementSkinMesh(const TMaterialSortUnit* unit);
void RenderImplementSceneMesh(const TMaterialSortUnit* unit);
void RenderImplementParticle(const TMaterialSortUnit* unit);
void RenderImplementPolyRender(const TMaterialSortUnit* unit);
void RenderImplementSprite(const TMaterialSortUnit* unit);
void PS2Shadow_RenderMesh(const TMaterialSortUnit* unit);

// Pending PS2Surface::SynchroniseUploads in StdMoviePS2.h.
void SynchroniseUploads(bool wait);

namespace TRenderImplementation
{
	extern bool s_bParticleRendering;
}

#endif
