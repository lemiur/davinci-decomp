// flags: -inline noauto
// Init calls SetRenderMatrix out of line.
#include "ViewClass.h"

ViewClass gViewManager;
TMatrix4x4 gUnitCameraMatrix;
TMatrix4x4 gUnitTransposeCameraMatrix;
TMatrix4x4 gDefaultCamera;

// Temporary accessor until the renderer interface exposes m_iZBias.
int GetRenderZBias();









TMatrix4* ViewClass::GetInverseCameraMatrix() // NONMATCHING: flag load and mask constant scheduled in reverse order
{
	if (m_Flags & 1)
	{
		m_InverseCameraMatrix.Inverse(m_LocalToCamera);

		m_Flags &= ~1U;
	}

	return &m_InverseCameraMatrix;
}


void ViewClass::SetRenderMatrix(TMatrix4x4* camMat) // NONMATCHING: needs TIF_Render_Implement::m_iZBias in StdMoviePS2.h
{
	invCameraMatrix = *camMat * gUnitCameraMatrix;

	invCameraMatrix.rx.z = -invCameraMatrix.rx.z;
	invCameraMatrix.ry.z = -invCameraMatrix.ry.z;
	invCameraMatrix.rz.z = -invCameraMatrix.rz.z;
	invCameraMatrix.rl.z = -invCameraMatrix.rl.z;




	m_ScreenMatrices.camera = camMat;
	m_ScreenMatrices.screen = invCameraMatrix * projectionMatrix[GetRenderZBias()];

	m_ScreenMatrices.clipscreen = invCameraMatrix * clipMatrix;

	m_Flags |= 1;
	m_Flags |= 2;
}

bool ViewClass::Init() // NONMATCHING: global matrix addresses reloaded before multiplication
{

	gDefaultCamera.Identity();
	gUnitCameraMatrix.Identity();

	gUnitTransposeCameraMatrix.Identity();
	gUnitTransposeCameraMatrix.rz.z = -1.0f;
	gUnitTransposeCameraMatrix.ry.y = -1.0f;

	gUnitTransposeCameraMatrix = gUnitCameraMatrix * gUnitTransposeCameraMatrix;

	gUnitTransposeCameraMatrix.rx.z = -gUnitTransposeCameraMatrix.rx.z;
	gUnitTransposeCameraMatrix.ry.z = -gUnitTransposeCameraMatrix.ry.z;
	gUnitTransposeCameraMatrix.rz.z = -gUnitTransposeCameraMatrix.rz.z;
	gUnitTransposeCameraMatrix.rl.z = -gUnitTransposeCameraMatrix.rl.z;

	gUnitCameraMatrix.rz.z = -1.0f;
	gUnitCameraMatrix.ry.y = -1.0f;


	m_Flags = 0;
	SetRenderMatrix(&gDefaultCamera);

	return true;
}

























































































































































































































void ViewClass::SetProjection(float cX1, float cX2, float cY1, float cY2, float cN, float) // NONMATCHING: needs TIF_Render_Implement::m_iZBias in StdMoviePS2.h
{

	const unsigned int farPlane = 0xffff;

	nearZ = cN;


	farZ = farPlane;
	minZ = 0.1f;
	maxZ = zMaxValue;
	centreX = centreY = 2048.0f;


	float clipX = m_ViewPort.x;
	float clipY = m_ViewPort.y;
	float clipW = m_ViewPort.w;
	float clipH = m_ViewPort.h;

	float a = 1.0f / (cX2 - cX1);
	float b = 1.0f / (cY2 - cY1);
	float c = 1.0f / (farZ - nearZ);



















	projectionMatrix[0].rx.y = 0;
	projectionMatrix[0].rx.z = 0;
	projectionMatrix[0].rx.w = 0;

	projectionMatrix[0].ry.x = 0;
	projectionMatrix[0].ry.z = 0;
	projectionMatrix[0].ry.w = 0;

	projectionMatrix[0].rz.x = 0;
	projectionMatrix[0].rz.y = 0;
	projectionMatrix[0].rz.w = 0;

	projectionMatrix[0].rl.x = 0;
	projectionMatrix[0].rl.y = 0;
	projectionMatrix[0].rl.z = 0;

	projectionMatrix[0].rx.x = nearZ * a;
	projectionMatrix[0].ry.y = 0.93333334f * -nearZ * b;
	projectionMatrix[0].rz.x = a * (cX1 + cX2);
	projectionMatrix[0].rz.y = b * (cY2 + cY1);
	projectionMatrix[0].rz.z = (-maxZ * nearZ + minZ * farZ) * c;
	projectionMatrix[0].rz.w = 1;

	projectionMatrix[0].rl.z = farZ * nearZ * (-minZ + maxZ) * c;

	projectionMatrix[0].rx.x *= clipW;
	projectionMatrix[0].ry.y *= clipH;

	unsigned int offsetX = clipW / 2 + (centreX - 320.0f + clipX);
	unsigned int offsetY = clipH / 2 + (centreY - 240.0f - clipY);

	projectionMatrix[0].rz.x += offsetX;
	projectionMatrix[0].rz.y += offsetY;



	TMatrix4x4 temp(true);
	temp.ry.y = -1.0f;

	projectionMatrixFlipY = temp * projectionMatrix[0];






	clipMatrix.Identity();
	clipMatrix.rx.x = nearZ * a;
	clipMatrix.ry.y = b * (0.93333334f * -nearZ);
	clipMatrix.rz.z = (farZ + nearZ) / (farZ - nearZ);
	clipMatrix.rl.z = -2 * (farZ * nearZ) / (farZ - nearZ);
	clipMatrix.rz.w = 1;
	clipMatrix.rl.w = 0;

	clipScreen[0].Identity();
	clipScreen[0].rx.x = clipW / nearZ;
	clipScreen[0].ry.y = clipH / nearZ;
	clipScreen[0].rz.z = (-maxZ + minZ) / 2;
	clipScreen[0].rl.Set(offsetX, offsetY, (maxZ + minZ) / 2, 1);


	for (int iMat = 1; iMat < 6; ++iMat)
	{

		float minZBiased = minZ + 20.0f * iMat;


		projectionMatrix[iMat] = projectionMatrix[0];
		clipScreen[iMat] = clipScreen[0];


		projectionMatrix[iMat].rz.z = (-maxZ * nearZ + minZBiased * farZ) * c;
		projectionMatrix[iMat].rl.z = farZ * nearZ * (-minZBiased + maxZ) * c;

		clipScreen[iMat].rz.z = (-maxZ + minZBiased) / 2;
		clipScreen[iMat].rl.Set(offsetX, offsetY, (maxZ + minZBiased) / 2, 1);
	}

	m_ScreenMatrices.clip = gUnitTransposeCameraMatrix * clipMatrix;
	m_ScreenMatrices.clipscreen = clipScreen[GetRenderZBias()];
	m_ScreenMatrices.clipProjection = gUnitTransposeCameraMatrix * projectionMatrix[GetRenderZBias()];
}
