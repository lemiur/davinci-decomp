#ifndef STDGLOBALPROJECTORLIGHT_H
#define STDGLOBALPROJECTORLIGHT_H

#include "StdColor.h"
#include "StdMathMatrix.h"
#include "StdMathPlane.h"
#include "ps2_vu0.h"

class TEResInterface;
class TFileName;

class TFastClipPlanes
{
public:
	qwd128 tplane[12];
	unsigned int TestSphere(const TMatrix4& cameraMatrix, const TVector& center, float radius, bool);
	void Set(const TPlane* pPlanes);
};

class TProjectorClipPlane
{
public:
	TFastClipPlanes m_fastClipPlane;
	TPlane m_clipPlane[6];
};

class TProjectorLightCache
{
public:
	unsigned short m_version;
	short m_numLights;
	unsigned int m_lightMask;

	TProjectorLightCache();
};






















inline TProjectorLightCache::TProjectorLightCache()
{
	m_version = 0;
	m_numLights = -1;
	m_lightMask = 0;
}

class TProjectorLight
{
public:
	TMatrix4 m_projectorMatrix;
	TMatrix4 m_viewMatrix;
	TMatrix4 m_localProjMatrix;
	TMatrix4 m_worldToCameraMatrix;
	bool m_bIsActive;
	bool m_bIsAttenuated;
	bool m_bIsStatic;
	bool m_bIsBoundToSector;
	int m_sectorID;
	bool m_bIsShadowConsidered;

	unsigned int m_dirtyFlags;
	float m_nearDist;
	float m_farDist;
	float m_clipNearDist;
	float m_clipFarDist;
	enum eProjectorType { PROJTYPE_NONE = -1, PROJTYPE_PARALLEL, PROJTYPE_SPOT, PROJTYPE_POINT };
	eProjectorType m_type;
	float m_fallOff;
	float m_aspectRatio;
	float m_xScale;
	float m_yScale;
	float m_disCamera;

	TProjectorClipPlane m_clip;
	TRGBA m_colour;
	void* m_hTexture;
	unsigned int m_index;

	bool IsProjected(TVector& center, float radius);
	void SetWorldMatrix(const TMatrix4& matrix);
	void SetViewMatrix(const TVector& orig, const TVector& target);
	void BuildPlane();
	void UpdateProjector(const TMatrix4& cameraMatrix);
	~TProjectorLight();
	TProjectorLight(const TFileName& texture, TEResInterface* resourceManager);
};

#endif
