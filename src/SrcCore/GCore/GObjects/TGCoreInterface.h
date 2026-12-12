#ifndef TGCOREINTERFACE_H
#define TGCOREINTERFACE_H

#include "StdDynArray.h"
#include "TGlobalSettings.h"

namespace localization { class TText; }

class TGPropertyReader;
class IObject;
class TIF_Standard;
class TString;
class TSequenceExclusionContainer;
class ICameraControlManager;
class TCBoneAnimTarget;
class IMesh;
class TArchive;
class TFileName;
class IStreamSegment;
class IPointSpawnPlayer;
class TCinEventNode;
class TXMLPropertyFormatter;
class TScriptProjectileCallBack;
class ITriggerObjective;
class TScriptDef;
class IPickup;
class TAIController;
class TAI;
class TAIBaseControllerInfo;
class TAIControllerInfo;
class ICharacter;
class TAIAwarenessManager;
class TObjective;
class TIF_ScriptAPI;
class TIF_EngineAPI;
class TEInterface;
class IMasterCamera;





































class TGCoreInterface
{
public:
	static void SetGCoreInterface(TGCoreInterface* pGCoreInterface);

	static TGCoreInterface* GetGCoreInterface() { return sm_pGCoreInterface; }

	virtual void BindPlayerToInputStream(int) { }












	virtual void SortSingletonsForInit(TArray<IObject*>&) { }
	virtual void Init();
	virtual void InitPropertyFiles();
	virtual void DeInitPropertyFiles();
	virtual void InstanceInit();
	virtual void DeInit();
	virtual void SlayEd_Init();
	virtual void SlayEd_Deinit();
	virtual void ScriptAllocatorInit(TIF_Standard* pStandard, const TString& gameName);
	virtual void ScriptAllocatorDeinit(TIF_Standard* pStandard);
	virtual TSequenceExclusionContainer* GetExcludeSequenceInfo(TArray<const char*>&);
	virtual const char* ReportSurfaceMiniFlags(int index);
	virtual void ReportPathNodeSwitches(int index, const char** pName, const char** pDesc);
	virtual void DisplayDialogText(int, localization::TText, localization::TText, IObject*, float, const char*);
	virtual void KillDialogText();
	virtual const char** GetEnvAttackNames() = 0;
	virtual unsigned int GetEnvAttackCount() = 0;










	virtual TGlobalSettings_Debug& GetGlobalSettings_Debug() { return m_aGlobalSettings_Debug; }
	virtual TGlobalSettings_Mesh& GetGlobalSettings_Mesh() { return m_aGlobalSettings_Mesh; }
	virtual TGlobalSettings_Chunks& GetGlobalSettings_Chunks() { return m_aGlobalSettings_Chunks; }
	virtual TGlobalSettings_AssetDir& GetGlobalSettings_AssetDir() { return m_aGlobalSettings_AssetDir; }
	virtual float GetDefaultFOV() const = 0;

	virtual void InitConsole() { }
	virtual IMasterCamera* CreateCamera() = 0;
	virtual ICameraControlManager* CreateCameraManager();


	virtual bool Default_ObjectsFadeNearCamera() { return true; }
	virtual bool Default_CharactersFadeNearCamera() { return true; }
	virtual ICharacter* CreateCharacter(const char* ClassName) = 0;
	virtual void GetRelaunchParameters(TArray<TString>& dParam, TArray<TString>& dClearParam, const TString& mapname);
	virtual void GetAllBoneGroups(void* model, TArray<TCBoneAnimTarget>& dGroups);

	virtual void Event_MeshDestroyed(IMesh*) { }
	virtual void Event_ConsoleTweak(int) { }

	virtual bool SerializeSaveGame(TArchive&) { return true; }

	virtual void SortPostRender(TArray<IObject*>&) { }
	virtual bool GetDefaultPlayerMeshPath(TFileName&) { return false; }
	virtual bool GetDefaultPlayerScript(TString&) { return false; }

	virtual IObject* SpawnSegmentLoadTrigger(IStreamSegment*) const { return 0; }
	virtual bool IsSegmentLoadTriggerWaitingForLoad(IObject*) const { return false; }
	virtual bool IsSegmentLoadTriggerFinished(IObject*) const { return false; }
	virtual void SegmentSwitch(int, int) const { }
	virtual IPointSpawnPlayer* FindSpawnPoint(int index);

	virtual void ClearCheckpoint() { }

	virtual void PlayOutroMovie() { }

	virtual int GetStandardFontID() { return -1; }
	virtual void RegisterFonts() { }

	virtual TCinEventNode* ConstructCustomCinEvents(TXMLPropertyFormatter&, const char*) { return 0; }

	virtual TScriptProjectileCallBack* GetProjectileCallBack(unsigned int) { return 0; }
	virtual const char* GetGameName() const = 0;


	virtual bool ControllerCheatsEnabled() { return true; }
	virtual bool ActivateEndCredits() { return false; }
	virtual bool ActivateArenaMenu() { return false; }
	virtual void UnDeadstrip(bool bAlwaysTrue);


	virtual void InitRankStrings() { }
	virtual int ConvertStringToRank(const char* pString);
	virtual const char* ConvertRankToString(int rank);
	virtual void PrecacheCharacters();
	virtual void UncacheCharacters();
	virtual bool SetSequencerMap(const char* pMap, int spawnIndex);
	virtual void Nextmap();




	virtual void ObjectiveChanged(ITriggerObjective*) { }

	virtual void GetOnscreenDebugText(TArray<TString>&) { }
	virtual bool SingleSectorMode() { return false; }
	virtual void GetGameModeNames(TArray<TString>& dModeNames, TArray<int>& dModeFlags);


	virtual float GetParticleCollisionDistanceScale() { return 1.0f; }

	virtual bool AllowMapTrigger(const TString&) { return true; }

	virtual void DisableUnusedScriptdefs(TScriptDef*) { }

	virtual TScriptDef* GetEntityIDScriptDef(int) { return 0; }
	virtual IPickup* SpawnEntityIDPickup(int) { return 0; }
	virtual void PlayGlobalRumble(const char* rumbleName, float duration, float fadeUpTime, float fadeDownTime, bool loop, int rumbleSource, float range);
	virtual void Query_Players(TArray<IObject*>& players);
	virtual TGPropertyReader* GetPropReader(int readerID);




	virtual float* QueryMemoryBudgets(bool, bool) { return 0; }
	virtual void QueryMemoryBudgets(float* pDst, bool forcePS2, bool forceXbox);
	virtual bool UseTripleSegmentSystem() { return false; }

	virtual void Prop_SerializeLevelProperties(TScriptDef*) { }
	virtual TArray<const char*>& GetEntityIDPickupNames() { static TArray<const char*> nameList; return nameList; }
	virtual int GetNumberOfAIControllers();
	virtual void Prop_SerializeAIControllers(TScriptDef* pScriptDef);
	virtual TAIController* CreateAIController(unsigned int nTrait, TAI* pAI, TAIBaseControllerInfo* pInfo);
	virtual void CopyAIControllerTrait(unsigned int nTrait, TAIBaseControllerInfo* pSrc, TAIControllerInfo* pDst);
	virtual void SetAIControllerTrait(unsigned int nTrait, TAIControllerInfo* pDst);
	virtual TAI* CreateAI(ICharacter* pChar);
	virtual int GetAIDifficulty();
	virtual TAIAwarenessManager* CreateAwarenessManager(TAI* ai);







	virtual void OnMapCompleted() { }

	virtual void OnObjectiveTriggered(const TObjective&) { }

	virtual void BeginLoadMap() { }
	virtual void EndLoadMap() { }

private:
	static TGCoreInterface* sm_pGCoreInterface;
	TGlobalSettings_Debug m_aGlobalSettings_Debug;
	TGlobalSettings_Mesh m_aGlobalSettings_Mesh;
	TGlobalSettings_Chunks m_aGlobalSettings_Chunks;
	TGlobalSettings_AssetDir m_aGlobalSettings_AssetDir;
	TGPropertyReader* m_meshPropertyReader;
	TGPropertyReader* m_weaponPropertyReader;
	TGPropertyReader* m_ginPropertyReader;
	TArray<const char*> m_dRankStrings;
	bool bCachedCharacters;
};

#endif
