// Line table: StdDynArray.hpp
#include "GameAPIImplement.h"
#include "EngineMain.h"
#include "gamePolyRender.h"
#include "RenderInterface.h"

TArray<TPolyRenderer_Implement::SlowDeleteItem> TPolyRenderer_Implement::s_dSlowDelete;



































TPolyRenderer_Implement* TIF_EngineAPI_Implement::Draw_CreatePolyRenderer()
{


	return new TPolyRenderer_Implement;




}


void TIF_EngineAPI_Implement::Draw_DeletePolyRenderer(TPolyRenderer_Implement* pPR)
{

	delete pPR;
}

























void TPolyRenderer_Implement::SetMaterialDescriptor(void* hDescriptor) { m_material.m_renderLayer.m_descriptor = hDescriptor; }


TPolyRenderer_Implement::TPolyRenderer_Implement() // NONMATCHING: needs fixed-point UV conversion and TColor alpha member in StdColor.h
{
	m_pVertexData = 0;





















	m_uvBias = TVector2(0, 0);

	m_nLights = 0;

	m_material.m_renderLayer.m_descriptor = 0;
}


TPolyRenderer_Implement::~TPolyRenderer_Implement()
{
	ReleaseVertexData();
}





















































unsigned short TPolyRenderer_Implement::GetGroupCategory(EnumPolyRendererGroup groupHint) // NONMATCHING: switch emitted as a jump table
{
	unsigned short renderGroup = 8;

	switch (groupHint)
	{
	case 0: renderGroup = 0; break;
	case 1: renderGroup = 2; break;
	case 2: break;
	case 4: renderGroup = 15; break;
	case 3: renderGroup = 11; break;
	case 5: break;
	}





	return renderGroup;
}



















void TPolyRenderer_Implement::SetMaterial(TMaterial* material, void* texture, int flag) // NONMATCHING: needs direct TColor alpha member in StdColor.h
{

	material->m_ambient.data |= 0xff000000;




	material->m_flags = 0;

	bool bClamp;

	if (texture)
	{
		material->m_renderLayer.m_numTextures = 1;
		material->m_renderLayer.m_dLayer[0].m_texture = texture;
		bClamp = (flag & 0x2000) != 0;
	}
	else
	{





		material->m_renderLayer.m_numTextures = 0;
		material->m_renderLayer.m_dLayer[0].m_texture = 0;
		bClamp = false;
	}


	if (flag & 0x800)
		material->m_flags |= 32;

	if (flag & 0x4000)
		material->m_flags |= 1;

	if (flag & 0x20000)
		return;
	if (flag & 0x8000)
	{
		material->m_renderLayer.m_descriptor = gI->GetRender()->GetDefaultDescriptorByIndex(33);
	}
	else if (flag & 0x10000)
	{

		material->m_renderLayer.m_numTextures = 0;
		material->m_renderLayer.m_dLayer[0].m_texture = (void*)1; // QUIRK: the texture sentinel is the literal pointer value 1.

		material->m_renderLayer.m_descriptor = gI->GetRender()->GetDefaultDescriptorByIndex(34);
		material->m_specularScale = 0.2f;
	}
	else
	{


		bool bZRead = !(flag & 0x100);
		bool bZWrite = !(flag & 0x200);
		bool bAddBlend = (flag & 0x400) != 0;


		material->m_renderLayer.m_descriptor = gI->GetRender()->GetDefaultDescriptor(bAddBlend, bZWrite, bZRead, bClamp, (flag & 0x80000) != 0);
	}

}




void TPolyRenderer_Implement::BeginRecording(int numberOfVertices, int renderFlags, void* texture, int, EnumPolyRendererGroup groupHint) // NONMATCHING: material sort attribute setup and register order
{







	ReleaseVertexData();



	m_nVerts = numberOfVertices;
	m_groupHint = GetGroupCategory(groupHint);
	if ((renderFlags & 0xff000000) == 0x08000000)
	{
		renderFlags = (renderFlags & 0x00ffffff) | 0x07000000;
	}

	m_flags = renderFlags;

	m_noKickCount = 0;

	int animFrame = -1;



	void* texHandle = 0;
	if (texture)
	{
		TETexture* pTex = static_cast<TETexture*>(texture);
		if (pTex->dAnimatedFrames.Length() > 0)
			animFrame = m_textureFrame;
		if (animFrame >= 0)
			texHandle = pTex->dAnimatedFrames[animFrame];
		else
			texHandle = pTex->mipmap;
	}

	SetMaterial(&m_material, texHandle, m_flags);



	m_primType = TPlatformPolyRender::ValidateType(m_flags);

	m_pVertexData = TPlatformPolyRender::BuildPackets(&m_curVertex, m_nVerts, m_primType, texture != 0,
		(m_flags & TPolyRenderer_StripData::STATIC_STORAGE) != 0, false);





	if (!(m_flags & TPolyRenderer_StripData::STATIC_STORAGE))
	{
		TPolyRenderer_RenderAttribute* attr = static_cast<TPolyRenderer_RenderAttribute*>(TMaterialSortManager::AllocateAligned(sizeof(TPolyRenderer_RenderAttribute)));

		attr->m_PrimType = m_primType;
		attr->m_particleShader = -1;
		attr->m_bEnableScissoring = true;
		attr->m_ambient.a = 1.0f; attr->m_ambient.r = attr->m_ambient.g = attr->m_ambient.b = 0.0f;
		attr->m_numLight = 0;
		attr->m_tintColour.data = 0x7f7f7f00;
		attr->m_pShaderData = PS2AttrCacheSystemAPI::PreCacheVUData(0x80000000, 0, 1.0f, 0, 0, 0, 0, 478, 0, 0);

		TMaterialSortManager::StartMaterial(&m_material, m_groupHint);

		if (TMaterialSortManager::s_activeUnit)
			TMaterialSortManager::s_activeUnit->SetType(5);
		if (TMaterialSortManager::s_activeUnit)
		{
			TMaterialSortManager::s_activeUnit->m_Attributes = attr;
			TMaterialSortManager::s_activeUnit->m_passIndex = TMaterialSortManager::s_materialPassIdx;
			TMaterialSortManager::s_activeUnit->m_MatrixArray = 0;
			TMaterialSortManager::s_activeUnit->m_renderData = m_pVertexData;
		}
	}







	m_recording = true;


}
