#ifndef IPOINT_H
#define IPOINT_H

#include "IEntity.h"

class IPoint : public IEntity
{
public:


















	PROPERTY_RTTI(IPoint, IEntity)
	bool m_bShowDirection;
};












































class IPointSpawnPlayer : public IPoint
{
public:
	PROPERTY_RTTI(IPointSpawnPlayer, IPoint)
	static TScriptDef* GetClassScriptDef();

	float weight;
	unsigned char unk1F4[0x18]; // m_dItems, m_dInitialTrigger
	bool m_execTriggers;
	int m_spawnIndex;
	IObject* m_pPlayerDeathTrigger;
	bool m_bLoadedInventory;
	ICharacter* m_pPlayer;
	bool m_bPutItemsAway;
	unsigned char unk224[0x18]; // m_dCameraComponentsUsingThisPoint, m_dStartingPickups











	virtual void SpawnPlayer(ICharacter* pPlayer);
	virtual bool IsStartupSpawn() const { return true; }
	virtual ICharacter* GetPlayer() const { return m_pPlayer; }
};

#endif
