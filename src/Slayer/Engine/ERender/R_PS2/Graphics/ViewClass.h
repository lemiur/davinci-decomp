#ifndef VIEWCLASS_H
#define VIEWCLASS_H

#include "StdMathHomogeneousMatrix.h"

class RenderMatrices
{
public:
	TMatrix4x4 screen;
	TMatrix4x4 clip;
	TMatrix4x4 clipscreen;
	TMatrix4x4 clipInv;
	TMatrix4x4 clipProjection;
	TMatrix4x4 camera;
	TVector4 clipPlanes[5];
};

class ViewPort
{
public:
	int x, y, w, h;










































	void Set(int view_x, int view_y, int view_w, int view_h)
	{
		x = view_x;
		y = view_y;
		w = view_w;
		h = view_h;
	}
};

class ViewClass
{
public:
	TMatrix4x4 projectionMatrix[6];
	TMatrix4x4 clipScreen[6];
	TMatrix4* m_BoneMatrices;
	TMatrix4x4 projectionMatrixFlipY;
	TMatrix4x4 clipMatrix;
	TMatrix4x4 invCameraMatrix;
	TMatrix4x4 m_PreviousScreenMatrix;
	TMatrix4 m_WorldMatrix;
	TMatrix4 m_CameraMatrix;
	TMatrix4 m_LocalToCamera;
	TMatrix4 m_InverseCameraMatrix;
	RenderMatrices m_ScreenMatrices;
	TMatrix4* mMeshWorldMatrix;
	ViewPort m_ViewPort;
	unsigned int m_Flags;
	unsigned int m_numMatrix;
	float centreX;
	float centreY;
	float nearZ;
	float farZ;
	float minZ;
	float maxZ;
	float zMaxValue;
	bool m_IsWorldID;
	bool m_IsCameraID;

	void SetProjection(float cX1, float cX2, float cY1, float cY2, float cN, float);
	bool Init();
	void SetRenderMatrix(TMatrix4x4* camMat);
	TMatrix4* GetInverseCameraMatrix();





































	~ViewClass()
	{
	}
};

extern ViewClass gViewManager;

#endif
