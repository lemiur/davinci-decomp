#include "GameAPIImplement.h"
#include "GameAPIRender.h"
#include "GameAPIScene.h"
#include "EngineMain.h"
class TAsyncLoadNode
{
public:
	TAsyncLoadNode* pNext;
	void* handle;
	TFileName filename;
	void* pData;
	unsigned int bigPackOffset;
	unsigned int size;
	void (*cbfn)(void*, int, int, void*);
	void* pCallbackData;
};

class TByPassTextureTracker
{
public:
	char m_texPath[128];
	void* m_texture;
	unsigned int m_resCount;
};
#include "ps2_immediaterender.h"
#include "ps2_materialsort.h"
TMaterial sGlobal2DMaterial;

#include "stdMemory.h"
#include "StdFileIOPS2.h"
#include "ps2StdFile.h"
TFileName MakePakFilename(const TPS2PakFileEntryInfo& entryInfo);










TTextureImplementation::TTextureImplementation()
{
	m_pAsyncTextureList = 0;

	m_cachedTextures.Clear();
}
TTextureImplementation::~TTextureImplementation()
{
	m_cachedTextures.Clear();
}

void* TTextureImplementation::ImageToTexture(TImage* pImage)
{

	TETexture* pTexture = new TETexture(pImage);
	pTexture->LayersConstruct();


	return pTexture;
}

void TTextureImplementation::Tick() // NONMATCHING: bytes match, extra row for completed node at +0x24c
{
	if (!m_pAsyncTextureList)
		return;

























































	if (!m_pAsyncTextureList->handle)
	{


		TPS2PakFileEntryInfo entryInfo;
		if (!PakFileFind(m_pAsyncTextureList->filename.GetFullFilePath(), entryInfo))
		{
			IStandard->base.pAbort(*TString("Couldn't open async file I/O for file name %s", m_pAsyncTextureList->filename.GetFilePath()));
		}

		StdFileIO::eErrorCode error;
		if ((error = StdFileIO::Open(MakePakFilename(entryInfo), m_pAsyncTextureList->size, m_pAsyncTextureList->handle)) != StdFileIO::SUCCESS)
		{
			IStandard->base.pAbort(*TString("Couldn't open sub-pack file '%s': error code %d", m_pAsyncTextureList->filename.GetFilePath(), error));
		}
		m_pAsyncTextureList->size = entryInfo.size;
		m_pAsyncTextureList->bigPackOffset = entryInfo.offset;


















		return;
	}











	if (StdFileIO::IsBusy(m_pAsyncTextureList->handle))
		return;


	if (!m_pAsyncTextureList->pData)
	{

		m_pAsyncTextureList->pData = new unsigned char[m_pAsyncTextureList->size + 4096];
		StdFileIO::ReadAsync(m_pAsyncTextureList->handle, m_pAsyncTextureList->bigPackOffset, m_pAsyncTextureList->size, m_pAsyncTextureList->pData);
		return;
	}


	StdFileIO::Close(m_pAsyncTextureList->handle);


	TFileMemory memoryFile;
	memoryFile.Open(static_cast<unsigned char*>(m_pAsyncTextureList->pData), m_pAsyncTextureList->size);
	TArchiveReadFile archiveRead(memoryFile, false);

	TImage* pImage = TImage::LoadTImageFromArchive(archiveRead);

	if (!pImage)
		IStandard->base.pAbort(*TString("Couldn't load texture '%s' from memory archive", m_pAsyncTextureList->filename.GetFilePath()));

	TETexture* pDst = new TETexture(pImage);
	pDst->LayersConstruct();
	m_dBypassed.Add(pDst);
	memoryFile.Close();

	m_pAsyncTextureList->cbfn(pDst, pImage->m_createdWidth, pImage->m_createdHeight, m_pAsyncTextureList->pCallbackData);


	TAsyncLoadNode* pNode = m_pAsyncTextureList;
	m_pAsyncTextureList = pNode->pNext;
	delete pNode->pData; // QUIRK: scalar delete for array storage, __dl at 004d4ac8.
	delete pNode;


}
void TTextureImplementation::Cache_Loose_Asynchronous(const TFileName& name, void (*callback)(void*, int, int, void*), void* pCallbackData)
{
	TAsyncLoadNode* pNode = new TAsyncLoadNode;
	pNode->filename = name;
	pNode->pData = 0;
	pNode->size = 0;
	pNode->handle = 0;
	pNode->pNext = 0;
	pNode->cbfn = callback;
	pNode->pCallbackData = pCallbackData;


	pNode->filename.SetExt("st2");






	TAsyncLoadNode* pScan = m_pAsyncTextureList;
	while (pScan && pScan->pNext)
		pScan = pScan->pNext;

	if (pScan)
		pScan->pNext = pNode;
	else
		m_pAsyncTextureList = pNode;
}
void* TTextureImplementation::Cache(const TFileName& name, int* pGetWidth, int* pGetHeight, bool bLogErrors, bool ignoreResourceManager, bool useDefaultImageIfMissing)
{





	TResourceManager* pIRes = static_cast<TResourceManager*>(gI->pRes);
	TETexture* pTexture = 0;

	if (ignoreResourceManager)
	{

		for (unsigned int i = 0; i < m_cachedTextures.Length(); ++i)
		{
			if (!StrICmp(m_cachedTextures[i]->m_texPath, name.GetFullFilePath()))
			{
				pTexture = static_cast<TETexture*>(m_cachedTextures[i]->m_texture);
				m_cachedTextures[i]->m_resCount++;
			}


		}

		if (!pTexture)
		{
			TFileName tempName(name);

			tempName.SetExt("st2");





			TImage* pImage = TImage::LoadTImageFromFile(tempName);
			if (!pImage)
			{





				return pIRes->LockDefaultImage();
			}

			pTexture = new TETexture(pImage);
			pTexture->LayersConstruct();
			m_dBypassed.Add(pTexture);

			TByPassTextureTracker* tex = new TByPassTextureTracker;

			StrCpy(tex->m_texPath, name.GetFullFilePath());
			tex->m_texture = pTexture;
			tex->m_resCount = 1;

			m_cachedTextures.Add(tex);
		}
	}
	else
	{
		if (useDefaultImageIfMissing || pIRes->QueryResourceExists(name, 0))
			pTexture = static_cast<TETexture*>(pIRes->Lock(name, 0, bLogErrors ? 0 : 4));
	}






	if (pTexture)
	{
		if (pTexture->pImage)
		{
			if (pGetWidth)
				*pGetWidth = pTexture->pImage->m_createdWidth;
			if (pGetHeight)
				*pGetHeight = pTexture->pImage->m_createdHeight;
		}
		return pTexture;
	}
	else if (useDefaultImageIfMissing)
	{


		if (pGetWidth)
			*pGetWidth = 16;
		if (pGetHeight)
			*pGetHeight = 16;
		return pIRes->LockDefaultImage();
	}

	return 0;
}

bool TTextureImplementation::Uncache(void* texture)
{


	if (!texture)
		return false;

	if (m_dBypassed.Contains(texture))
	{
		for (unsigned int i = 0; i < m_cachedTextures.Length(); ++i)
		{
			TByPassTextureTracker* tex = m_cachedTextures[i];

			if (tex->m_texture == texture)
			{
				if (tex->m_resCount > 1)
				{

					tex->m_resCount--;
					return true;
				}


				m_cachedTextures.Remove(m_cachedTextures.Idx(tex));
				delete tex;
				break;
			}

		}

		m_dBypassed.Remove(m_dBypassed.Idx(texture));

		TETexture* pTexture = static_cast<TETexture*>(texture);
		pTexture->LayersRelease();
		delete pTexture;
		return true;
	}

	return gI->pRes->Unlock(texture);
}



bool TTextureImplementation::Draw2D(const TTextureVertexInfo& aVertexInfo, void* texture, TRGBA color, bool setZBuffer, bool, bool addBlendMode, const TTextureVertexInfo* (*callback)(void*), void* pUserData, unsigned int numCallBackQuad) // NONMATCHING: needs TColor channel storage in StdColor.h
{


















































































































































	sGlobal2DMaterial.m_renderLayer.m_descriptor = gI->GetRender()->GetDefaultDescriptor(addBlendMode, setZBuffer, false, true, true);

	sGlobal2DMaterial.m_renderLayer.m_numTextures = 1;

	sGlobal2DMaterial.m_renderLayer.m_dLayer[0].m_texture = static_cast<TETexture*>(texture)->mipmap;

	TMaterialSortManager::SetMaterial(&sGlobal2DMaterial, 15);

	TColor iColor = color;
	gI->GetRender()->SetRender_ReferenceValue(iColor);










	int stripOrder[] = { 0, 3, 1, 2 };

	unsigned int numVerts = 4;


	if (callback)
		numVerts += 4 * numCallBackQuad;


	if (TImmediate2DRenderer::BeginRender(numVerts, 2, false))
	{

		TImmediate2DRenderer::SetColor(iColor);

		for (unsigned int i = 0; i < 4; ++i)
		{
			TImmediate2DRenderer::SetPosition(aVertexInfo.dSSVertex[stripOrder[i]].x,
				aVertexInfo.dSSVertex[stripOrder[i]].y, 10000000);
			TImmediate2DRenderer::SetUV(aVertexInfo.dUV[stripOrder[i]].x,
				aVertexInfo.dUV[stripOrder[i]].y);
			TImmediate2DRenderer::NextVertex();
		}

		if (callback)
		{
			while (true)
			{
				const TTextureVertexInfo* pDraw = callback(pUserData);

				if (!pDraw)
					break;
				for (unsigned int i = 0; i < 4; ++i)
				{
					TImmediate2DRenderer::SetPosition(pDraw->dSSVertex[stripOrder[i]].x, pDraw->dSSVertex[stripOrder[i]].y, 10000000);
					TImmediate2DRenderer::SetUV(pDraw->dUV[stripOrder[i]].x, pDraw->dUV[stripOrder[i]].y);
					TImmediate2DRenderer::NextVertex();
				}
			}
		}

		TImmediate2DRenderer::EndRender();
	}





	return true;

}

bool TTextureImplementation::Draw2D(const TVector& screenSpaceUL, const TVector& screenSpaceLR, void* texture, TRGBA color, bool setZBuffer, bool, float u1, float v1, float u2, float v2, bool addBlendMode) // NONMATCHING: needs TColor channel storage in StdColor.h
{




















	TMaterial* material = &sGlobal2DMaterial;

	TETexture* pTexture = static_cast<TETexture*>(texture);


	material->m_flags |= 0x60;

	material->m_renderLayer.m_descriptor = gI->GetRender()->GetDefaultDescriptor(addBlendMode, setZBuffer, false, true, true);
	material->m_renderLayer.m_numTextures = 1;
	material->m_renderLayer.m_dLayer[0].m_texture = pTexture->mipmap;

	TColor iColor = color;


	gI->GetRender()->SetRenderMaterial(material, 15);






	float u2Adj = u2 - 1.0f / pTexture->pImage->m_width;
	float v2Adj = v2 - 1.0f / pTexture->pImage->m_height;

	if (TImmediate2DRenderer::BeginRender(4, 2, false))
	{
		TImmediate2DRenderer::SetColor(iColor);

		TImmediate2DRenderer::SetPosition(screenSpaceUL.x, screenSpaceUL.y, 0);
		TImmediate2DRenderer::SetUV(u1, v1);
		TImmediate2DRenderer::NextVertex();

		TImmediate2DRenderer::SetPosition(screenSpaceLR.x, screenSpaceUL.y, 0);
		TImmediate2DRenderer::SetUV(u2Adj, v1);
		TImmediate2DRenderer::NextVertex();

		TImmediate2DRenderer::SetPosition(screenSpaceUL.x, screenSpaceLR.y, 0);
		TImmediate2DRenderer::SetUV(u1, v2Adj);
		TImmediate2DRenderer::NextVertex();

		TImmediate2DRenderer::SetPosition(screenSpaceLR.x, screenSpaceLR.y, 0);
		TImmediate2DRenderer::SetUV(u2Adj, v2Adj);
		TImmediate2DRenderer::NextVertex();


		TImmediate2DRenderer::EndRender();
	}

	return true;

}
bool TTextureImplementation::Draw3D(const TVector& center, float width, float height, void* texture, TRGBA color, float u1, float v1, float u2, float v2) // NONMATCHING: needs inline VU0 addition in StdMathVector.h and TColor channels in StdColor.h
{
	if (!gI->pEngine)
		return false;

	TRDefVertex* pDefVertex = TRDefVertex::GenerateTemporary(4, 4, 0, 0, 4);

	TRFVertex_T* pSetVertex = static_cast<TRFVertex_T*>(pDefVertex->GetVertex());
	TVector* pSetVector = pDefVertex->GetVector();

	TRDefIndex* pDefIndex = TRDefIndex::GenerateTemporary(4, 0, 2, 0);
	unsigned short* pSetIndex = pDefIndex->GetIndex();

	TETexture* pTexture = static_cast<TETexture*>(texture);


	TMaterial* material = gI->GetRender()->GetDynamicMaterial();
	material->m_renderLayer.m_descriptor = gI->GetRender()->GetDefaultDescriptor(false, true, true, false, true);

	material->m_renderLayer.m_numTextures = 1;
	material->m_renderLayer.m_dLayer[0].m_texture = pTexture->mipmap;

	material->m_flags |= 0x40;

	gI->GetRender()->SetRenderMaterial(material, -1);

	TVector cameraCenter;
	Matrix4Transform(&cameraCenter, &static_cast<TIF_EngineAPI_Implement*>(gI->pEngine)->cameraMatrix.forward, &center);

	float w = 0.5f * width;
	float h = 0.5f * height;

	pSetVector[0] = cameraCenter + TVector(-w, h, 0);
	pSetVector[1] = cameraCenter + TVector(-w, -h, 0);
	pSetVector[2] = cameraCenter + TVector(w, -h, 0);
	pSetVector[3] = cameraCenter + TVector(w, h, 0);

	pSetVertex[0].dUV[0] = TVector2(u1, v1);
	pSetVertex[1].dUV[0] = TVector2(u1, v2);
	pSetVertex[2].dUV[0] = TVector2(u2, v2);
	pSetVertex[3].dUV[0] = TVector2(u2, v1);

	for (int i = 0; i < 4; ++i)
	{
		pSetVertex[i].iVector = i;
		pSetIndex[i] = i;
	}

	gI->GetRender()->View_PushMatrix(0);
	gI->GetRender()->View_SetMatrix(0, 0);

	gI->GetRender()->SetRender_Vertex(*pDefVertex);

	gI->GetRender()->SetRender_ReferenceValue(color);
	gI->GetRender()->Render(*pDefIndex, 0, -1, -1);

	gI->GetRender()->View_PopMatrix(0);
	return true;
}




TImage* TTextureImplementation::AccessData(void* texture) { return static_cast<TETexture*>(texture)->pImage; }

int TTextureImplementation::GetCropWidth(void* texture)
{
	return static_cast<TETexture*>(texture)->pImage->m_cropWidth;
}



int TTextureImplementation::GetFrameCount(void* handle)
{
	return static_cast<TETexture*>(handle)->pImage->m_numFrames;
}
TTextureMaterialType TTextureImplementation::GetMaterialType(void* handle)
{
	TImage* pImage = static_cast<TETexture*>(handle)->pImage;

	if (pImage)
		return (TTextureMaterialType)pImage->m_surfaceType;
	return TEXTURE_MATERIAL_DEFAULT;
}
















void TTextureImplementation::BorrowBumpMap(void*, void*) {}
