#ifndef ISECTORINFO_H
#define ISECTORINFO_H

#include "IEntity.h"

















































class ISectorInfo : public IEntity
{
public:
	PROPERTY_RTTI(ISectorInfo, IEntity)
	TString descOfSkybox;
	float scrollSpeedU;
	float scrollSpeedV;
	bool disableFog;
	bool m_becomesSkyboxUponTrigger;
	unsigned char unk1EE[0x22]; // m_sectorFog, m_aEnvAttack
	unsigned int sound_typeRoom;
	float sound_effectFactor;
	unsigned char unk218[12]; // m_dTriggerWhenPlayerEnters
	bool m_triggerOnceOnly;
	bool m_alreadyTriggered;
	int indexSector;
	int indexSegment;
	IStreamSegment* m_pSegment;
	bool m_EnableBloom;
	unsigned char unk235[0x1b]; // m_bloomProps



























	virtual void Event_ObjectEntered(IObject*, const ISectorInfo*);
	virtual void Event_ObjectExited(IObject*, const ISectorInfo*) { }
};

#endif
