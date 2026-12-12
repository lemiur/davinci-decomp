#include "GameAPIImplement.h"
#include "EngineMain.h"
#include "GameAPIScene.h"
#include "StdTimer.h"
void ShellSetFloatingPointState();
#include "ps2_vu0.h"
#include "stdMemory.h"
enum
{
	RENDER_FLAG_WIREFRAME = 1,
	RENDER_FLAG_DEPTH_WRITE = 0x400,
	RENDER_FLAG_NO_FOG = 0x4000,
	RENDER_FLAG_STATE_2 = 0x100,
	RENDER_FLAG_STATE_8 = 0x4000000,
	RENDER_FLAG_OVERRIDES = RENDER_FLAG_WIREFRAME | RENDER_FLAG_DEPTH_WRITE |
		RENDER_FLAG_NO_FOG | RENDER_FLAG_STATE_2 | RENDER_FLAG_STATE_8
};

#include "gamePolyRender.h"

static TMeshAttributes s_attributes;

static TMeshAttributes* AllocateMeshAttributes()
{
	return static_cast<TMeshAttributes*>(TMaterialSortManager::AllocateAligned(sizeof(TMeshAttributes)));


}

inline void TIF_EngineAPI_Implement::DrawScreenFilter(const TRGBA& color)
{
	Context_PushBias(0);
	TRectangle rect = gI->pRender->pState->viewport;
	gI->pRenderExt->Draw2D_Rectangle(&rect, true, color, true, 0.0f, true);
	Context_PopBias();
}










void TIF_EngineAPI_Implement::DisplayOnscreenText(localization::TText string, const TRGBA& color, int x, int y, float scale)
{
	if (gI->pEngine)
		static_cast<TIF_EngineAPI_Implement*>(gI->pEngine)->dMessage.Add(TQueueOnscreenMessage(string, color, x, y, scale));
}










void RenderFlags_Set(unsigned int flags)
{
	gI->pRender->State_PushVar(ERenderVariable(6));
	if (flags & 0x10)
		gI->pRender->State_SetVar(ERenderVariable(6), 0);
	else if (flags & 8)
		gI->pRender->State_SetVar(ERenderVariable(6), 15);
	else if (flags & 4)
		gI->pRender->State_SetVar(ERenderVariable(6), 8);
	else
		gI->pRender->State_SetVar(ERenderVariable(6), 2);

	if (flags & RENDER_FLAG_OVERRIDES)
	{
		TIF_Render* pRender = gI->pRender;

		if (flags & RENDER_FLAG_WIREFRAME)
		{
			pRender->State_PushVar(RENDER_WIREFRAME);
			pRender->State_SetVar(RENDER_WIREFRAME, true);
		}
		if (flags & RENDER_FLAG_DEPTH_WRITE)
		{
			pRender->State_PushVar(RENDER_DEPTH_WRITE);
			pRender->State_SetVar(RENDER_DEPTH_WRITE, true);
		}

		if (flags & RENDER_FLAG_NO_FOG)
		{
			pRender->State_PushVar(RENDER_FOG);
			pRender->State_SetVar(RENDER_FOG, false);
		}
		if (flags & RENDER_FLAG_STATE_2)
			pRender->State_SetVar(ERenderVariable(2), true);

		if (flags & RENDER_FLAG_STATE_8)
			pRender->State_SetVar(ERenderVariable(8), true);
	}






}
void RenderFlags_Restore(unsigned int flags)
{
	if (flags & RENDER_FLAG_OVERRIDES)
	{
		TIF_Render* pRender = gI->pRender;


		if (flags & RENDER_FLAG_WIREFRAME)
			pRender->State_PopVar(RENDER_WIREFRAME);

		if (flags & RENDER_FLAG_DEPTH_WRITE)
			pRender->State_PopVar(RENDER_DEPTH_WRITE);

		gI->pScene->noLightmaps = false;

		if (flags & RENDER_FLAG_NO_FOG)
			pRender->State_PopVar(RENDER_FOG);

		if (flags & RENDER_FLAG_STATE_2)
			pRender->State_SetVar(ERenderVariable(2), false);

		if (flags & RENDER_FLAG_STATE_8)
			pRender->State_SetVar(ERenderVariable(8), false);
	}




	gI->pRender->State_PopVar(ERenderVariable(6));
}





bool TIF_EngineAPI_Implement::Context_SetViewport(const TRectangle* rectangle)
{
	gI->pRender->View_SetViewport(rectangle);
	return true;
}
bool TIF_EngineAPI_Implement::Context_ClearDepthRect(const TRectangle& screenRect) // NONMATCHING: needs TColor construction and copy in StdColor.h
{
	TColor color; color.data = 0x01000000;
	gI->pRenderExt->Draw2D_Rectangle(&screenRect, true, color, true, 1.0f, true);
	return true;
}
bool TIF_EngineAPI_Implement::Context_GetViewParams(TContextViewInfo* infoStorage)
{
	if (!infoStorage)
		return false;

	*infoStorage = contextViewInfo;
	return true;













}


bool TIF_EngineAPI_Implement::Context_ViewParams(TContextViewInfo& info)
{
	contextViewInfo = info;

	gI->pRender->View_SetFOV(info.fov);
	gI->pRender->State_SetGamma(info.gamma, 1.0f, false);

	return true;
}

void TIF_EngineAPI_Implement::Context_DirtyParticleSynthContext()
{
	gI->pScene->m_particleSynthDirtyContext = true;
}


bool TIF_EngineAPI_Implement::Context_SetCamera(const TMatrix4& matrix, unsigned int flags) // NONMATCHING: needs inline VU0 rigid inverse in StdMathMatrix.h
{
	cameraMatrix.inverse = matrix;
	cameraMatrix.forward = InvertCameraMatrix(matrix);
	gI->pScene->m_mWorldToCamera = cameraMatrix.forward;
	gI->pRender->View_SetMatrix(0, &cameraMatrix.forward);
	cameraFlags = flags;

	Context_DirtyParticleSynthContext();

	return true;
}

bool TIF_EngineAPI_Implement::Context_SetProjectionType(TCamProjType projType)
{
	gI->pRender->View_SetProjectionType(projType);

	return true;
}

bool TIF_EngineAPI_Implement::Context_PushDepthWrite(bool enabled)
{
	gI->pRender->State_PushVar(RENDER_DEPTH_WRITE);
	gI->pRender->State_SetVar(RENDER_DEPTH_WRITE, enabled);
	return true;
}
bool TIF_EngineAPI_Implement::Context_PopDepthWrite()
{
	gI->pRender->State_PopVar(RENDER_DEPTH_WRITE);
	return true;
}


void TIF_EngineAPI_Implement::Context_DebugRenderUnloadedMesh(const TMatrix4* dMatrix, int nMatrix, TMeshModel*)
{
	for (int i = 0; i < nMatrix; ++i)
	{
		IStandard->base.pIF->pEngine->Context_RenderPrimSphere(dMatrix[i], 10.0f, TRGBA(1, 0, 1, 0), 8, 8, true, false);
	}
}
bool TIF_EngineAPI_Implement::Context_IsBrushLoaded(int brushHandle)
{
	if (brushHandle == -1)
		return false;

	return pSceneWorld->dSolid[brushHandle].m_presentlyInMemory && pSceneWorld->dSolid[brushHandle].m_pSolid;
}
bool TIF_EngineAPI_Implement::Context_Render(int brushIndex, const TMatrix4& matrix, unsigned int flags, const TRGBA& color, const TLightingDesc*) // NONMATCHING: mesh attribute copy order, pool allocation and flag restore inlining
{
	RenderFlags_Set(flags);

	TMMesh* pMesh = pSceneWorld->dSolid[brushIndex].m_pSolid;

	TVector center;
	float radius;


	Scene_MoverGetBoundSphere(brushIndex, center, radius, matrix);

	unsigned int projecorMask = 0;

	if (Scene_GetProjector(projecorMask, center, radius, -1, &pMesh->m_staticProjectorMask))
	{
		Scene_SetProjector(projecorMask);
	}
	else
		Scene_SetProjector(0);











	unsigned int old_zBias = 255;
	if (pMesh->m_noSort < 0)
		pMesh->m_noSort = TPlatformRenderData::IsNoSortMaterial(pMesh, 0);


	if (pMesh->m_noSort > 0)
	{
		unsigned int bias = 0;

		gI->GetRender()->State_GetVar(RENDER_Z_BIAS, &bias);

		gI->GetRender()->State_SetVar(RENDER_Z_BIAS, bias + 1);

		old_zBias = bias;
	}


	unsigned char dataToLoad = TPlatformRenderData::GetPS2DataUploadFlags(pMesh, 0, 0, -1, 0);
	TMeshAttributes* pMeshAttributes = AllocateMeshAttributes();

	*pMeshAttributes = s_attributes;


	pMeshAttributes->m_pShaderData = PS2AttrCacheSystemAPI::PreCacheVUData(dataToLoad | 0x80000000, &matrix, 1.0f,
		0, 0, &matrix.rl, &matrix, 478, 0, 0);

	gI->GetRender()->Mgr_GetPolyProfile(&gI->pScene->profile.other, true);
	pMeshAttributes->m_ambient = color;

	if (color.a != 1.0f)
	{
		void* store[256];

		for (int i = 0; i < pMesh->m_dMaterial.Length(); ++i)
		{
			TMaterialRenderLayer& layer = pMesh->m_dMaterial[i].m_renderLayer;
			store[i] = layer.m_descriptor;
			layer.m_descriptor = m_materialHandleBlendable[pMesh->m_materialManager.m_dDescriptor[layer.m_indexDescriptor].m_type];
		}
		TPlatformRenderData::Generic_Render(pMesh, 0, pMeshAttributes, (flags & RENDER_FLAG_WIREFRAME) != 0, -1, 0, false, 0);

		for (int i = 0; i < pMesh->m_dMaterial.Length(); ++i)
			pMesh->m_dMaterial[i].m_renderLayer.m_descriptor = store[i];
	}
	else
		TPlatformRenderData::Generic_Render(pMesh, 0, pMeshAttributes, (flags & RENDER_FLAG_WIREFRAME) != 0, -1, 0, false, 0);

	Scene_SetProjector(0);

	gI->GetRender()->Mgr_GetPolyProfile(&gI->pScene->profile.scene, true);

	RenderFlags_Restore(flags);

	if (old_zBias != 255)
		gI->GetRender()->State_SetVar(RENDER_Z_BIAS, old_zBias);
	return true;

}




bool TIF_EngineAPI_Implement::Context_BeginSimpleShadowRendering() { return false; }



void TIF_EngineAPI_Implement::Context_EndSimpleShadowRendering(float) {}





bool TIF_EngineAPI_Implement::Context_BeginShadowRendering() { return false; }



void TIF_EngineAPI_Implement::Context_EndShadowRendering(float) {}



















#include "SceneMeshModelInstance.h"
#include "EGlobalMeshRenderTypes.h"
#include "StdMathTrig.h"
bool TIF_EngineAPI_Implement::Context_SimpleShadowRender(TMeshModelInterface*, const TMatrix4&, bool) { return true; }


bool TIF_EngineAPI_Implement::Context_ShadowRender(TMeshModelInterface* obj, const TVector& shadowLocation, const TVector& objectCenter, float objRadius, bool fStencilShadows, bool renderVolumes, bool renderWireframe) // NONMATCHING: needs inline vector division and plane math in StdMathVector.h
{




	if (renderWireframe)
	{
		gI->GetRender()->State_PushVar(RENDER_WIREFRAME);
		gI->GetRender()->State_SetVar(RENDER_WIREFRAME, 1);
	}

	const TVector& camera = cameraMatrix.inverse.rl;
	bool considerCameraInside = false;
	if ((camera - objectCenter).LengthSquared() <= objRadius * objRadius)
	{
		considerCameraInside = true;
	}
	else
	{
		TPlane spherePlane;

		spherePlane.n = Normal(objectCenter - shadowLocation);
		spherePlane.d = Dot(spherePlane.n, objectCenter);
		float cameraDistance = spherePlane * camera;
		if (cameraDistance >= -objRadius)
		{




			TVector lightToCamera = Normal(shadowLocation - camera);
			float dot = Dot(spherePlane.n, lightToCamera);
			if (dot != 0)
			{
				float lightDistance = spherePlane * shadowLocation;
				TVector pointOnPlane = shadowLocation - lightToCamera * (lightDistance / dot);
				if (MAbs(spherePlane * pointOnPlane) > 1.0f ||
					(pointOnPlane - objectCenter).LengthSquared() <= objRadius * objRadius)
				{
					considerCameraInside = true;
				}
			}
			else
			{
				considerCameraInside = true;
			}
		}
	}

	bool status = false;

	if (fStencilShadows)
	{


		TMeshModelInstance* pInst = static_cast<TMeshModelInstance*>(obj->m_pEngineInstance);
		if (pInst)
		{
			TMeshModel* pMeshModel = pInst->pTemplate;
			for (int i = pMeshModel->QueryMeshCount() - 1; i >= 0; --i)
			{
				if (pMeshModel->QueryMesh(i)->bShadowMesh)
				{
					pInst->RenderAsShadow(i, camera, shadowLocation, renderVolumes, considerCameraInside, cameraMatrix.forward);
					status = true;
					break;
				}
			}
		}
	}
	if (renderWireframe)
		gI->GetRender()->State_PopVar(RENDER_WIREFRAME);
	return status;

}

void TIF_EngineAPI_Implement::Context_PushZBias(int value)
{
	gI->pRender->State_PushVar(RENDER_Z_BIAS);
	gI->pRender->State_SetVar(RENDER_Z_BIAS, value);
}



void TIF_EngineAPI_Implement::Context_PopZBias() { gI->pRender->State_PopVar(RENDER_Z_BIAS); }



void TIF_EngineAPI_Implement::Context_SetZBias(int value) { gI->pRender->State_SetVar(RENDER_Z_BIAS, value); }
















































bool TIF_EngineAPI_Implement::Context_ShadowFade(bool, float) { return true; }




bool TIF_EngineAPI_Implement::Context_FrameBegin(bool clearBuffer, TRGBA* pClearColor)
{
	gI->pScene->ProfileClear();

	validRenderState = true;
	if (clearBuffer)
		Context_BufferClear(true, true, pClearColor);
	gI->pRender->Buffer_FrameBegin(true);



	return true;
}


bool TIF_EngineAPI_Implement::Context_InterruptFrameEnd(bool show, int)
{
	if (show) gI->pRender->Buffer_Swap();

	validRenderState = false;

	return true;
}


bool TIF_EngineAPI_Implement::Context_FrameEnd(bool show, int) // NONMATCHING: needs TColor copy and instance GetClocks in StdTimer.h
{

	if (gI->pRenderExt)
	{
		for (int i = 0; i < dMessage.Length(); ++i)
		{
			gI->pRenderExt->Font_DrawString(dMessage[i].x, dMessage[i].y, dMessage[i].string.UnicodeString(), dMessage[i].color, dMessage[i].scale, dMessage[i].scale, -1, 0.0f);






		}
	}
	dMessage.Clear();

	Context_FlushFilters();

	gI->pRender->Buffer_FrameEnd(&gI->pScene->profile.texture, true);
































	bool status = true;
	if (show && !blockBufferSwap)
		status = gI->pRender->Buffer_Swap();
	TSceneLights::EndFrame();

	swapTimer = gI->pTimer->GetClocks();
	validRenderState = false;


	ShellSetFloatingPointState();









	MeshModel_Timers(0, true);


	return status;
}
bool TIF_EngineAPI_Implement::Context_BufferClear(bool backBuffer, bool depthBuffer, TRGBA* pClearColor) // NONMATCHING: needs TColor channels and copy in StdColor.h
{
	TColor color;
	if (pClearColor)
		color = *pClearColor;
	else
		color.data = 0xff000000;
	gI->pRender->Buffer_Clear(backBuffer, depthBuffer, color, false);
	return true;
}
bool TIF_EngineAPI_Implement::Context_GetProfileInfo(TProfileSystem* pDst)
{
	gI->pScene->ProfileGet(pDst);
	return true;
}
bool TIF_EngineAPI_Implement::Context_ScreenCapture(const TString&, bool, bool, int)
{
	int width;
	int height;


	gI->pRender->Buffer_Capture(width, height);
































































	return true;
}














bool TIF_EngineAPI_Implement::Context_RenderPrimSphere(const TMatrix4& matrix, float radius, const TRGBA& color, int nCross, int nRadial, bool wireframe, bool ignoreZbuffer) // NONMATCHING: needs inline VU0 scaling and TColor channel storage
{
	gI->GetRender()->State_PushVar(RENDER_DEPTH_WRITE);



	gI->GetRender()->State_SetVar(RENDER_DEPTH_WRITE, 1);


	TRDefVertex* pDefVertex = TRDefVertex::GenerateTemporary((nCross + 1) * nRadial, (nCross + 1) * nRadial, 0, 0, 0);
	TVector* pSetVector = pDefVertex->GetVector();
	TRFVertex* pSetVertex = static_cast<TRFVertex*>(pDefVertex->GetVertex());

	TRDefIndex* pDefIndex = TRDefIndex::GenerateTemporary(nCross * nRadial * 4, 0, 2, 0);
	unsigned short* pSetIndex = pDefIndex->GetIndex();

	for (int i = 0; i < pDefVertex->nVertex; ++i)
		pSetVertex[i].iVector = i;

	TMaterial* material;
	if (ignoreZbuffer)
		material = gI->GetRender()->GetDefaultMaterial(EDefaultMaterial(6));
	else
		material = gI->GetRender()->GetDefaultMaterial(EDefaultMaterial(0));

	int i, j;
	int iVector = 0;
	for (i = 0; i <= nCross; ++i)
	{
		float angleV = -1.57079637f + 3.14159274f * (float(i) / nCross);

		float sinV = Vu0Sine(angleV);
		float cosV = Vu0Cosine(angleV);

		for (j = 0; j < nRadial; ++j)
		{
			float angleH = 6.28318548f * (float(j) / nRadial);

			float sinH = Vu0Sine(angleH);
			float cosH = Vu0Cosine(angleH);

			TVector* pDst = &pSetVector[iVector++];
			pDst->Set(cosV * cosH, sinV, cosV * sinH);

			*pDst *= radius;
		}
	}

	gI->GetRender()->State_PushVar(RENDER_WIREFRAME);
	gI->GetRender()->View_PushMatrix(1);
	gI->GetRender()->State_SetVar(RENDER_WIREFRAME, wireframe);
	gI->GetRender()->View_SetMatrix(1, &matrix);

	int iIndex = 0;
	for (i = 0; i < nCross; ++i)
	{
		for (j = 0; j < nRadial; ++j)
		{
			int add1 = j == nRadial - 1 ? 1 - nRadial : 1;
			*pSetIndex++ = iIndex + j;
			*pSetIndex++ = iIndex + j + add1;
			*pSetIndex++ = iIndex + j + add1 + nRadial;
			*pSetIndex++ = iIndex + j + nRadial;
		}
		iIndex += nRadial;
	}


	gI->GetRender()->State_PushVar(RENDER_FOG);
	gI->GetRender()->State_SetVar(RENDER_FOG, 0);

	gI->GetRender()->SetRender_Vertex(*pDefVertex);
	gI->GetRender()->SetRender_ReferenceValue(color);

	gI->GetRender()->SetRenderMaterial(material, -1);

	gI->GetRender()->Render(*pDefIndex, 0, -1, -1);

	gI->GetRender()->State_PopVar(RENDER_FOG);

	gI->GetRender()->View_PopMatrix(1);
	gI->GetRender()->State_PopVar(RENDER_WIREFRAME);
	gI->GetRender()->State_PopVar(RENDER_DEPTH_WRITE);
	return true;
}

bool TIF_EngineAPI_Implement::Context_RenderPrimBox(const TMatrix4& matrix, float dx, float dy, float dz, const TRGBA& color, bool wireframe, bool ignoreZbuffer) // NONMATCHING: needs TColor channel storage in StdColor.h
{
	TRDefVertex* pDefVertex = TRDefVertex::GenerateTemporary(8, 8, 0, 0, 0);
	TVector* pSetVector = pDefVertex->GetVector();
	TRFVertex* pSetVertex = static_cast<TRFVertex*>(pDefVertex->GetVertex());

	TRDefIndex* pDefIndex = TRDefIndex::GenerateTemporary(24, 0, 2, 0);
	unsigned short* pSetIndex = pDefIndex->GetIndex();





	TMaterial* material = gI->GetRender()->GetDefaultMaterial(EDefaultMaterial(ignoreZbuffer ? 6 : 0));

	static unsigned short table[6][4] =
	{
		{ 0, 2, 3, 1 },
		{ 1, 3, 7, 5 },
		{ 5, 7, 6, 4 },
		{ 4, 6, 2, 0 },
		{ 2, 6, 7, 3 },
		{ 4, 0, 1, 5 }
	};

	for (int i = 0; i < 8; ++i)
		pSetVertex[i].iVector = i;

	for (int i = 0; i < 6; ++i)
		for (int j = 0; j < 4; ++j)
			pSetIndex[i * 4 + j] = table[i][3 - j];



	dx *= 0.5f;
	dy *= 0.5f;
	dz *= 0.5f;

	pSetVector[0].Set(-dx, -dy, -dz);
	pSetVector[1].Set(dx, -dy, -dz);
	pSetVector[2].Set(-dx, dy, -dz);
	pSetVector[3].Set(dx, dy, -dz);
	pSetVector[4].Set(-dx, -dy, dz);
	pSetVector[5].Set(dx, -dy, dz);
	pSetVector[6].Set(-dx, dy, dz);
	pSetVector[7].Set(dx, dy, dz);

	gI->GetRender()->State_PushVar(RENDER_WIREFRAME);
	gI->GetRender()->View_PushMatrix(1);
	gI->GetRender()->State_SetVar(RENDER_WIREFRAME, wireframe);
	gI->GetRender()->View_SetMatrix(1, &matrix);

	gI->GetRender()->State_PushVar(RENDER_FOG);
	gI->GetRender()->State_SetVar(RENDER_FOG, 0);

	gI->GetRender()->SetRender_Vertex(*pDefVertex);
	gI->GetRender()->SetRender_ReferenceValue(color);

	gI->GetRender()->SetRenderMaterial(material, -1);

	gI->GetRender()->Render(*pDefIndex, 0, -1, -1);

	gI->GetRender()->State_PopVar(RENDER_FOG);

	gI->GetRender()->View_PopMatrix(1);
	gI->GetRender()->State_PopVar(RENDER_WIREFRAME);
	return true;
}


bool TIF_EngineAPI_Implement::Context_RenderPrimLine(const TMatrix4&, const TVector& p1, const TVector& p2, float thickness, const TRGBA& color, bool ignoreZbuffer) // NONMATCHING: needs inline VU0 cross, normalize and matrix identity in Standard math
{
	if (color.a < 1.0f)
	{
		gI->GetRender()->State_PushVar(RENDER_DEPTH_WRITE);
		gI->GetRender()->State_SetVar(RENDER_DEPTH_WRITE, 1);
	}



	TVector p = (p1 + p2) * 0.5f; // QUIRK: the midpoint is computed but the cylinder starts at p1.

	TVector fwd = p2 - p1;
	float len = fwd.Normalize();

	TVector up(0, 1, 0);

	TVector right = Cross(up, fwd);
	if (!right.LengthSquared())
		right.Set(0.1f, 0, 0);

	up = Cross(fwd, right);

	up.Normalize();
	right.Normalize();

	TMatrix4 mat;

	mat.rx = right;
	mat.ry = fwd;
	mat.rz = up;

	gI->GetRender()->State_PushVar(RENDER_FOG);
	gI->GetRender()->State_SetVar(RENDER_FOG, 0);

	mat.rl = p1;
	Context_RenderPrimCylinder(mat, 0.9f * thickness, len, color, 2, 4, false, ignoreZbuffer, true);

	mat.Identity();

	mat.rl = p1;
	Context_RenderPrimSphere(mat, thickness, color, 4, 4, false, ignoreZbuffer);

	mat.rl = p2;
	Context_RenderPrimSphere(mat, thickness, color, 4, 4, false, ignoreZbuffer);

	if (color.a < 1.0f)
		gI->GetRender()->State_PopVar(RENDER_DEPTH_WRITE);

	gI->GetRender()->State_PopVar(RENDER_FOG);

	return true;
}


bool TIF_EngineAPI_Implement::Context_RenderPrimCylinder(const TMatrix4& matrix, float radius, float height, const TRGBA& color, int nCross, int nRadial, bool wireframe, bool ignoreZbuffer, bool backfaceCulling) // NONMATCHING: needs TColor channel storage in StdColor.h
{





	int nVertex = nCross * nRadial;

	TRDefVertex* pDefVertex = TRDefVertex::GenerateTemporary(nVertex, nVertex, 0, 0, 0);
	TVector* pSetVector = pDefVertex->GetVector();
	TRFVertex* pSetVertex = static_cast<TRFVertex*>(pDefVertex->GetVertex());



	TRDefIndex* pDefIndex = TRDefIndex::GenerateTemporary(((nCross - 1) * nRadial + nRadial - 2) * 6, 0, 1, 0);
	unsigned short* pSetIndex = pDefIndex->GetIndex();

	TMaterial* material;
	if (backfaceCulling)
	{
		if (ignoreZbuffer)
			material = gI->GetRender()->GetDefaultMaterial(EDefaultMaterial(2));
		else
			material = gI->GetRender()->GetDefaultMaterial(EDefaultMaterial(0));
	}
	else
		material = gI->GetRender()->GetDefaultMaterial(EDefaultMaterial(ignoreZbuffer ? 6 : 4));


	for (int i = 0; i < nVertex; ++i)
		pSetVertex[i].iVector = i;


	int i, j;
	int iVector = 0;

	float crossHeight = height / (nCross - 1);

	for (i = 0; i <= nCross - 1; ++i)
	{
		float y = i * crossHeight;

		for (j = 0; j < nRadial; ++j)
		{
			float angleH = 6.28318548f * (float(j) / nRadial);

			TVector* pDst = &pSetVector[iVector++];
			pDst->Set(Vu0Cosine(angleH) * radius, y, Vu0Sine(angleH) * radius);
		}
	}





	gI->GetRender()->State_PushVar(RENDER_WIREFRAME);
	gI->GetRender()->View_PushMatrix(1);
	gI->GetRender()->State_SetVar(RENDER_WIREFRAME, wireframe);
	gI->GetRender()->View_SetMatrix(1, &matrix);

	gI->GetRender()->SetRender_Vertex(*pDefVertex);

	gI->GetRender()->SetRenderMaterial(material, 0);

	gI->GetRender()->SetRender_ReferenceValue(color);


	int iIndex = 0;
	for (i = 0; i < nCross - 1; ++i)
	{
		for (j = 0; j < nRadial; ++j)
		{
			int next = j == nRadial - 1 ? 1 - nRadial : 1;

			*pSetIndex++ = iIndex + j;
			*pSetIndex++ = iIndex + j + next;
			*pSetIndex++ = iIndex + j + next + nRadial;

			*pSetIndex++ = iIndex + j;
			*pSetIndex++ = iIndex + j + next + nRadial;
			*pSetIndex++ = iIndex + j + nRadial;
		}
		iIndex += nRadial;
	}


	for (i = 0; i < nRadial - 2; ++i)
	{
		*pSetIndex++ = 0;
		*pSetIndex++ = i + 2;
		*pSetIndex++ = i + 1;
	}


	for (i = 0; i < nRadial - 2; ++i)
	{
		*pSetIndex++ = iIndex;
		*pSetIndex++ = iIndex + i + 1;
		*pSetIndex++ = iIndex + i + 2;
	}
	gI->GetRender()->State_PushVar(RENDER_FOG);
	gI->GetRender()->State_SetVar(RENDER_FOG, 0);

	gI->GetRender()->Render(*pDefIndex, 0, -1, -1);

	gI->GetRender()->State_PopVar(RENDER_FOG);

	gI->GetRender()->View_PopMatrix(1);
	gI->GetRender()->State_PopVar(RENDER_WIREFRAME);

	return true;
}
bool TIF_EngineAPI_Implement::Context_RenderPrimList(const TMatrix4& matrix, TArray<TVector>& dPoint, unsigned int type, const TRGBA& color, bool screenspace, bool ignoreZbuffer) // NONMATCHING: needs TColor channel storage in StdColor.h
{
	TRDefVertex* pDefVertex = TRDefVertex::GenerateTemporary(dPoint.Length(), dPoint.Length(), 0, 0, 0);
	TVector* pSetVector = pDefVertex->GetVector();
	TRFVertex* pSetVertex = static_cast<TRFVertex*>(pDefVertex->GetVertex());

	unsigned int primitive;
	switch (type)
	{
	case 0: primitive = 6; break;
	case 1: primitive = 3; break;
	case 2: primitive = 5; break;
	}
	TRDefIndex* pDefIndex = TRDefIndex::GenerateTemporary(dPoint.Length(), 0, primitive, 0);
	unsigned short* pSetIndex = pDefIndex->GetIndex();

	MemCpy(pSetVector, dPoint.Begin(), dPoint.Length() * sizeof(TVector));
	if (screenspace)
	{
		for (int i = 0; i < dPoint.Length(); ++i)
			pSetVector[i].z = 0;
	}

	for (unsigned short i = 0; i < dPoint.Length(); ++i)
	{
		pSetIndex[i] = i;
		pSetVertex[i].iVector = i;
	}




	TMaterial* material = gI->GetRender()->GetDefaultMaterial(EDefaultMaterial(ignoreZbuffer ? 2 : 0));

	gI->GetRender()->State_PushVar(RENDER_FOG);
	gI->GetRender()->State_SetVar(RENDER_FOG, 0);

	gI->GetRender()->View_PushMatrix(1);
	gI->GetRender()->View_SetMatrix(1, &matrix);

	gI->GetRender()->SetRender_Vertex(*pDefVertex);
	gI->GetRender()->SetRender_ReferenceValue(color);

	gI->GetRender()->SetRenderMaterial(material, -1);

	gI->GetRender()->Render(*pDefIndex, 0, -1, -1);

	gI->GetRender()->View_PopMatrix(1);

	gI->GetRender()->State_PopVar(RENDER_FOG);

	return true;
}
TArray<TSectorStatus*>* TIF_EngineAPI_Implement::Context_GetSectorInfo(int fromSector)
{
	TMeshWorld* pWorld = pSceneWorld;

	TArray<TSectorStatus*>* pArray = TPortalize::AllocateArray();
	int iSector = fromSector;
	if (iSector == -1)
		iSector = gI->pCollision->QuerySector(cameraMatrix.inverse.rl);
	pWorld->QuerySectorRenderInfo(iSector, *pArray, cameraMatrix, 0);
	if (!pArray->Length())
	{
		TPortalize::FreeArray(pArray);
		return 0;
	}
	return pArray;
}
TArray<TSectorStatus*>* TIF_EngineAPI_Implement::Context_GetSectorInfo(TSectorStatus* pInitialCondition)
{
	TMeshWorld* pWorld = pSceneWorld;

	if (!pInitialCondition)


		return 0;


	TArray<TSectorStatus*>* pArray = TPortalize::AllocateArray();


	pWorld->QuerySectorRenderInfo(pInitialCondition->iRenderSector, *pArray, cameraMatrix, pInitialCondition);
	return pArray;
}
bool TIF_EngineAPI_Implement::Context_FreeSectorStatus(TSectorStatus* pStatus)
{
	TPortalize::Free(pStatus);
	return true;
}
void TIF_EngineAPI_Implement::Context_FreeSectorInfo(TArray<TSectorStatus*>* dStatus)
{
	for (int i = 0; i < dStatus->Length(); ++i)
		TPortalize::Free((*dStatus)[i]);
	TPortalize::FreeArray(dStatus);
}

TSectorStatus* TIF_EngineAPI_Implement::Context_GetReflectionVisible(TSectorStatus* pStatus, TReflectionInfo* pRefInfo)
{
	return pSceneWorld->QueryReflectionVisible(pStatus, pRefInfo, cameraMatrix);
}































bool TIF_EngineAPI_Implement::Context_DrawReflectionOverlay(int, int) { return true; }
bool TIF_EngineAPI_Implement::Context_PushClippingPlane(int idx, const TPlane* pData)
{

	while (idx >= dPlaneStack.Length())
		dPlaneStack.Add(new TPlaneStack);

	TPlaneStack::TItem item;
	item.isNull = pData == 0;
	if (pData)
		item.plane = *pData;


	dPlaneStack[idx]->dPlane.Add(item);

	return gI->pRender->View_SetCustomClipPlane(idx, pData);
}
bool TIF_EngineAPI_Implement::Context_PopClippingPlane(int idx) // NONMATCHING: Erase argument evaluation and clip reset have different line rows
{
	TPlaneStack* stack = dPlaneStack[idx];
	stack->dPlane.Erase(stack->dPlane.End() - 1, stack->dPlane.End());
	if (stack->dPlane.Length())
	{
		if (!stack->dPlane[stack->dPlane.Length() - 1].isNull)
		{

			return gI->pRender->View_SetCustomClipPlane(idx, &stack->dPlane[stack->dPlane.Length() - 1].plane);
		}
		return gI->pRender->View_SetCustomClipPlane(idx, 0);
	}

	return gI->pRender->View_SetCustomClipPlane(idx, 0);
}
bool TIF_EngineAPI_Implement::Context_SetSectorStatus(TSectorStatus* pData)
{

	pSceneWorld->SetSectorRenderInfo(contextViewInfo, pData);
	Context_DirtyParticleSynthContext();

	return true;
}

bool TIF_EngineAPI_Implement::Context_EnablePortal(int id, bool enabled)
{
	if (!pSceneWorld)
		return false;

	pSceneWorld->EnablePortal(id, enabled);
	return true;
}
bool TIF_EngineAPI_Implement::Context_SectorRender(int idx, unsigned int flags, bool renderOpaques, bool renderAlphas, bool renderShadowReceiver) // NONMATCHING: projector material passes and mesh attribute copy inlining
{

	TMeshWorld* pWorld = pSceneWorld;



	if (renderOpaques)
		pWorld->ComputeSectorMaterialVisibility(idx);

	if (!pWorld->dSector[idx].m_presentlyInMemory)
		flags |= RENDER_FLAG_WIREFRAME;


	if (!pWorld->MaterialsVisible())
		return true;

	TMMeshSector* pSector = pWorld->dSector[idx].m_pSector;

	int partialRender;
	int iStart, count;
	if (renderAlphas)
	{
		iStart = pSector->m_nOpaqueMaterial;
		count = pSector->m_dMaterial.Length() - iStart;
	}
	else
	{
		iStart = 0;
		count = pSector->m_nOpaqueMaterial;
	}

	gI->GetRender()->State_SetVar(RENDER_Z_BIAS, 0);

	if (count)
	{
		partialRender = iStart + ((iStart + count) << 16);
		RenderFlags_Set(flags);
		if (!pSector)
			return false;






		unsigned char sectorLayerMaterialTest[512];
		unsigned char sectorNoProjectorMaterialTest[512];


		MemSet(sectorLayerMaterialTest, 0, sizeof(sectorLayerMaterialTest));

		MemSet(sectorNoProjectorMaterialTest, 0, sizeof(sectorNoProjectorMaterialTest));
		TMMesh* pMesh = pSector;
		bool noSortPresent = false;
		for (unsigned int i = 0; i < pMesh->m_dMaterial.Length(); ++i)
		{
			if (pMesh->m_dMaterial[i].m_flags & 0x1000)
			{
				noSortPresent = true;
				sectorLayerMaterialTest[i] = 1;
			}
			else
				sectorNoProjectorMaterialTest[i] = 1;
		}

		gI->GetRender()->Mgr_GetPolyProfile(&gI->pScene->profile.other, true);

		TMeshAttributes* pMeshAttributes;










		unsigned int index = 0;
		while (index < pMesh->m_dMaterial.Length())
		{
			unsigned char sectorMaterialTest[512];
			MemSet(sectorMaterialTest, 0, sizeof(sectorMaterialTest));
			unsigned char* pSectorMaterialTest = 0;
			unsigned int lightMask = 0;

			if (Scene_IsProjectorActive() && pSector->m_ProjectorLighting)
			{
				unsigned int j;
				for (j = index; j < pMesh->m_dMaterial.Length(); ++j)
				{
					TMaterial& material = pMesh->m_dMaterial[j];
					bool draw;
					if (renderShadowReceiver)
						draw = (material.m_flags & 8) != 0;
					else
						draw = (material.m_flags & 8) == 0;

					if (!(material.m_flags & 0x1000) && material.m_bIsVisible && draw)
					{
						if (j == index)
							lightMask = pSector->m_ProjectorLighting[j];
						else if (lightMask != pSector->m_ProjectorLighting[j])
							break;

						pSectorMaterialTest = sectorMaterialTest;
						sectorMaterialTest[j] = 1;
					}
				}
				index = j;
			}
			else
			{
				pSectorMaterialTest = sectorNoProjectorMaterialTest;
				index = pMesh->m_dMaterial.Length() + 1;
			}

			if (!pSectorMaterialTest)
				continue;

			gSceneProjectorMgrPtr->SetProjector(lightMask);

			unsigned char dataToLoad = TPlatformRenderData::GetPS2DataUploadFlags(pMesh, 0, 0, -1, pSectorMaterialTest);

			pMeshAttributes = AllocateMeshAttributes();
			*pMeshAttributes = s_attributes;
			pMeshAttributes->m_pShaderData = PS2AttrCacheSystemAPI::PreCacheVUData(dataToLoad | 0x80000000, 0, 1.0f, 0, 0, 0, 0, 478, 0, 0);

			TPlatformRenderData::Generic_Render(pMesh, 0, pMeshAttributes, (flags & RENDER_FLAG_WIREFRAME) != 0, -1, partialRender, true, pSectorMaterialTest);

			gSceneProjectorMgrPtr->SetProjector(0);
		}






		if (noSortPresent)
		{

			gI->GetRender()->State_SetVar(RENDER_Z_BIAS, 1);




			unsigned int index = 0;
			while (index < pMesh->m_dMaterial.Length())
			{
				unsigned char sectorMaterialTest[512];
				MemSet(sectorMaterialTest, 0, sizeof(sectorMaterialTest));
				unsigned char* pSectorMaterialTest = 0;
				unsigned int lightMask = 0;

				if (Scene_IsProjectorActive() && pSector->m_ProjectorLighting)
				{
					unsigned int j;
					for (j = index; j < pMesh->m_dMaterial.Length(); ++j)
					{
						TMaterial& material = pMesh->m_dMaterial[j];
						bool draw;
						if (renderShadowReceiver)
							draw = (material.m_flags & 8) != 0;
						else
							draw = (material.m_flags & 8) == 0;

						if ((material.m_flags & 0x1000) && material.m_bIsVisible && draw)
						{
							if (j == index)
								lightMask = pSector->m_ProjectorLighting[j];
							else if (lightMask != pSector->m_ProjectorLighting[j])
								break;

							pSectorMaterialTest = sectorMaterialTest;
							sectorMaterialTest[j] = 1;
						}
					}
					index = j;
				}
				else
				{
					pSectorMaterialTest = sectorLayerMaterialTest;
					index = pMesh->m_dMaterial.Length() + 1;
				}

				if (!pSectorMaterialTest)
					continue;

				gSceneProjectorMgrPtr->SetProjector(lightMask);

				unsigned char dataToLoad = TPlatformRenderData::GetPS2DataUploadFlags(pMesh, 0, 0, -1, pSectorMaterialTest);

				pMeshAttributes = AllocateMeshAttributes();
				*pMeshAttributes = s_attributes;
				pMeshAttributes->m_pShaderData = PS2AttrCacheSystemAPI::PreCacheVUData(dataToLoad | 0x80000000, 0, 1.0f, 0, 0, 0, 0, 478, 0, 0);

				TPlatformRenderData::Generic_Render(pMesh, 0, pMeshAttributes, (flags & RENDER_FLAG_WIREFRAME) != 0, -1, partialRender, true, pSectorMaterialTest);

				gSceneProjectorMgrPtr->SetProjector(0);
			}
















































		}



		gI->GetRender()->Mgr_GetPolyProfile(&gI->pScene->profile.scene, true);





		RenderFlags_Restore(flags);
	}

	gI->GetRender()->State_SetVar(RENDER_Z_BIAS, 0);


	return true;
}
bool TIF_EngineAPI_Implement::Context_DrawScreenFilter(const TRGBA& color, bool waitTillEndOfFrame, bool noOverlap) // NONMATCHING: needs TColor channels in StdColor.h
{
	if (waitTillEndOfFrame)
	{
		if (noOverlap && dScreenFilter.Length())
			return false;
		dScreenFilter.Add(color);
		return true;
	}
	DrawScreenFilter(color);
	return true;
}
bool TIF_EngineAPI_Implement::Context_FlushFilters() // NONMATCHING: needs TColor channels and array Clear in StdDynArray.hpp
{





	if (dScreenFilter.Length())
	{
		for (int i = 0; i < dScreenFilter.Length(); ++i)
			DrawScreenFilter(dScreenFilter[i]);
		dScreenFilter.Clear();
	}
	return true;
}
bool TIF_EngineAPI_Implement::Context_PushBias(int value)
{
	TIF_Render* pRender = gI->pRender;
	pRender->State_PushVar(RENDER_Z_BIAS);
	pRender->State_SetVar(RENDER_Z_BIAS, value);
	return true;
}
bool TIF_EngineAPI_Implement::Context_PopBias()
{
	gI->pRender->State_PopVar(RENDER_Z_BIAS);
	return true;
}
bool TIF_EngineAPI_Implement::Context_SetFogScale(float scale)
{
	if (pSceneWorld)
		pSceneWorld->SetFogScale(scale);
	return true;
}


bool TIF_EngineAPI_Implement::Context_WorldToScreen(TVector2& dst, const TVector& position) { return gI->pRender->View_Project(dst, position); }





bool TIF_EngineAPI_Implement::Context_ScreenToWorld(TVector& world, const TVector2& screen, bool clipNearDepth, float depth) { return gI->pRender->View_UnProject(world, screen, clipNearDepth, depth); }




unsigned int TIF_EngineAPI_Implement::Context_ClipSphere(const TVector& center, float radius) { return gI->pRender->View_GetStatusSphere(center, radius, true); }








unsigned int TIF_EngineAPI_Implement::Context_ClipBoundingBox(const TBoundBox& box) { return gI->pRender->View_GetStatusBoundingBox(box); }









bool TIF_EngineAPI_Implement::Context_TexturesContainAlpha(int) { return false; }






TOctTreeNode* TIF_EngineAPI_Implement::Context_GetSectorOctTree(unsigned int sectorId)
{
	TMeshWorld* pWorld = pSceneWorld;

	return sectorId < pWorld->m_dOctTreeNodes.Length() ? pWorld->m_dOctTreeNodes[sectorId] : 0;


}





void TIF_EngineAPI_Implement::Context_ResetOctTreeVisibility()
{
	pSceneWorld->ResetContextVisibleMaterials();
}





TBoundBox* TIF_EngineAPI_Implement::Scene_GetSectorBounds(int iSectorID)
{
	return pSceneWorld->GetSectorBounds(iSectorID);
}
