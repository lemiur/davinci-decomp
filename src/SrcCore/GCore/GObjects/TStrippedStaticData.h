#ifndef TSTRIPPEDSTATICDATA_H
#define TSTRIPPEDSTATICDATA_H
#include "StdOctTree.h"
#include "GameAPIRender.h"
#include "StdColor.h"
#include "StdMathMatrix.h"

class TGMMesh;
class TTrivialMesh;
class IRenderDisabler;
class IObject;
class TStaticManager;
class TScriptDef;

class TStrippedStaticDataBase : public TOctTreeDataInterface
{
public:
	TStrippedStaticDataBase();
	void ComputeRenderMatrix(TMatrix4& output) const;
	float m_objectScale;
	int m_staticLightingHandle;
	TMatrix4 m_worldMat;
	bool m_bLightingInitialized;
	bool m_bApplyOnlyAmbientLighting;
	bool m_bHasCollision;
	bool m_autoGenerateBound;
	bool m_bFadeMode;
	bool m_alphaFadeWhenCharIsNear;
	bool m_bAlwaysRenderInAlphaGroup;
	bool m_bOpaqueGroupEvenIfAlphaChannel;
	bool m_applyStaticLighting;
	bool m_addBlendMode;
	bool m_dontSegment;
	bool m_alwaysAlphaGroup;
	bool m_bHasTransparency;
	short m_isCurrentVisibleStatus;
};

class TStrippedStaticData_Serialized : public TStrippedStaticDataBase
{
public:
	int m_textureVariationIndex;
	float m_fFadeOutStart;
	float m_fFadeOutEnd;
	int m_renderDisablerId;
	int m_drawPriority;
	TRGBA m_ambient;
	TRGBA m_boostAmbient;
	int m_rEst;
	int m_gEst;
	int m_bEst;
	int m_managedMeshID;
	int m_sectorID;
	int m_sourceObjectID;

	TStrippedStaticData_Serialized();
	virtual ~TStrippedStaticData_Serialized();
	void Prop_Serialize(TScriptDef* pDef);
};

class TStrippedStaticData : public TStrippedStaticDataBase
{
public:
	TStrippedStaticData();
	void Set(const TStrippedStaticData_Serialized* pSrc);
	bool Init(TStaticManager* pManager, IObject* pEngineCallback);
	void ComputeRenderAmbientTerm();
	bool ComputeVisibilityState();
	void ComputeProjectorLighting(int iSector);
	bool Render(bool alphaMode, bool isFinalSector, float fTimeElapsed);
	bool ComputeTransparencyState();
	bool CanBeTrivialMeshRendered() const;

	TColor m_debugClr;
	TColor m_ambientClr;
	TColor m_boostAmbientClr;
	TColor m_estimated;
	short m_managedMeshID;
	short m_sectorID;
	float m_fFadeOutStart;
	float m_fFadeOutEnd;
	short m_textureVariationIndex;
	unsigned char m_drawPriority;
	bool m_bFirstRenderPass;
	bool m_alreadyWarnedStaticLighting;
	float m_fDistanceFade;
	TArray<unsigned int> m_dLights;
	TGMMesh* m_pMesh;
	TTrivialMesh* m_pTrivialMesh;
	unsigned int m_projectorMask;
	TProjectorLightCache m_staticLightMask;
	float m_thisFrameAlpha;
	TQuadSphere m_boundingSphere;
	IRenderDisabler* m_renderDisabler;
};

#endif
