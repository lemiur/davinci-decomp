#include "StdGlobalMaterial.hpp"
#include "StdArchive.h"
#include "GameAPIRender.h"

inline TArchive& operator<<(TArchive& archive, TFixedPointUV& uv)
{
	archive << uv.u;
	archive << uv.v;
	return archive;
}

void (*TMaterial::s_Serialize)(TArchive&, void*&);

inline TArchive& operator<<(TArchive& archive, TRGBA& rgba)
{
	archive.LabelBegin("TRGBA");
	archive << rgba.a << rgba.r << rgba.g << rgba.b;
	archive.LabelEnd();
	return archive;
}

inline TArchive& operator<<(TArchive& archive, TColor& color)
{
	unsigned int data = color.data;
	archive.LabelBegin("TColor");
	archive << data;
	archive.LabelEnd();
	if (archive.IsReading())
		color.data = data;
	return archive;
}









































TArchive& operator<<(TArchive& archive, TMaterialDescriptor& desc)
{
	archive << (unsigned int&)desc.m_type;


	if (archive.version < 0x90006 && archive.IsReading() && desc.m_type >= 5u)
	{


		desc.m_type = (EMaterialType)(desc.m_type + 1);
	}

	archive << desc.m_nPass;
	for (int i = 0; i < 4; ++i)
	{
		archive.Serialize(&desc.m_dPass[i], sizeof(desc.m_dPass[i]));
	}


	if (archive.IsReading())
		desc.PS2_Default(desc.m_type);

	return archive;
}

















































TArchive& operator<<(TArchive& archive, TMaterialRenderLayer::TLayer& layer)
{
	if (archive.version >= 0x90011)
	{
		archive << layer.m_alphaScalar;
	}
	else if (archive.version >= 0x90006)
	{
		float fScalar;
		archive << fScalar;
		layer.m_alphaScalar = (unsigned char)(fScalar * 255.0f);
	}

	if (archive.version < 0x90011)
	{
		unsigned int mipConstant;
		archive << mipConstant;

		TVector2 uv;
		archive.Serialize(&uv, sizeof(uv));
		layer.m_uvBias = uv;
		archive.Serialize(&uv, sizeof(uv));
		layer.m_uvVelocity = uv;
	}
	else
	{
		archive << layer.m_uvBias;
		archive << layer.m_uvVelocity;
	}
	archive << (unsigned int&)layer.m_texture;
	return archive;
}
inline TArchive& operator<<(TArchive& archive, TMaterialRenderLayer& layer)
{
	archive << (unsigned int&)layer.m_descriptor;
	for (int i = 0; i < 4; ++i)
		archive << layer.m_dLayer[i];
	return archive;
}





TArchive& operator<<(TArchive& archive, TMaterial& material) // NONMATCHING: needs direct color channels in StdColor.h
{
	archive << material.m_flags;
	if (archive.version < 0x90011)
	{
		unsigned int zbias;
		archive << zbias;
		TRGBA rgba;
		archive << rgba;
		material.m_ambient = rgba;
	}
	else
	{
		archive << material.m_ambient;
	}
	archive << material.m_diffuse;
	archive << material.m_specularScale;

	if (archive.version < 0x90011)
	{
		unsigned int category;
		archive << category;
		material.m_category = category;
	}
	else
		archive << material.m_category;
	archive << material.m_renderLayer;

	if (archive.IsReading() && (unsigned int)material.m_renderLayer.m_descriptor == 19 && material.m_specularScale == 0.0f)
	{

		material.m_specularScale = 0.5f;

	}

	TMaterial::s_Serialize(archive, material.m_renderData);
	return archive;
}







// TArchive& operator<<(TArchive& archive, TMaterialManager& manager) // NONMATCHING: needs TStrTable and archive operator in StdStringTable.h
// {
// 	archive << manager.m_strTextures;
// 	if (archive.version >= 0x90008)
// 		archive << manager.m_strMaterials;













// 	archive << manager.m_dLightmap;
//
// 	archive << manager.m_dDescriptor;
// 	return archive;
// }







TMaterialManager_Creator::TMaterialManager_Creator()
{
	m_iCurrentSector = m_iCurrentSolid = m_iCurrentSegment = -1;
	m_skyboxLocation.Zero();
	m_iSkyboxSector = -1;
	m_pCurrentMaterial = 0;
	m_reflectionPortalHandle = 0x8000;
	m_allBound.Reset();
}


TMaterialManager_Creator::~TMaterialManager_Creator()
{
}
























































































































































































































































// TBoundBox TMaterialManager_Creator::CreateBoundBox() // NONMATCHING: needs inline TBoundBox::Add in StdMathBound.h
// {
// 	TBoundBox box;
//
// 	for (int i = 0; i < m_dSector.Length(); ++i)
// 	{
// 		for (TCreatorMaterial* pScan = m_dSector[i]; pScan; pScan = pScan->m_pNext)
// 			for (int j = 0; j < pScan->m_dVertex.Length(); ++j)
// 				box.Add(&pScan->m_dVertex[j].m_position, 1);
// 	}
//
// 	for (int i = 0; i < m_dSolid.Length(); ++i)
// 	{
// 		for (TCreatorMaterial* pScan = m_dSolid[i]; pScan; pScan = pScan->m_pNext)
// 			for (int j = 0; j < pScan->m_dVertex.Length(); ++j)
// 				box.Add(&pScan->m_dVertex[j].m_position, 1);
// 	}
// 	return box;
// }
// }


void TMaterialManager_Creator::Serialize(TArchive& archive)
{
	archive.SizePush();

	archive << m_dSector;
	archive << m_dSolid;
	archive << m_dPortal;
	archive.Serialize(&m_skyboxLocation, sizeof(TVectorP));
	archive << m_iSkyboxSector;
	archive << m_dLightmap;
	if (archive.version >= 0x9000a)
	{
		archive.Serialize(&m_allBound.m_vMin, sizeof(TVectorP));
		archive.Serialize(&m_allBound.m_vMax, sizeof(TVectorP));
	}
	else
	{
		m_allBound = CreateBoundBox();
	}

	archive.SizePop();
}






















































TArchive& operator<<(TArchive& archive, TMaterialManager_Creator::TCreatorMaterial*& material) // NONMATCHING: CodeWarrior inlines TMaterial and TArray constructors
{
	bool valid = material != 0;
	archive << valid;
	if (!valid)
		return archive;

	if (archive.IsReading())
		material = new TMaterialManager_Creator::TCreatorMaterial;

	archive << material->m_skinned;
	archive << material->m_name;
	archive << material->m_iSector;
	if (archive.version >= 0x90012)
		archive << material->m_iSegment;
	else
		material->m_iSegment = -1;

	if (archive.version >= 0x9001a)
		archive << material->m_debugID;
	else
		material->m_debugID = 0;

	archive << (unsigned int&)material->m_materialType;
	archive << material->m_dVertex;
	archive << material->m_dIndex;
	archive << material->m_dTexture;

	if (archive.version >= 0x9000d)
	{
		archive << material->m_assignedMaterial;
		material->m_isMaterialValid = true;
	}
	else
		material->m_isMaterialValid = false;

	archive << material->m_pNext;
	return archive;
}
