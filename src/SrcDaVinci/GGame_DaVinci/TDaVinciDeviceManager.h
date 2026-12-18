#ifndef TDAVINCIDEVICEMANAGER_H
#define TDAVINCIDEVICEMANAGER_H

#include "INewGuiManager.h"
#include "PS2_SessionTypes.h"

class TArchive;

class TPlayerSessionHeader
{
public:
	TPlayerSessionHeader();
	bool Serialize(TArchive& arch);
	void GenerateNewRandomNumber();
	void GetSessionFileName(TString& sessionFileName);
	void SetSessionFileName(TString& sessionFileName);
	void GetSessionName(TString& sessionName);

	int m_randomNumber;
	int m_currentLevelIndex;
	char m_sessionName[9];
	char m_sessionFileName[9];
};

enum MemoryUnitState { };

class TDaVinciControllerManager
{
public:
	static TDaVinciControllerManager* m_spInstance;
	static TDaVinciControllerManager* GetInstance() { return m_spInstance; }
	static void Init();
	static void Release();
	void SetPrimaryStream(INPUT_STREAM stream);
	bool IsControllerAvailable(unsigned char port) const;
	INPUT_STREAM GetPrimaryStream() const { return m_primaryInputStream; }
	static bool IsPrimaryControllerAvailable() { return GetInstance()->IsControllerAvailable(GetInstance()->GetPrimaryStream()) == true; }

	INPUT_STREAM m_primaryInputStream;
};

class TDaVinciMemoryUnitManager
{
public:
	static TDaVinciMemoryUnitManager* m_spInstance;
	static TDaVinciMemoryUnitManager* GetInstance() { return m_spInstance; }
	static void Init();
	static void Release();
	void ClearLastKnownMemoryCard();
	int GetMemoryCardPort() const { return m_memoryCardPort; }
	const TString& GetNameToLoad() const { return m_nameToLoad; }
	const TString& GetNameToDelete() const { return m_nameToDelete; }
	Sessions::TMemoryUnit* GetMemoryUnit(int memoryCardPort);
	bool FormatMemoryUnit(int memoryCardPort);
	bool UpdateSessionHeadersInMemory();
	bool SaveCurrentSession();
	bool WriteCurrentSession();
	bool LoadSession(const TString& name);
	bool DeleteSession(const TString& name);
	bool HandlePopupReturnCode(TNewScreenItem* pCaller, int returnCode);
	bool StartSessionPreviewsLoading(TNewScreenItem* pCaller, int memoryCardPort, bool bSaveFlow);
	bool StartSessionDeleting(TNewScreenItem* pCaller, const TString& nameToDelete, int memoryCardPort, bool bDeleteConfirmed);
	bool StartSessionLoading(TNewScreenItem* pCaller, const TString& nameToLoad, int memoryCardPort);
	bool StartSessionSaving(TNewScreenItem* pCaller, const TString& nameToSave, int memoryCardPort, bool bOverWriteConfirmed, bool autosave);
	bool PollForMemoryCardStatus(TNewScreenItem* pCaller, int memoryCardPort);
	void GetSessionLastModifiedTimestamp(const TString& sessionName, TString& date, TString& time, int memoryCardPort);

	MemoryUnitState m_memoryUnitState;
	TString m_nameToSave;
	TString m_nameToDelete;
	TString m_nameToLoad;
	localization::TTextModified m_modifiedText;
	int m_memoryCardPort;
	TArray<TPlayerSessionHeader> m_dSessionHeaders;
	TArray<Sessions::TMemoryUnit> m_dMemoryUnits;
	INewGuiManager* m_pShell;
	unsigned int m_lastKnownMemoryCardID;
	Sessions::TSessionStorageInterface* m_pSessionStorageInterface;
};

#endif // TDAVINCIDEVICEMANAGER_H
