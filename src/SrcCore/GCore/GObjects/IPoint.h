#ifndef IPOINT_H
#define IPOINT_H
#include "IEntity.h"
#include "Types_Instance.h"

class IPoint : public IEntity
{
public:

	IPoint();
	virtual ~IPoint();
	virtual void Prop_Serialize();
	virtual TScriptDef* GetScriptDef();
	virtual unsigned int GetScriptSize();
	virtual const char* GetScriptName() const;











	ENTITY_RTTI(IPoint, IEntity)
	bool m_bShowDirection;
};








class IPointWarp : public IPoint
{
public:
	ENTITY_RTTI(IPointWarp, IPoint)
	IPointWarp();
	virtual ~IPointWarp();
	virtual void Prop_Serialize();
	virtual TScriptDef* GetScriptDef();
	virtual unsigned int GetScriptSize();
	virtual const char* GetScriptName() const;
	TString m_desc;
	int m_index;
};






















class TObjectPoint;
class IPointSpawnPlayer : public IPoint
{
public:
	ENTITY_RTTI(IPointSpawnPlayer, IPoint)
	static TScriptDef* GetClassScriptDef();
	float weight;
	TArray<TDropItemInfo> m_dItems;
	TArray<IObject*> m_dInitialTrigger;
	bool m_execTriggers;
	int m_spawnIndex;
	IObject* m_pPlayerDeathTrigger;
	bool m_bLoadedInventory;
	ICharacter* m_pPlayer;
	bool m_bPutItemsAway;
	TArray<TObjectPoint*> m_dCameraComponentsUsingThisPoint;
	TArray<int> m_dStartingPickups;
	IPointSpawnPlayer();
	virtual ~IPointSpawnPlayer();
	virtual void Prop_Serialize();
	virtual TScriptDef* GetScriptDef();
	virtual unsigned int GetScriptSize();
	virtual const char* GetScriptName() const;
	virtual bool Init();
	virtual void PreFirstFrame();


	virtual void SpawnPlayer(ICharacter* pPlayer);
	virtual bool IsStartupSpawn() const { return true; }
	virtual ICharacter* GetPlayer() const { return m_pPlayer; }
};

#endif
