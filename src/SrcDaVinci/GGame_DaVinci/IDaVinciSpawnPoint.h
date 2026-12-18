#ifndef IDAVINCISPAWNPOINT_H
#define IDAVINCISPAWNPOINT_H
#include "IPoint.h"
class IStreamSegment;

class IDaVinciCheckpointSpawn : public IPointSpawnPlayer
{
public:
	ENTITY_RTTI(IDaVinciCheckpointSpawn, IPointSpawnPlayer)
	virtual void Prop_Serialize();
	virtual TScriptDef* GetScriptDef(); virtual unsigned int GetScriptSize(); virtual const char* GetScriptName() const;
	virtual bool Init();
	virtual void Trigger();
	virtual void SpawnPlayer(ICharacter* pPlayer);
	virtual bool IsStartupSpawn() const { return false; }
	virtual void PostRender(const TGRenderParams& params);
	virtual void PreFirstFrame();
	float m_fontTimer; // +0x240
	TArray<IObject*> m_triggers; // +0x244 DWARF: element type not recorded
	IStreamSegment* m_pStartSegment; // +0x250
	void ActivateTriggers();
	IDaVinciCheckpointSpawn();
};

#endif // IDAVINCISPAWNPOINT_H
