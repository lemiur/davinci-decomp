#ifndef PS2LIB_VIEWPORT_H
#define PS2LIB_VIEWPORT_H

#include "StdMathHomogeneousMatrix.h"

class RasterWindow
{
public:
	float m_minx, m_miny, m_maxx, m_maxy;
	int m_int4minx, m_int4miny, m_int4maxx, m_int4maxy;
	int m_scissorMinX, m_scissorMinY, m_scissorMaxX, m_scissorMaxY;
	unsigned int m_pixelMask;
	float m_heightScale;
	unsigned int m_heightShift;
};

class _PS2ViewPort
{
public:
	union
	{
		struct { float m_xoffset, m_yoffset, m_width, m_height; } rect;
		qwd128 m_big0;
	};
	union
	{
		struct
		{
			float m_minz, m_maxz;
			unsigned int pad; // DWARF: unsigned int at +0x18.
			unsigned int m_bPeepHole;
		} depth;
		qwd128 m_big1;
	};
	_PS2ViewPort() {}
	_PS2ViewPort(const _PS2ViewPort& vp) : m_big0(vp.m_big0), m_big1(vp.m_big1) {}
	_PS2ViewPort& operator=(const _PS2ViewPort& vp)
	{
		m_big0 = vp.m_big0;
		m_big1 = vp.m_big1;
		return *this;
	}
	bool operator!=(const _PS2ViewPort& vp) const
	{
		return m_big0.ul64[0] != vp.m_big0.ul64[0] || m_big0.ul64[1] != vp.m_big0.ul64[1] ||
			m_big1.ul64[0] != vp.m_big1.ul64[0] || m_big1.ul64[1] != vp.m_big1.ul64[1];
	}
};

class _ScreenMatrixData
{
public:
	union
	{
		struct
		{
			float m_zRange, m_zMin, m_zMax;
			float m_pad; // DWARF: float at +0xc.
		} depth;
		qwd128 m_qwd0;
	};
	union
	{
		struct { float m_width, m_height, m_xCentre, m_yCentre; } rect;
		qwd128 m_qwd1;
	};
	_ScreenMatrixData()
	{
		m_qwd0.ul128 = 0;
		m_qwd1.ul128 = 0;
		depth.m_pad = 0;
	}
	bool operator!=(const _ScreenMatrixData& other) const
	{
		return m_qwd0.ul64[0] != other.m_qwd0.ul64[0] || m_qwd0.ul64[1] != other.m_qwd0.ul64[1] ||
			m_qwd1.ul64[0] != other.m_qwd1.ul64[0] || m_qwd1.ul64[1] != other.m_qwd1.ul64[1];
	}
	_ScreenMatrixData& operator=(const _ScreenMatrixData& other)
	{
		m_qwd0 = other.m_qwd0;
		m_qwd1 = other.m_qwd1;
		return *this;
	}
};

class PS2ProjectionData
{
public:
	union
	{
		struct { float m_hfov, m_vfov, m_clipnearz, m_clipfarz; } frustum;
		qwd128 m_qwd1;
	};
	bool m_bIsOrthogonal;
	static float s_xaspect, s_yaspect, s_clip_zz, s_clip_wz, s_nearClip, s_farClip;

	bool operator!=(const PS2ProjectionData& other) const
	{
		return m_qwd1.ul64[0] != other.m_qwd1.ul64[0] ||
			m_qwd1.ul64[1] != other.m_qwd1.ul64[1] || m_bIsOrthogonal != other.m_bIsOrthogonal;
	}

	void Set(const PS2ProjectionData& desc)
	{
		m_qwd1.ul128 = desc.m_qwd1.ul128;
		m_bIsOrthogonal = desc.m_bIsOrthogonal;
		float scale = 1.0f / (frustum.m_clipfarz - frustum.m_clipnearz);
		if (!m_bIsOrthogonal)
		{
			s_xaspect = 1.0f / Vu0Tangent(frustum.m_hfov);
			s_yaspect = 1.0f / Vu0Tangent(frustum.m_vfov);
		}
		else
		{
			s_xaspect = 1.0f / frustum.m_hfov;
			s_yaspect = 1.0f / frustum.m_vfov;
		}
		s_clip_zz = scale * (frustum.m_clipfarz + frustum.m_clipnearz);
		s_clip_wz = scale * (-2.0f * frustum.m_clipnearz * frustum.m_clipfarz);
		s_nearClip = frustum.m_clipnearz;
		s_farClip = frustum.m_clipfarz;
	}
};

class PS2ViewPortManager
{
public:
	TMatrix4 m_invViewMtx;
	TMatrix4x4 m_viewProjMtx;
	TMatrix4x4 m_projMtx;
	unsigned int m_matrixFlags;
	float m_screenMinZ, m_screenMaxZ, m_zBias;
	_PS2ViewPort m_currentVP;
	_ScreenMatrixData m_screen;
	PS2ProjectionData m_projection;
	int m_clipperBufferIndex;
	qwd128* m_pClipperData[2];
	qwd128* m_pCurrentClipperData;
	qwd128 m_clipperData[2560];
	TMatrix4 m_viewMtxStack[16];
	TMatrix4* m_pLastViewMatrix;
	TMatrix4* m_pViewMtxStack;
	TMatrix4* m_pCurrentViewMtx;
	RasterWindow m_rasterWindow;

	void MakeScreenMatrices();
	void SetProjection(const PS2ProjectionData& projDesc);
	void SetZBias(float bias);
	void SetViewPort(const _PS2ViewPort& vpDesc);
	void SetViewPortZDepth(unsigned int bitDepth);
	void InitViewPort();
	void ResetView()
	{
		m_clipperBufferIndex = (m_clipperBufferIndex + 1) & 1;
		m_pClipperData[0] = m_clipperData;
		m_pClipperData[1] = m_clipperData + 1280;
		m_pCurrentClipperData = m_pClipperData[m_clipperBufferIndex];
		m_projection.m_qwd1.ul128 = 0;
		m_pCurrentViewMtx = m_viewMtxStack;
		m_pViewMtxStack = m_viewMtxStack;
		m_pLastViewMatrix = 0;
		m_zBias = 0;
		m_pViewMtxStack->Identity();
	}
};

// Pending g_display.m_rasterWindow and PS2Surface::m_desc in StdMoviePS2.h.
class PS2Surface;
RasterWindow* GetRasterWindow();
unsigned int SurfaceWidthField(const PS2Surface* texture);
unsigned int SurfaceHeightField(const PS2Surface* texture);

#endif
