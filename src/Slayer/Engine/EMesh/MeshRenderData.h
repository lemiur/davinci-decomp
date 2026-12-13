#ifndef MESHRENDERDATA_H
#define MESHRENDERDATA_H

#include "GameAPIRender.h"

class TArchive;
class TMeshLightInfo;

namespace TPlatformRenderData
{
	extern int s_platform;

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
	void PS2_Render(const TMaterial& material, const TMeshAttributes* pAttributes, bool wireframe, const TMMesh* pMesh, int partialRenderData, bool bSectorMesh, bool bShadow);
}

#endif
