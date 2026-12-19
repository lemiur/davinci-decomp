#ifndef TGDAVINCIINTERFACE_H
#define TGDAVINCIINTERFACE_H

#include "TGCoreInterface.h"
#include "StdIDString.h"
#include "StdString.h"

class IPickupDaVinci;
class TXMLPropertyFormatter;

// These game options are accessed through the Da Vinci interface by the shell.
class TDaVinciGameOptions
{
public:
	bool m_RenderAHO;
	bool m_EnableMouseSmoothing;
	bool m_RenderLedgeShimmyDebugInfo;
	bool m_RenderPushObjectGrid;
	bool m_bDebugPhysics;
	bool m_bLoadPersistentData;
	bool m_CivilianDebug;
	bool m_loadSessionFromIOP;
	bool m_checkpointLoaded;
	bool m_DrawSpline;
	bool m_bVerminDebug;
	int m_CameraIndex;
	int m_CombatCameraMode;
	int m_CheckpointIndex;
	int m_lastMapIndex;
	int m_playerOneInputStream;
	TString m_MapEntranceName;
	TString m_outroMovie;
	float m_autoSolveTimer;
	void Tick(float elapsed);
	static void Init();
	TDaVinciGameOptions();
	void AddConstants();
	static TDaVinciGameOptions* GetInstance() { if (!sm_pInstance) Init(); return sm_pInstance; }

private:
	static TDaVinciGameOptions* sm_pInstance;
};





















































class TSimplePickup
{
public:
	void XML_Serialize(TXMLPropertyFormatter& f);
	TSimplePickup() : m_class(7) {}
	unsigned int m_class;
	TString m_name;
	TString m_meshPath;
	TString m_meshName;
	TString m_iconName;
	TString m_pickupSoundName;
	TString m_putdownSoundName;
	TString m_useSoundName;
	TString m_bounceSoundName;
};
class TPickupList
{
public:
	// void XML_Serialize(TXMLPropertyFormatter& f) // NONMATCHING: needs XML_ElementList in TXMLPropertyFormatter.h
	// {
	// 	f.XML_ElementList("SimplePickup", m_pickups, 0x7fffffff);
	// }
	TArray<TSimplePickup> m_pickups;
};

class TGDaVinciInterface : public TGCoreInterface
{
public:
	virtual void BindPlayerToInputStream(int);
	virtual void SortSingletonsForInit(TArray<IObject*>&);
	virtual void Init();
	virtual void InstanceInit();
	virtual void DeInit();
	virtual void SlayEd_Init();
	virtual void SlayEd_Deinit();
	virtual void ScriptAllocatorInit(TIF_Standard* pStandard, const TString& gameName);
	virtual void ScriptAllocatorDeinit(TIF_Standard* pStandard);
	virtual TSequenceExclusionContainer* GetExcludeSequenceInfo(TArray<const char*>&);
	virtual const char* ReportSurfaceMiniFlags(int index);
	virtual void DisplayDialogText(int, localization::TText, localization::TText, IObject*, float, const char*);
	virtual const char** GetEnvAttackNames();
	virtual void InitConsole();
	virtual IMasterCamera* CreateCamera();
	virtual ICameraControlManager* CreateCameraManager();
	virtual ICharacter* CreateCharacter(const char* ClassName);
	virtual void GetRelaunchParameters(TArray<TString>& dParam, TArray<TString>& dClearParam, const TString& mapname);
	virtual bool SerializeSaveGame(TArchive&);
	virtual void SortPostRender(TArray<IObject*>&);
	virtual bool GetDefaultPlayerMeshPath(TFileName&);
	virtual bool GetDefaultPlayerScript(TString&);
	virtual IObject* SpawnSegmentLoadTrigger(IStreamSegment*) const;
	virtual bool IsSegmentLoadTriggerWaitingForLoad(IObject*) const;
	virtual bool IsSegmentLoadTriggerFinished(IObject*) const;
	virtual void SegmentSwitch(int, int) const;
	virtual IPointSpawnPlayer* FindSpawnPoint(int index);
	virtual void PlayOutroMovie();
	virtual int GetStandardFontID();
	virtual void RegisterFonts();
	virtual TCinEventNode* ConstructCustomCinEvents(TXMLPropertyFormatter&, const char*);
	virtual TScriptProjectileCallBack* GetProjectileCallBack(unsigned int);
	virtual void UnDeadstrip(bool bAlwaysTrue);
	virtual void GetGameModeNames(TArray<TString>& dModeNames, TArray<int>& dModeFlags);
	virtual TScriptDef* GetEntityIDScriptDef(int);
	virtual IPickup* SpawnEntityIDPickup(int);
	virtual float* QueryMemoryBudgets(bool, bool);
	virtual TArray<const char*>& GetEntityIDPickupNames();
	virtual int GetNumberOfAIControllers();
	virtual void Prop_SerializeAIControllers(TScriptDef* pScriptDef);
	virtual TAIController* CreateAIController(unsigned int nTrait, TAI* pAI, TAIBaseControllerInfo* pInfo);
	virtual void CopyAIControllerTrait(unsigned int nTrait, TAIBaseControllerInfo* pSrc, TAIControllerInfo* pDst);
	virtual void SetAIControllerTrait(unsigned int nTrait, TAIControllerInfo* pDst);
	virtual TAI* CreateAI(ICharacter* pChar);
	virtual TAIAwarenessManager* CreateAwarenessManager(TAI* ai);
	virtual void OnMapCompleted();
	virtual void OnObjectiveTriggered(const TObjective&);
	virtual float GetDefaultFOV() const { return 80.0f; }
	virtual const char* GetGameName() const { return "DaVinci"; }
	static TDaVinciGameOptions* GetOptions() { return static_cast<TGDaVinciInterface*>(GetGCoreInterface())->m_pDaVinciOptions; }

	virtual unsigned int GetEnvAttackCount() { return 7; }




	virtual bool UseTripleSegmentSystem() { return true; }
	virtual ~TGDaVinciInterface();
	virtual void AddRelaunchParameters(const TString&);
	virtual void DisplayDialogText(int, const char*, IObject*, float, const char*);

	static TGDaVinciInterface* GetInterface();
	TDaVinciGameOptions* m_pDaVinciOptions;
	TArray<int> m_segmentGhostedCharacters;
	bool m_bodyDragging;
	TPickupList m_pickupList;
};

#endif
