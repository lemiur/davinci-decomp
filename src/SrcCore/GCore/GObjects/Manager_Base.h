#ifndef MANAGER_BASE_H
#define MANAGER_BASE_H

#include "StdDynArray.h"
#include "stdMemory.h"

class TGameStatus;
class TStartupParameters;
class TMapSetParameters;
class TString;
class TFileName;
class ICharacter;
class IMasterCamera;
class ICameraControlManager;
class IObject;

class TStandardPersistent
{
public:
	class TPair
	{
	public:
		int id;
		IObject* pObject;
	};

	int idCharacter;
	int m_idMasterCamera;
	int m_idCameraManager;
	ICharacter* pCharacter;
	IMasterCamera* m_pMasterCamera;
	ICameraControlManager* m_pCameraManager;
	TArray<TPair> dPair;

	TStandardPersistent() { MemSet(this, 0, sizeof(*this)); }
	static TStandardPersistent* Get(bool required);
	static IMasterCamera* GetMasterCamera()
	{
		TStandardPersistent* pData = Get(false);
		return pData ? pData->m_pMasterCamera : 0;
	}
	void Create();
	void Create(const TString& playerClass, int playerMesh);
	void AddAndInit();
	static void FinishLoad();
};















































































class TManager_Base
{
public:
	TManager_Base(TGameStatus* pStatus);
	virtual ~TManager_Base();


	virtual void Startup(TStartupParameters&) { }
	virtual void PreShutdown() { }
	virtual void Shutdown() { }

	virtual void Map_PreLoad() { }
	virtual void Map_ManageInstances(TMapSetParameters&) { }
	virtual void Map_InstancesSet(TMapSetParameters&) { }
	virtual void Map_Loaded(TMapSetParameters&) { }
	virtual void Map_PreInitInLevel() { }
	virtual void Map_PostInitInLevel() { }
	virtual void Map_PostInit() { }



	virtual void Map_PreUnload() { }
	virtual void Map_Unloaded() { }
	virtual void Map_Completed() { }
	virtual void Map_Ended() { }

	virtual void Frame_Enter(float&) { }

	virtual void Frame_PreRender() { }
	virtual void Frame_Render() { }
	virtual void Frame_PostRender() { }

	virtual void Frame_Cleanup() { }
	virtual void Frame_Tick(float) { }

	static TManager_Base* Game_GetManager();
	static void Game_SetManager(TManager_Base* pValue);
	static bool ConvertMapName(const TString& inputName, TFileName& outputName);
	static void RemovePersistent();
	static void CreatePersistent(const TString& playerName, int playerMesh);
	static TStandardPersistent* s_pPersistent;

protected:
	TGameStatus* m_pGameStatus;
	static TManager_Base* s_pManager;
};

#endif
