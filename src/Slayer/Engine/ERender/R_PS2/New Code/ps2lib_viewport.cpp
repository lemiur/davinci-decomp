#include "ps2lib_viewport.h"

float PS2ProjectionData::s_xaspect = 1;
float PS2ProjectionData::s_yaspect = 1;
float PS2ProjectionData::s_clip_zz;
float PS2ProjectionData::s_clip_wz;
float PS2ProjectionData::s_nearClip;
float PS2ProjectionData::s_farClip;
#include "ps2lib_renderstates.h"

static inline void SetScissor(const int& x1, const int& y1, const int& x2, const int& y2)
{
	IRenderState::s_pGlobalStates->SetState(2, (unsigned long)x1 | ((unsigned long)(x2 - 1) << 16) |
		((unsigned long)y1 << 32) | ((unsigned long)(y2 - 1) << 48));
}




















void PS2ViewPortManager::InitViewPort() // NONMATCHING: needs integer identity helpers in StdMathMatrix.h and StdMathHomogeneousMatrix.h
{
	m_rasterWindow.m_heightScale = 1;
	m_rasterWindow.m_heightShift = 0;

	m_screenMinZ = 1;
	m_screenMaxZ = 0;
	m_zBias = 0;

	m_matrixFlags = 0;

	m_invViewMtx.Identity();
	m_viewProjMtx.Identity();
	m_projMtx.Identity();

	m_clipperBufferIndex = 0;

	ResetView();
}



void PS2ViewPortManager::SetViewPortZDepth(unsigned int bitDepth)
{
	float newScreenMaxZ; // QUIRK: no default value for bit depths other than 16, 24 and 32.


	switch (bitDepth)
	{
	case 16:
		newScreenMaxZ = 65535;
		break;

	case 24:
	case 32:
		newScreenMaxZ = 10000000;
		break;
	}

	if (newScreenMaxZ != m_screenMaxZ)
	{
		_PS2ViewPort currentvp = m_currentVP;



		m_screenMaxZ = newScreenMaxZ;


		m_currentVP.depth.m_maxz = m_currentVP.depth.m_minz = -1.0f;


		SetViewPort(currentvp);
	}
}



void PS2ViewPortManager::SetViewPort(const _PS2ViewPort& vpDesc)
{
	if (m_currentVP != vpDesc)
	{
		float renderTargetWidth = m_rasterWindow.m_maxx - m_rasterWindow.m_minx;
		float renderTargetHeight = m_rasterWindow.m_maxy - m_rasterWindow.m_miny;
		float vpxmax = vpDesc.rect.m_xoffset + vpDesc.rect.m_width;
		float vpymax = vpDesc.rect.m_yoffset + vpDesc.rect.m_height;

		_ScreenMatrixData newScreen;




		if (vpDesc.rect.m_xoffset < 0) m_rasterWindow.m_scissorMinX = 0;
		else if (vpDesc.rect.m_xoffset > renderTargetWidth) m_rasterWindow.m_scissorMinX = (int)renderTargetWidth;
		else m_rasterWindow.m_scissorMinX = (int)vpDesc.rect.m_xoffset;

		if (vpDesc.rect.m_yoffset < 0) m_rasterWindow.m_scissorMinY = 0;
		else if (vpDesc.rect.m_yoffset > renderTargetHeight) m_rasterWindow.m_scissorMinY = (int)renderTargetHeight;
		else m_rasterWindow.m_scissorMinY = (int)vpDesc.rect.m_yoffset;

		if (vpxmax < 0) m_rasterWindow.m_scissorMaxX = 0;
		else if (vpxmax > renderTargetWidth) m_rasterWindow.m_scissorMaxX = (int)renderTargetWidth;
		else m_rasterWindow.m_scissorMaxX = (int)vpxmax;

		if (vpymax < 0) m_rasterWindow.m_scissorMaxY = 0;
		else if (vpymax > renderTargetHeight) m_rasterWindow.m_scissorMaxY = (int)renderTargetHeight;
		else m_rasterWindow.m_scissorMaxY = (int)vpymax;




		float z_Min = vpDesc.depth.m_minz * m_screenMaxZ;
		float z_Max = vpDesc.depth.m_maxz * m_screenMaxZ;

		if (z_Min > m_screenMaxZ) z_Min = m_screenMaxZ;
		if (z_Min < 0) z_Min = 0;
		if (z_Max > m_screenMaxZ) z_Max = m_screenMaxZ;
		if (z_Max < 0) z_Max = 0;


		newScreen.depth.m_zRange = z_Max - z_Min;



		newScreen.depth.m_zMin = z_Min;
		newScreen.depth.m_zMax = z_Max;



		if (vpDesc.depth.m_bPeepHole)
		{

			newScreen.rect.m_width = 0.5f * renderTargetWidth;
			newScreen.rect.m_height = 0.5f * renderTargetHeight;
			newScreen.rect.m_xCentre = 2047.96875f;
			newScreen.rect.m_yCentre = 2047.96875f;
		}

		else
		{
			newScreen.rect.m_width = 0.5f * vpDesc.rect.m_width;
			newScreen.rect.m_height = 0.5f * vpDesc.rect.m_height * m_rasterWindow.m_heightScale;
			newScreen.rect.m_xCentre = newScreen.rect.m_width + (m_rasterWindow.m_minx + vpDesc.rect.m_xoffset);
			newScreen.rect.m_yCentre = newScreen.rect.m_height + (m_rasterWindow.m_miny + vpDesc.rect.m_yoffset);
		}

		if (m_screen != newScreen)
		{
			m_screen = newScreen;

			m_matrixFlags = 7;
		}

		m_currentVP = vpDesc;

		SetScissor(m_rasterWindow.m_scissorMinX, m_rasterWindow.m_scissorMinY, m_rasterWindow.m_scissorMaxX, m_rasterWindow.m_scissorMaxY);
	}
}



void PS2ViewPortManager::SetZBias(float bias)
{
	if (m_zBias != bias)
	{
		m_zBias = bias;

		m_matrixFlags |= 7;
	}
}




































void PS2ViewPortManager::SetProjection(const PS2ProjectionData& projDesc)
{
	if (m_projection != projDesc)
	{
		m_projection.Set(projDesc);


		m_matrixFlags = 7;
	}
}



























void PS2ViewPortManager::MakeScreenMatrices()
{
	if (m_matrixFlags & 1)
	{





		float yaspect = 1.07142854f * -PS2ProjectionData::s_yaspect;






		const _ScreenMatrixData& screen = m_screen;
		m_projMtx.rx.x = screen.rect.m_width * PS2ProjectionData::s_xaspect;
		m_projMtx.ry.y = screen.rect.m_height * yaspect;

		if (m_projection.m_bIsOrthogonal)
		{

			m_projMtx.rz.x = 0;
			m_projMtx.rz.y = 0;
			m_projMtx.rz.z = screen.depth.m_zRange / (PS2ProjectionData::s_nearClip - PS2ProjectionData::s_farClip);
			m_projMtx.rz.w = 0;
			m_projMtx.rl.x = screen.rect.m_xCentre;
			m_projMtx.rl.y = screen.rect.m_yCentre;
			m_projMtx.rl.z = screen.depth.m_zRange + m_zBias / 8;
			m_projMtx.rl.w = 1;
		}
		else
		{

			m_projMtx.rz.x = screen.rect.m_xCentre;
			m_projMtx.rz.y = screen.rect.m_yCentre;
			m_projMtx.rz.z = screen.depth.m_zMin + m_zBias;
			m_projMtx.rz.w = 1;
			m_projMtx.rl.x = 0;
			m_projMtx.rl.y = 0;
			m_projMtx.rl.z = screen.depth.m_zRange;
			m_projMtx.rl.w = 0;
		}
	}


	if (m_matrixFlags & 4)
	{








































		float xScale, yScale;

		float clipZZ = PS2ProjectionData::s_clip_zz;
		float clipWZ = PS2ProjectionData::s_clip_wz;
		qwd128* pClipperData = m_pClipperData[m_clipperBufferIndex];





		xScale = 1.0f / m_screen.rect.m_width;
		yScale = 1.0f / m_screen.rect.m_height;


		pClipperData[0].fl32[0] = xScale;
		pClipperData[0].fl32[1] = yScale;
		pClipperData[0].fl32[2] = -m_projMtx.rz.x * xScale;
		pClipperData[0].fl32[3] = -m_projMtx.rz.y * yScale;
		pClipperData[1].fl32[0] = clipZZ;
		pClipperData[1].fl32[1] = clipWZ;








		pClipperData[1].fl32[2] = clipZZ;
		pClipperData[1].fl32[3] = clipWZ;
		pClipperData[2].fl32[0] = 1.0f / 1600;
		pClipperData[2].fl32[1] = 1.0f / 1600;
		pClipperData[2].fl32[2] = (1.0f / 1600) * -m_projMtx.rz.x;
		pClipperData[2].fl32[3] = (1.0f / 1600) * -m_projMtx.rz.y;



		pClipperData[3].fl32[0] = 1600;
		pClipperData[3].fl32[1] = 1600;
		pClipperData[3].fl32[2] = m_projMtx.rl.z;
		pClipperData[4].ul128 = *(u_long128*)&m_projMtx.rz;







		m_pCurrentClipperData = pClipperData;


		m_pClipperData[m_clipperBufferIndex] = pClipperData + 5;
	}

	m_matrixFlags &= ~5;
}
