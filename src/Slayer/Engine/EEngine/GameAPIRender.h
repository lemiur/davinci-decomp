#ifndef GAMEAPIRENDER_H
#define GAMEAPIRENDER_H

#include "RenderInterface.h"
#include "StdDynArray.h"
#include "StdColor.h"
#include "StdMathBound.h"
#include "StdMathMatrix.h"
#include "StdFileName.h"
#include "StdString.h"
#include "StdGlobalMaterial.hpp"
#include "stdGlobalProjectorLight.h"
#include "SceneResStream.h"
class TTextureVertexInfo
{
public:
	TVector2 dSSVertex[4];
	TVector2 dUV[4];
};

class TRFVertex
{
public:
	unsigned short iVector;
	unsigned short iColor;
};

class TRFVertex_T : public TRFVertex
{
public:
	TVector2 dUV[2];
	int iNormal;
};

struct TLightDir
{
	short m_x, m_y, m_z;
};

struct TLightColor
{
	unsigned short m_r, m_g, m_b;
	TLightColor& operator+=(const TLightColor& color)
	{
		m_r += color.m_r;
		m_g += color.m_g;
		m_b += color.m_b;
		return *this;
	}
	TLightColor& operator*=(float scale)
	{
		m_r = (unsigned short)(m_r * scale);
		m_g = (unsigned short)(m_g * scale);
		m_b = (unsigned short)(m_b * scale);
		return *this;
	}
};

class TRLight
{
public:
	TLightDir direction;
	TLightColor color;
	void SetColor(const TRGBA& value);
	void SetDirection(const TVector& value)
	{
		direction.m_x = short(32767.5f * value.x);
		direction.m_y = short(32767.5f * value.y);
		direction.m_z = short(32767.5f * value.z);
	}
};
class TMMesh;
class TMSlayerShaderMaterial;
class TETexture;
class TMeshVertexGroup;
class TMVertex;
class TOctTreeVisibilityMap;
class TMBone;
class TMModel
{
public:
	int useCount;
	TString name;
	TFileName filename;
	bool isDeleting;
	bool bUseRigidVertexLists;
	TArray<TMMesh*> dMeshes;
	TArray<TMBone> dBones; // +0x6c DWARF: element type not recorded
	TMatrix4 OrigRootTM;
	TMatrix4 m_tmInstancedMesh;
	TMModel() : filename(LOWERCASE), m_tmInstancedMesh(true) { bUseRigidVertexLists = 0; useCount = 0; isDeleting = 0; }
	~TMModel()
	{
		isDeleting = 1;
		ClearAndDelete(dMeshes);
		isDeleting = 0;
	}
};
class TTrivialMemoryPool;
class TMMesh
{
public:
#pragma cpp_extensions on
	class TEmissionData
	{
	public:
		union
		{
			struct
			{
				int m_pos_x : 16;
				int m_pos_y : 16;
				int m_pos_z : 16;
				int m_nrm_x : 5;
				int m_nrm_y : 5;
				int m_nrm_z : 5;
				int m_pad : 1;
				unsigned int m_numWeights : 8;
				unsigned int m_boneIdx0 : 8;
				unsigned int m_boneWgt0 : 8;
				unsigned int m_boneIdx1 : 8;
			};
			unsigned int m_packed[3];
		};
		TEmissionData() {}
	};
#pragma cpp_extensions reset

	char name[32];
	class TMModel* m_pModel;
	TVector boundSphereCenter;
	float boundSphereRadius;
	TBoundBox boundBox;
	bool bParticleChannel;
	bool bAlphaChannel;
	bool bShadowMesh;
	bool bFullShadowMeshData;
	bool bWarnedOnEmissions;
	bool bIsMaya;
	bool bDataStripped;
	bool bPs2Format;
	bool bUnlit;
	bool bMaterialDescriptorFormat;
	bool bLoadTimeConvertedToNewMaterials;
	bool relativeTexturePaths;
	int triangleCount;
	int origTriangleCount;
	int m_noSort;
	TArray<TMSlayerShaderMaterial*> materialList;
	TArray<TMaterial> m_dMaterial;
	TMaterialManager m_materialManager;
	bool m_buffersLocked;
	TColor averageStaticLighting;
	TProjectorLightCache m_staticProjectorMask;
	TArray<unsigned short> dTriWeight;
	TArray<TEmissionData> m_dEmissionData[2];
	static unsigned char s_serializingScenery;
	static int s_serializingSegmentIndex;
	static TTrivialMemoryPool* s_pTrivialMemoryPoolForLightmaps;
	void ConvertIndicesToHandles(TETexture* (*callback_GetTexture)(const TFileName&), TETexture* (*callback_GetDefaultTexture)());
	void GlobalVertsToLocalVerts(TMeshVertexGroup& src);
	void ComputeTangentVectors();
	unsigned char GetRandomEmission(bool weightByArea, TVector& modelSpacePosition, TVector& modelSpaceNormal, unsigned int& numWeights, unsigned int& idBone1, unsigned int& idBone2, float& weight1, float& weight2) const;
	void ComputeTriWeights();
	unsigned char CheckDrawPrimitiveCalls();
	void ComputeTangentVectorFromVertices(TMVertex& v1, TMVertex& v2, TMVertex& v3, TVector& tangent);
	void StripData();
	unsigned char RequiresPolygonEmissionData(TMModel* pFullModel);
	void TexturesRelease();
	unsigned char TexturesConstruct(TETexture* (*callback_GetTexture)(const TFileName&), TETexture* (*callback_GetDefaultTexture)(), bool (*callback_ReleaseTexture)(TETexture*));
	~TMMesh();
	TMMesh();
};
class TPortal;
class TMMeshSector : public TMMesh
{
public:
	TArray<TPortal*> dPortal;
	TArray<TPortal*> dPortalReflection;
	int m_nOpaqueMaterial;
	int m_portalTraceDepth;
	class TOctTreeVisibilityMap* m_pVisibilityMap;
	unsigned int* m_ProjectorLighting;
	unsigned int* m_staticProjectorLighting;
	unsigned int m_ProjectorLightingVersion;
	TMMeshSector() { m_nOpaqueMaterial = 0; m_portalTraceDepth = 0; m_pVisibilityMap = 0; m_ProjectorLighting = 0; m_staticProjectorLighting = 0; m_ProjectorLightingVersion = 0; }
	~TMMeshSector() { delete m_ProjectorLighting; delete m_staticProjectorLighting; }
	void CombineLikePortals();
};
TArchive& operator<<(TArchive& archive, TMMesh& mesh);
TArchive& operator<<(TArchive& archive, TMMesh*& pMesh);
TArchive& operator<<(TArchive& archive, TMMeshSector*& pSector);
class TProjectorLightCache;
class TSimpleParticleMaterial;
class TEMMeshInst;
class TMeshAttributes;
namespace TPlatformRenderData
{
	int IsNoSortMaterial(TMMesh*, TArray<TMaterial*>*);
	unsigned char GetPS2DataUploadFlags(const TMMesh*, TArray<TMaterial*>*, TEMMeshInst*, unsigned int, unsigned char*);
	void Generic_Render(const TMMesh*, TArray<TMaterial*>*, const TMeshAttributes*, bool, unsigned int, int, bool, unsigned char*);
	void* BindMeshLight(int id, const TMMesh* pMesh, int index, TColor& ambient);
	void RenderCachedScreenDistortionMeshes();
	void RenderCachedHeatHazeMeshes();
	void GenerateDescriptor(TMaterialDescriptor& desc, EMaterialType type);
}
#include "EGlobalTextureProperties.h"
extern int g_dbgDesc_minCount;
extern int g_dbgDesc_maxCount;





































inline void TRLight::SetColor(const TRGBA& value)
{
	color.m_r = (unsigned short)(128.0f * value.r);
	color.m_g = (unsigned short)(128.0f * value.g);
	color.m_b = (unsigned short)(128.0f * value.b);
}

class TMaterialPassData;
struct TTrivalMeshHandle
{
	unsigned int m_lightingMethod;
	int m_nMatrixSeries;
	TRGBA* m_dAmbients;
	int* m_dStaticHandles;
	TVector2* m_dBiasSeries;
	unsigned char* m_dClip;
	TMaterialPassData** m_dShaderData;
	unsigned char* m_visible;
};

class TMeshAttributes
{
public:
	unsigned int m_Flags;
	int m_nLights;
	TRLight* m_dLights;
	TRGBA m_ambient;
	float m_scale;
	int m_boundLightingHandle;
	bool m_useMaterialAmbient;
	TMaterialPassData* m_pShaderData;
	TTrivalMeshHandle m_Handle;
};

namespace PS2AttrCacheSystemAPI
{
	TMaterialPassData* PreCacheVUData(unsigned int dataToLoad, const TMatrix4* pFXWorldMtx, float matrixScale,
		const TRLight* plights, unsigned int numLights, const TVector* pObjectCentre, const TMatrix4* pWorldMtxForScreen,
		unsigned int vuDataBase, const TRGBA* pAmbient, const TVector2* pUVBias);
}

class TArchive;
#include "StdSTImage.h"

















class TETexture
{
public:
	TImage* pImage;
	void* mipmap;
	TArray<void*> dAnimatedFrames;
	bool m_hasMipmaps;
	bool m_loaded;

	TETexture(TImage* pImage);
	void LayersConstruct();
	void LayersRelease();
	~TETexture();

	static void* GetMipmap(void* texture)
	{
		return texture ? static_cast<TETexture*>(texture)->mipmap : 0;
	}
};

class TSceneProjectorManager
{
public:
	TArray<TProjectorLight*> m_projectors;
	bool HasProjectors() const { return m_projectors.Length() > 0; }
	unsigned char m_ready;
	unsigned short m_version;
	unsigned short m_numDynamicLights;
	unsigned int m_lightActive;


	bool AddProjector(TProjectorLight*);
	void RemoveProjector(TProjectorLight*);
	void Tick(const TMatrix4&);
	bool GetProjector(unsigned int&, TVector&, float, int, TProjectorLightCache*);
	TProjectorLight* GetLight(unsigned int);
	bool SetProjector(unsigned int);
};

class TSceneWeathrIntensityMgr
{
public:
	float m_timer;
	float m_changeTime;
	float m_intensityStart;
	float m_intensityEnd;
	float m_intensity;
	float m_intensityMin;
	float m_changeTimeMin;
	float m_changeTimeMax;
	float m_intensityScalar;

};

class TSceneWthrWind
{
public:
	float m_constWindMag;
	float m_constWindDir;
	float m_varWindMagMax;
	float m_varWindChangeTimeMin;
	float m_varWindChangeTimeMax;
	float m_chopMagMax;
	float m_chopDelayMin;
	float m_chopDelayMax;
	float m_varWindTimer;
	float m_varWindTime;
	float m_chopTimer;
	float m_chopDelayTimer;
	TVector2 m_vConstWind;
	TVector2 m_vVarWindStart;
	TVector2 m_vVarWindEnd;
	TVector2 m_vChop;
	TVector2 m_vVarWind;
	TVector m_vWind;
	TVector m_vWindSmooth;

	void SetWind(float, float, float, float);
};

class TWthrVolume
{
public:
	TWthrVolume() : m_radius(240.0f), m_ceiling(300.0f), m_floor(150.0f), m_height(400.0f), m_vPosLo(0.0f, 0.0f, 0.0f), m_vPosHi(0.0f, 0.0f, 0.0f) {}
	float m_radius;
	float m_ceiling;
	float m_floor;
	float m_height;
	TVector m_vPosLo;
	TVector m_vPosHi;
};

class TWthrParticle
{
public:
	int m_nArrayIndex;
};

class TWthrParticleFog : public TWthrParticle
{
public:
	TColor m_vColor;
	float m_vAlphaScalar;
	float m_vUOffset;
	float m_vVOffset;
	TVector m_vPos;
};

class TSceneWeatherParticleSys
{
public:
	TSceneWeatherParticleSys();
	~TSceneWeatherParticleSys();
	void InitVolume();
	bool UpdateVolume(const TMatrix4& cameraMatrix, float elapsedTime);
	int m_numParticles;
	TWthrVolume m_weatherVolume;
};

class TSceneRainSplash : public TSceneWeatherParticleSys
{
public:
	TSimpleParticleMaterial* m_pParticleMaterial;
	TMaterial* m_pMaterial;
	void* m_texHandle;
	TMaterial* m_rainSplashMaterial;
	TMatrix4* m_vCameraMatrix;
};

class TSceneWeatherRain : public TSceneWeatherParticleSys
{
public:
	TSimpleParticleMaterial* m_pParticleMaterial;
	unsigned char unk44[12]; // m_particlePool
	TMaterial* m_pMaterial;
	float m_speed;
	float m_rate;
	float m_accumulatedTime;
	float m_fovMultiplier;
	float m_depthMultiplier;
	TRGB m_colorHead;
	float m_alphaHead;
	TRGB m_colorTail;
	float m_alphaTail;
	void* m_texHandle;
	void* m_texSheetHandle;
	TMaterial* m_rainMaterial;
	float m_numToLaunch;
	TSceneRainSplash m_splash;
	bool m_enable;
	bool m_force;

	void TurnOff();
};

class TSceneWeatherFog : public TSceneWeatherParticleSys
{
public:
	unsigned char m_bIsPaused;
	bool m_enable;
	void* m_texHandle;
	TWthrParticleFog m_fogParticles[3];
	TMatrix4 m_cameraMatrix;
	TVector m_lastCameraPos;
	TMaterial* m_pMaterial;
	float m_timeElapsed;
	float m_lifeTime;
	float m_fadeTime;
	float m_intensity;
	float m_windMultiplier;

	void Reset(unsigned char);
};

class TSceneWeatherStats
{
public:
	float m_Intensity;
	unsigned char m_IsIndoor;
	unsigned int m_type;
};

class TSceneWeatherManager
{
public:
	bool m_enable;
	unsigned int m_flags;
	TSceneWeathrIntensityMgr m_intensityMgr;
	TSceneWthrWind m_windMgr;
	TSceneWeatherRain m_RainMgr;
	TSceneWeatherFog m_fog;
	float m_elapsedTime;
	float m_intensity;
	TVector m_vWind;
	TVector m_vWindSmooth;
	TSceneWeatherStats m_Stats;
	int m_weatherBufferIndex;

	void Init(char*, char*, char*, char*, char*);
	void Tick(float, const TMatrix4&);
	void Render(const TMatrix4&);
	bool EffectedByWeather(const TVector&);
	void SetSplashPoint(const TVector&, const TVector&);

	void SetIntensity(float intensityMin, float changeTimeMin, float changeTimeMax, float intensityScalar)
	{
		m_intensityMgr.m_intensityScalar = intensityScalar;
		if (m_intensityMgr.m_intensityScalar > 1.0f)
			m_intensityMgr.m_intensityScalar = 1.0f;
		m_intensityMgr.m_intensityMin = intensityMin;
		if (m_intensityMgr.m_intensityMin > 1.0f)
			m_intensityMgr.m_intensityMin = 1.0f;

		m_intensityMgr.m_changeTimeMin = changeTimeMin <= changeTimeMax ? changeTimeMin : changeTimeMax;
		if (m_intensityMgr.m_changeTimeMin < 1.0f)
			m_intensityMgr.m_changeTimeMin = 1.0f;
		if (m_intensityMgr.m_changeTimeMin > 120.0f)
			m_intensityMgr.m_changeTimeMin = 120.0f;

		m_intensityMgr.m_changeTimeMax = changeTimeMin <= changeTimeMax ? changeTimeMax : changeTimeMin;
		if (m_intensityMgr.m_changeTimeMax < 1.0f)
			m_intensityMgr.m_changeTimeMax = 1.0f;
		if (m_intensityMgr.m_changeTimeMax > 120.0f)
			m_intensityMgr.m_changeTimeMax = 120.0f;
	}

	void Enable(unsigned int type, bool enable, bool enableFog, bool forceChange)
	{
		enum { WEATHER_RAIN = 1, WEATHER_SNOW = 2 };
		if (type > WEATHER_SNOW)
			return;
		if (forceChange || enable)
		{
			switch (type)
			{
			case WEATHER_RAIN:
				m_RainMgr.m_force = forceChange;
				m_RainMgr.m_enable = enable;
				if (!enable)
					m_RainMgr.TurnOff();
				break;
			case WEATHER_SNOW:
				if (enable)
				{
					m_RainMgr.TurnOff();
					m_RainMgr.m_enable = false;
				}
				break;
			}
		}
		else
		{
			switch (type)
			{
			case WEATHER_RAIN:
				m_RainMgr.m_force = forceChange;
				break;
			}
		}

		m_fog.m_enable = enableFog;
		m_fog.m_intensity = 0.0f;
		if (enableFog)
			m_fog.Reset(0);
	}
};

extern TSceneProjectorManager* gSceneProjectorMgrPtr;
extern TSceneWeatherManager* gSceneMgrPtr;

#endif
