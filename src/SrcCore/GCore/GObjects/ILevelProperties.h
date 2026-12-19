#ifndef ILEVELPROPERTIES_H
#define ILEVELPROPERTIES_H

#include "IInstance.h"
#include "StdColor.h"
class TReactionTable; class TPathSystem;
class TGTickParams;
class ILevelProperties : public IInstance
{
public:
	static ILevelProperties* s_globalInstance;
	// dInitialTrigger, clipDepth, fogMode, fogMode_Underwater, dialogueFile, m_xmlSpecialFXFile,
	// worldUnitsToTexel, m_fPS2LightmapMemoryFootprint, m_fXboxPCLightmapMemoryFootprint, m_lightTraceDelay
	unsigned char unk10[0x60];
	TRGB m_sceneAmbientColor;
	TRGB m_characterAmbientColor;
	TRGB m_playerAmbientColor;
	TRGB m_staticMeshAmbientColor;
	TRGB m_dynamicMeshAmbientColor;
	// m_holoGraphColor, m_blendScreen, m_shadowIntensity, m_shadowInterpRate, m_shadowScaleDist, m_allowCharFade,
	// m_noActionLevel, m_fDiscardCollectedInventory, m_fResetIntrinsicInventory, m_HeadToHeadArena, m_bonusMission,
	// m_challengeMission, m_enabledDuelistMaxDistance, m_physicalDuelistMaxDistance, m_removeGhostSectors, m_EnableBloom,
	// m_EnableWeather, m_bloomProps, m_bEnablePostNoise, m_aPostNoiseData, m_depthBlur, m_depthBlurNear, m_depthBlurFar,
	// m_nSmallLightmapCombining (to +0x130);
	unsigned char unkAC[0x130 - 0xac];
	TPathSystem* pPathSystem; // +0x130
	unsigned char unk134[0x164 - 0x134]; // m_dOriginalPathFlags, m_dSegment, m_tripleSegmentMode, m_dSectorToSegmentList, m_pForcedSegment, m_segmentToLoad
	int m_iSegmentPlayer; // +0x164
	unsigned char unk168[0x17c - 0x168]; // m_dStreamError, m_postCinematic_DelayTime, m_postCinematic_Audio
	TReactionTable* m_pReactionTable;
	// Members from m_pProjectileTable onward are not yet reconstructed.













	virtual void Tick(const TGTickParams& params);

	PROPERTY_RTTI(ILevelProperties, IInstance)
};

#endif
