#ifndef STDGLOBALMATERIAL_HPP
#define STDGLOBALMATERIAL_HPP

#include "StdStringTable.h"
#include "StdColor.h"
#include "StdMathVector.h"
#include "stdMemory.h"
#include "EGlobalMeshRenderTypes.h"
class TImage; class TETexture;
class TMaterialDescriptor
{
public:
	struct TPassDesc
	{
		unsigned int m_colorMask;
		unsigned short m_flags;
		unsigned char m_zBufferTest;
		unsigned char m_blendMode;
		unsigned char m_UVMode;
		unsigned char m_alphaCutOff;
	};

	EMaterialType m_type;
	int m_nPass;
	TPassDesc m_dPass[4];
	void* m_lowLevelHandle;

	void PS2_Default(EMaterialType type);
};

class TFixedPointUV
{
public:
	short u;
	short v;
	TFixedPointUV& operator=(const TVector2& uv)
	{
		u = (unsigned short)(uv.x * 4096.0f);
		v = (unsigned short)(uv.y * 4096.0f);
		return *this;
	}
};

class TMaterialManager
{
public:
	TStrTable m_strTextures;
	TStrTable m_strMaterials;
	TArray<TImage*> m_dLightmap;
	TArray<void*> m_dTexture;
	TArray<TMaterialDescriptor> m_dDescriptor;
	TArray<TETexture*> m_dTextureToUnlock;
};

class TMaterialRenderLayer
{
public:
	struct TLayer
	{
		TFixedPointUV m_uvBias;
		TFixedPointUV m_uvVelocity;
		void* m_texture;
		unsigned char m_alphaScalar;
		short m_textureIndex;

		TLayer() : m_alphaScalar(255)
		{
			m_uvBias = TVector2(0.0f, 0.0f);
			m_uvVelocity = TVector2(0.0f, 0.0f);
		}
	};

	void* m_descriptor;
	TLayer m_dLayer[4];
	unsigned short m_numTextures;
	unsigned short m_indexDescriptor;

	TMaterialRenderLayer()
	{
		m_descriptor = 0;
		m_numTextures = 0;
		m_indexDescriptor = 0;
	}
};

class TArchive;
class TMaterial
{
public:
	unsigned int m_flags;
	TColor m_ambient;
	float m_diffuse;
	float m_specularScale;
	static void (*s_Serialize)(TArchive&, void*&);
	void* m_renderData;
	TMaterialRenderLayer m_renderLayer;
	void* m_materialSortInfo[5];
	short m_tableAnimated;
	unsigned char m_category;
	unsigned char m_pad; // DWARF: m_pad at +0x73
	bool m_bIsVisible;

	TMaterial();
	~TMaterial();

	void Reset()
	{
		MemSet(this, 0, sizeof(*this));
		m_bIsVisible = true;
		m_tableAnimated = -1;
		m_ambient.a = 1;
		m_specularScale = 0.5f;
		m_flags = 0;
	}
};































































































































































































































































































































































































































































































































































































































































































































































































































































































































































































































































































































































































































































































































































































































































































inline TMaterial::TMaterial()
{
	Reset();
}
































inline TMaterial::~TMaterial() {

}


#include "StdMathBound.h"
#include "StdString.h"

class TImage;
class TArchive;

class TMaterialManager_Creator
{
public:
	class TPortal;
	class TVertex
	{
	public:
		TVector m_position;
		TVector m_normal;
		TVector2 m_uv[3];
		TColor m_color;
		unsigned char m_matrixIndex[4];
		unsigned char m_weight[4];
		int m_srcIndex;
	};

	class TTexture
	{
	public:
		int m_iLightmap;
		TString m_textureName;
	};

	class TSplitNode;
	class TCreatorMaterial
	{
	public:
		TCreatorMaterial* m_pNext;
		TMaterial m_assignedMaterial;
		bool m_isMaterialValid;
		TString m_name;
		bool m_skinned;
		int m_iSector;
		int m_iSegment;
		int m_debugID;
		EMaterialType m_materialType;
		TArray<TVertex> m_dVertex;
		TArray<unsigned short> m_dIndex;
		TArray<TTexture> m_dTexture;
		TArray<TVertex> m_hVertex[317];
		TArray<unsigned short> m_idxVertex[317];
		int m_materialID;
		TSplitNode* m_pSplitRoot;
		TArray<TCreatorMaterial*> m_dSplitMaterialSegments;

		TCreatorMaterial()
		{
			m_iSector = -1;
			m_pNext = 0;
			m_pSplitRoot = 0;
		}
	};

	int m_iCurrentSector;
	int m_iCurrentSolid;
	int m_iCurrentSegment;
	int m_iCurrentDebugID;
	TCreatorMaterial* m_pCurrentMaterial;
	TArray<TCreatorMaterial*> m_dSector;
	TArray<TCreatorMaterial*> m_dSolid;
	TArray<TPortal*> m_dPortal;
	TArray<TImage*> m_dLightmap;
	TVector m_skyboxLocation;
	int m_iSkyboxSector;
	int m_reflectionPortalHandle;
	TBoundBox m_allBound;

	TMaterialManager_Creator();
	~TMaterialManager_Creator();
	TBoundBox CreateBoundBox();
	void Serialize(TArchive& archive);
};

TArchive& operator<<(TArchive&, TImage*&);
TArchive& operator<<(TArchive&, TMaterialManager_Creator::TVertex&);
TArchive& operator<<(TArchive&, TMaterialManager_Creator::TTexture&);
TArchive& operator<<(TArchive&, TMaterialManager_Creator::TCreatorMaterial*&);
TArchive& operator<<(TArchive&, TMaterialManager_Creator::TPortal*&);
TArchive& operator<<(TArchive&, TMaterialManager&);
TArchive& operator<<(TArchive&, TMaterial&);

#endif
