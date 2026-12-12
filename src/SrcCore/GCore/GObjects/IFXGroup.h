#ifndef IFXGROUP_H
#define IFXGROUP_H

#include "StdDynArray.h"
#include "StdString.h"

class TArchive;
class TFileName;
class TFXEventMapper;
class IFXGroup;

enum EParticleFadeDistance { PARTICLE_FADE_DEFAULT = 1 };

class TFXGroupTemplate
{
public:
	TFXGroupTemplate()
	{
		m_nRenderMode = 1;
		m_fBoundingRadius = 0.0f;
		m_bTickOffScreen = false;
		m_nFadeDistance = PARTICLE_FADE_DEFAULT;
		m_flgFlags = 0;
		m_flgOptions = 0;
		m_fCamPullPercentage = 0.05f;
	}
	~TFXGroupTemplate();
	TFXEventMapper* GetEventMapper(int nIndex);
	int GetEventMapperCount();
	void BindMappersToParents();
	bool Serialize(TArchive& aArchive, TString& strError);
	static void* ResourceSerialize(TArchive& aArchive, int, const TFileName&);
	static void ResourceFree(void* pData);
	static void Setup();

	TString m_strName;
	TArray<TFXEventMapper*> m_dEventArray;
	int m_nRenderMode;
	EParticleFadeDistance m_nFadeDistance;
	float m_fBoundingRadius;
	bool m_bTickOffScreen;
	float m_fCamPullPercentage;
	int m_flgFlags;
	int m_flgOptions;
};

// IFXGroup needs the base class in IGroupEntity.h.
#endif
