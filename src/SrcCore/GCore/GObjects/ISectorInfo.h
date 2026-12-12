#ifndef ISECTORINFO_H
#define ISECTORINFO_H

#include "IEntity.h"
template<class T> class TScriptDefTemplate;
class ISectorSkybox;
extern TScriptDefTemplate<ISectorSkybox> __s_ISectorSkyboxScriptDef;














































class ISectorInfo : public IEntity
{
public:
	ENTITY_RTTI(ISectorInfo, IEntity)
	TString descOfSkybox;
	float scrollSpeedU;
	float scrollSpeedV;
	bool disableFog;
	bool m_becomesSkyboxUponTrigger;
	unsigned char unk1EE[0x22]; // m_sectorFog, m_aEnvAttack
	unsigned int sound_typeRoom;
	float sound_effectFactor;
	TArray<IObject*> m_dTriggerWhenPlayerEnters;
	bool m_triggerOnceOnly;
	bool m_alreadyTriggered;
	int indexSector;
	int indexSegment;
	IStreamSegment* m_pSegment;
	bool m_EnableBloom;
	unsigned char unk235[0x1b]; // m_bloomProps

	ISectorInfo();
	virtual ~ISectorInfo();
	virtual void Prop_Serialize();
	virtual TScriptDef* GetScriptDef();
	virtual unsigned int GetScriptSize();
	virtual const char* GetScriptName() const;
	virtual bool Init();
	virtual void Trigger();
	virtual bool QueryReactionClassify(TArray<TString>& dList) const;

















	virtual void Event_ObjectEntered(IObject*, const ISectorInfo*);
	virtual void Event_ObjectExited(IObject*, const ISectorInfo*) { }
};

class ISectorSkybox : public ISectorInfo
{
public:
	ENTITY_RTTI(ISectorSkybox, ISectorInfo)
	ISectorSkybox();
	virtual ~ISectorSkybox();
	virtual void Prop_Serialize();
	virtual TScriptDef* GetScriptDef();
	virtual unsigned int GetScriptSize();
	virtual const char* GetScriptName() const;
	virtual bool Init();
	virtual void Tick(const TGTickParams& params);
	void HandleObjectRotation();
	TString desc;
	bool applyRenderRotation;
	ISectorInfo* m_pSubstituteRender;
	TRotVelocity m_RotationVelocity;
};
#endif
