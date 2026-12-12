#ifndef PS2_FULLSCREENSHADOW_H
#define PS2_FULLSCREENSHADOW_H

#include "ps2_vu0.h"
#include "StdColor.h"
#include "ps2_renderMaterial.h"
#include "StdMathMatrix.h"

class TMaterial;

namespace TPS2Shadow
{
	struct TShadowAttributes
	{
		TMatrix4* m_pCamera;
		TVector4 m_lightPos;
		TRGBA m_shadowColor;
		unsigned int m_materialVisibility;
	};

	extern TMaterial* pShadowMaterial;
	extern TMaterial* pShadowFullScreenMaterial;
	void Init();
	void Destroy();
	qwd128* CreateShaderData(const TShadowAttributes* pMeshAttributes);
}

#endif
