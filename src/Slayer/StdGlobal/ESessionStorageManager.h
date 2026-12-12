#ifndef ESESSIONSTORAGEMANAGER_H
#define ESESSIONSTORAGEMANAGER_H

#include "StdDynArray.h"
#include "StdString.h"

class TFile;
class TMemoryUnit;
class TSessionOverview;
enum TSessionSaveMode {};
enum ESessionErrorCodes {};















































































































































































class TSessionStorageManager
{
	ESessionErrorCodes m_lastError;
	bool m_fUseMUs;
	char m_chMUDrives[4][2];

public:
	~TSessionStorageManager() {}

	virtual int GetMemoryUnits(TArray<TMemoryUnit>&) { return 0; }
	virtual bool GetMemoryUnitChanges(TArray<TMemoryUnit>&, bool) { return false; }
	virtual int GetNumPorts() { return 0; }
	virtual int GetNumSlots() { return 0; }
	virtual void SetActiveMemoryUnit(int) {}
	virtual int GetActiveMemoryUnit() { return 0; }
	virtual int MountMemoryUnit(int, int, char*) { return 0; }
	virtual int UnMountMemoryUnit(int, int) { return 0; }
	virtual bool GetMemoryUnitInfo(char, TMemoryUnit*) { return false; }
	virtual bool HandleMemoryUnitChanges(int, int, TArray<TMemoryUnit>&) { return false; }
	virtual bool GetSaveGamePath(char, char*, char*, int, TSessionSaveMode) { return false; }
	virtual bool GetSessionFile(TString*, TFile**, TFile**, TFile**, TSessionSaveMode, TMemoryUnit*) { return false; }
	virtual bool GetFirstAvailableSession(TMemoryUnit*, TString*, char*, int, TSessionSaveMode) { return false; }
	virtual bool QueryForAvailableSession(TMemoryUnit*) { return true; }
	virtual bool CalculateSigniture(unsigned char*, const unsigned char&, unsigned int) { return true; }
	virtual bool FindSessions(TArray<TSessionOverview>&, TMemoryUnit*) { return false; }
	virtual bool RemoveSessionFile(const TString&, TMemoryUnit*) { return false; }
	virtual unsigned int GetSessionAccessTimestamp(const char*, const TMemoryUnit*) const { return 0; }
	virtual bool GetTitleDriveFreeSpace(unsigned int&, unsigned int&) { return false; }
	virtual bool ClearDefaultSessionFile() { return false; }
	virtual void ShellRebootToDashboard(char, int) {}
	virtual void GetSystemTime(unsigned int& timeHigh, unsigned int& timeLow) { timeHigh = timeLow = 0; }



	virtual void BeginMemoryCardPolling() {}
	virtual void EndMemoryCardPolling() {}
	virtual bool IsMemoryCardPolling() { return false; }

	virtual bool IsCurrentAsyncDone() { return true; }
	virtual bool WaitDoneAllAsyncProcesses() { return true; }

	virtual void UpdateMemoryCards() {}

	virtual void* GetMemCardManager() { return 0; }

	virtual bool PS2SerializeVariables(TString*, TMemoryUnit*, bool) { return false; }

	virtual char* GetSCEName() { return 0; }
	virtual void SetSCEName(const char*) {}
	virtual char* GetIconName() { return 0; }
	virtual void SetIconName(const char*) {}
	virtual unsigned int GetIconNameBreak() { return 0; }
	virtual void SetIconNameBreak(unsigned int) {}
	virtual char* GetSessionExtension() { return 0; }
	virtual void SetSessionExtension(const char*) {}
	virtual unsigned int GetNumSessions() { return 0; }
	virtual void SetNumSessions(unsigned int) {}


	virtual void UseMUs(bool fAllowMUs)
	{
		m_fUseMUs = fAllowMUs;
	}

	virtual bool CanUseMUs()
	{
		return m_fUseMUs;
	}
};

#endif
