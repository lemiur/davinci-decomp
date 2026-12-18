#ifndef TDAVINCILOADSAVEINTERFACE_H
#define TDAVINCILOADSAVEINTERFACE_H

#include "TDaVinciDeviceManager.h"
#include "Main.h"

class TFileInterface;

// The session data is shared by the load/save interface and the shell menus.
class TLevelData
{
public:
	bool m_bUnlocked;
	bool m_bArtifactUnlocked;
	bool m_bPlanetUnlocked;
	bool m_bCoinUnlocked;
};

class TCheckpointData
{
public:
	int m_checkpointIndex;
	unsigned char m_checkpointData[40960];
	bool m_bLevelArtifactUnlocked;
	bool m_bLevelPlanetUnlocked;
	bool m_bLevelCoinUnlocked;
	void Clear() { m_checkpointIndex = -1; m_bLevelCoinUnlocked = false; m_bLevelArtifactUnlocked = false; m_bLevelPlanetUnlocked = false; } // name not recorded (always inlined)
};

class TPlayerSession
{
public:
	TPlayerSessionHeader m_header;
	TCheckpointData m_checkpointData;
	float m_musicVolume;
	float m_effectsVolume;
	float m_dialogueVolume;
	unsigned char m_combatDifficultyLevel;
	unsigned char m_puzzleDifficultyLevel;
	unsigned char m_controllerConfiguration;
	unsigned char m_resolutionLevel;
	bool m_bSubtitlesOn;
	bool m_bVibrationOn;
	bool m_bVoicesInEnglish;
	bool m_bInfiniteHealthCheatEnabled;
	bool m_bDoubleHealthCheatEnabled;
	bool m_bLevelsCheatEnabled;
	bool m_bDatabaseCheatEnabled;
	bool m_bStrongFistAttacksEnabled;
	bool m_bStrongWeaponAttacksEnabled;
	bool m_bEverythingUnlockedCheatEnabled;

	unsigned int m_dUnlockedVisualDatabaseFields[300];
	TLevelData m_dLevelData[LEVEL_Count];
	// CompleteCurrentLevel -- Banks the level's collectibles and unlocks the next level, plus the bonus
	// levels after M01 and M09 (name not recorded: inlined in TDaVinciLoadSaveInterface::EndLevel).
	void CompleteCurrentLevel()
	{
		int levelIndex = m_header.m_currentLevelIndex;
		if (m_checkpointData.m_bLevelArtifactUnlocked == true)
			m_dLevelData[levelIndex].m_bArtifactUnlocked = true;
		if (m_checkpointData.m_bLevelCoinUnlocked == true)
			m_dLevelData[levelIndex].m_bCoinUnlocked = true;
		if (m_checkpointData.m_bLevelPlanetUnlocked == true)
			m_dLevelData[levelIndex].m_bPlanetUnlocked = true;
		m_dLevelData[levelIndex + 1].m_bUnlocked = true;
		m_header.m_currentLevelIndex = levelIndex + 1;
		if (levelIndex == LEVEL_M01)
			m_dLevelData[LEVEL_M10].m_bUnlocked = true;
		if (levelIndex == LEVEL_M09)
			m_dLevelData[LEVEL_M11].m_bUnlocked = true;
	}

	void Debug_UnlockEntireVisualDatabase();
	int CountPlanetsUnlocked() const;
	int CountCoinsUnlocked() const;
	int CountArtifactsUnlocked() const;
	bool IsLevelPlanetUnlocked(int levelIndex) const;
	bool IsLevelCoinUnlocked(int levelIndex) const;
	bool IsLevelArtifactUnlocked(int levelIndex) const;
	bool IsLevelUnlocked(int levelIndex) const;
	bool IsVisualDatabaseFieldUnlocked(TIDString field) const;
	bool UnlockVisualDatabaseField(TIDString& fieldToUnlock);
	bool SerializeSessionOut(TFileInterface* pFile);
	bool SerializeSessionIn(TFileInterface* pFile);
	static bool CompareMemoryToSignature(const unsigned char* memory, unsigned int size, const unsigned char* inSignature);
	bool SerializeBody(TArchive& arch);
	void NameSession(TString& sessionName);
	void RestoreDefaultSettings();
	TPlayerSession();
};

class TDaVinciLoadSaveInterface
{
public:
	TPlayerSession* m_pCurrentSession;
	Sessions::TSessionStorageInterface* m_pSessionStorageInterface;
	static bool m_sbLevelBegan;
	static TDaVinciLoadSaveInterface* m_pInstance;
	static TDaVinciLoadSaveInterface* GetInstance() { return m_pInstance; }
	void ClearCheckpoint();
	void RestoreLastCheckpoint();
	int GetLastCheckPoint();
	void SaveCheckpoint(int checkpointIndex, bool);
	bool IsCurrentLevelPlanetUnlocked() const;
	bool IsCurrentLevelCoinUnlocked() const;
	bool IsCurrentLevelArtifactUnlocked() const;
	void UnlockCurrentLevelPlanet();
	void UnlockCurrentLevelCoin();
	void UnlockCurrentLevelArtifact();
	void EndLevel();
	void BeginLevel();
	void UpdateSessionSettings();
	void UnloadCurrentSession();
	void SetCurrentSession(TPlayerSession* playerSession);
	TPlayerSession* GetCurrentSession() const;
	static void Release();
	static void Init();
};

#endif
