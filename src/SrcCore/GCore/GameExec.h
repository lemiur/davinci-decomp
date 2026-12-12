#ifndef GAMEEXEC_H
#define GAMEEXEC_H
class TEInterface;
extern TEInterface* g_pGInterface;
#include "StdSimple.h"

#include "Manager_Base.h"
#include "StdString.h"

#include "StdMathMatrix.h"

class TGameInterface;
class TLightDescriptor;
class TConRenderOptions;
class TScriptDef;
enum TGAMESTATE { TGAMESTATE_INVENTORY = 1 };
class TPCollisionSystem;
class TGameLaunchScreen;
class TGameMapManager;
class TManager_Object;
class TManager_Time;
class TManager_Light;
class TDialogueEngine;
class TRenderManager;
class TTool_Material;

class TGameStatus
{
public:
	bool renderGame;
	bool mapLoaded;
	TString mapName;
	bool mapCompleted;
	bool gamePaused;
	float timeScale;
	bool input_holdingControl;
	bool input_holdingAlt;
};

class TGame
{
public:
	static float GetGravity();
	static float QueryTimeScale();
	void EndFrame(bool swap, bool);
	static unsigned int GetRenderFlags();
	static void InterceptWarning(TWarningCategory category, const char* pDesc);
	static void TimeScaleChange(void*);
	static void LightChange(void*);
	static void OnChangeInputStream(void* lpvData);
	static void OnChangeTargetInputStream(void* lpvData);
	static bool InterceptAbort(const char* pDesc);
	static bool (*EngineAbort)(const char*);
	static void (*EngineWarning)(TWarningCategory, const char*);
	void UniversalInput();
	ICharacter* GetPrimaryCharacter();
	ICharacter* GetSecondaryCharacter();
	void BindPlayerToInputStream(int inputStreamId);
	void BindTargetToInputStream(int inputStreamId);

	TGameInterface* m_pUI;
	TPCollisionSystem* m_pCollisionSystem;
	TGameLaunchScreen* m_lpLaunchScreen;
	float frameFOV;
	bool m_bFrozen;
	TString m_frameCapture_name;
	int m_frameCapture_frame;
	unsigned int m_sceneVersion;
	unsigned char unk20[0x18]; // m_dDisplayGameInfo, m_dIDDeleted
	TGameMapManager* m_pManager_Map;
	bool m_fullFrameElapsed;
	bool m_bNoPlayer;
	TArray<TManager_Base*> m_dManager;
	TManager_Object* m_pManagerObject;
	TManager_Time* m_pManagerTime;
	TManager_Light* m_pManagerLight;
	TDialogueEngine* m_pDialogueEngine;
	TRenderManager* m_pRender;
	TTool_Material* pTool_CharMaterial;
	TTool_Material* pTool_PropMaterial;
	unsigned int fpslimit_start;
	float m_elapsed;
	float m_targetLOD;
	float m_soundScale;
	float m_SFXScale;
	float m_musicScale;
	float m_VoiceScale;
	bool m_notifiedHeadphonesEnabled;
	bool m_relaunch;
	TString m_initScript;
	int m_initMesh;
	bool m_disabledNextmap;
	TGAMESTATE m_eGameState;
	TGAMESTATE GetGameState() const { return m_eGameState; }
	float m_mapElapsed;
	TGameStatus m_status;
	void* m_hndCheat;
	ICharacter* m_dummyBinding;
	IObject* m_pSelectedPlayer;
	int m_selectedIndex;
	TMatrix4 m_earMatrix;
	TLightDescriptor* m_testDynamicLight;
	TConRenderOptions* m_renderOptionsDirty;
	TArray<IObject*> m_dSingleton;
	bool m_consoleFrozen;
	bool m_wasCameraLocked;

	static bool AddSingletonsToInstanceContainer(TScriptDef* pScriptDef, int, void*);
};

extern TGame* gGame;

#endif
