#include "TDaVinciLoadSaveInterface.h"
#include "GO.h"
#include "DaVinciSaveSystem.h"
// UnlockCurrentLevel* inline IsCurrentLevel*Unlocked, which the unit defines after them:
// flags: -inline deferred
#include "StdMapSequencer.h"
#include "EGInterface.h"
#include "Main.h"




TPlayerSessionHeader::TPlayerSessionHeader()
{
	m_randomNumber = 0;
	m_currentLevelIndex = 0;


}







void TPlayerSessionHeader::GetSessionName(TString& sessionName)
{
	sessionName = m_sessionName;
}


void TPlayerSessionHeader::SetSessionFileName(TString& sessionFileName)
{
	sessionFileName.ToBuffer(m_sessionFileName, sizeof(m_sessionFileName));
}

void TPlayerSessionHeader::GetSessionFileName(TString& sessionFileName)
{
	sessionFileName = m_sessionFileName;
}

void TPlayerSessionHeader::GenerateNewRandomNumber()
{
	m_randomNumber = TGO::RandInt(0x7fffffff);
}

bool TPlayerSessionHeader::Serialize(TArchive& arch)
{
	arch << m_randomNumber;
	arch << m_currentLevelIndex;

	arch.Serialize(m_sessionName, sizeof(m_sessionName));

	return arch.errorMessage == 0;
}























































// UNWRITTEN: TPlayerSession::TPlayerSession()
// {
//   int i;


























// }

// UNWRITTEN: void TPlayerSession::RestoreDefaultSettings()
// {
















// }

void TPlayerSession::NameSession(TString& sessionName)
{
	sessionName.ToBuffer(m_header.m_sessionName, sizeof(m_header.m_sessionName));
}











// UNWRITTEN: unsigned char TPlayerSession::SerializeBody(TArchive& arch)
// {
//   int i;
//   int i;
































// }

// UNWRITTEN: /* static */ unsigned char TPlayerSession::CompareMemoryToSignature(const unsigned char* memory, unsigned int size, const unsigned char* inSignature)
// {
//   unsigned char signature[20];








// }
// UNWRITTEN: unsigned char TPlayerSession::SerializeSessionIn(TFileInterface* pFile)
// {
//   TSessionSerializer serializer;
//   TFileMemory fileMemory;
//   TArchiveReadFile archive;
//   TFileMemory fileMemory;
//   TArchiveReadFile archive;































// }

// UNWRITTEN: unsigned char TPlayerSession::SerializeSessionOut(TFileInterface* pFile)
// {
//   TSessionSerializer serializer;
//   TFileMemory fileMemory;
//   TArchiveWriteFile archive;
//   TFileMemory fileMemory;
//   TArchiveWriteFile archive;































// }

// UNWRITTEN: unsigned char TPlayerSession::UnlockVisualDatabaseField(TIDString& fieldToUnlock)
// {
//   TDaVinciDatabaseField field;
//   TDaVinciDatabaseCategory parentCategory;
//   int i;




















// }

// UNWRITTEN: unsigned char TPlayerSession::IsVisualDatabaseFieldUnlocked(TIDString field) const
// {
//   int i;








// }

bool TPlayerSession::IsLevelUnlocked(int levelIndex) const
{
	return m_dLevelData[levelIndex].m_bUnlocked;
}

bool TPlayerSession::IsLevelArtifactUnlocked(int levelIndex) const
{
	return m_dLevelData[levelIndex].m_bArtifactUnlocked;
}

bool TPlayerSession::IsLevelCoinUnlocked(int levelIndex) const
{
	return m_dLevelData[levelIndex].m_bCoinUnlocked;
}

bool TPlayerSession::IsLevelPlanetUnlocked(int levelIndex) const
{
	return m_dLevelData[levelIndex].m_bPlanetUnlocked;
}

int TPlayerSession::CountArtifactsUnlocked() const
{
	int counter = 0;

	for (int i = 0; i < LEVEL_Count; i++)
	{
		if (m_dLevelData[i].m_bArtifactUnlocked == true)
			counter++;
	}

	return counter;
}

int TPlayerSession::CountCoinsUnlocked() const
{
	int counter = 0;

	for (int i = 0; i < LEVEL_Count; i++)
	{
		if (m_dLevelData[i].m_bCoinUnlocked == true)
			counter++;
	}

	return counter;
}

int TPlayerSession::CountPlanetsUnlocked() const
{
	int counter = 0;

	for (int i = 0; i < LEVEL_Count; i++)
	{
		if (m_dLevelData[i].m_bPlanetUnlocked == true)
			counter++;
	}

	return counter;
}










// UNWRITTEN: void TPlayerSession::Debug_UnlockEntireVisualDatabase()
// {
//   TArray dAllFields;
//   int i;
//   TIDString fieldName;
//   TDaVinciDatabaseField newField;
//   TDaVinciDatabaseCategory parentCategory;













// }












































































































// UNWRITTEN: /* static, or a member that never reads this */ void TDaVinciLoadSaveInterface::Init()
// {


// }

// UNWRITTEN: /* static, or a member that never reads this */ void TDaVinciLoadSaveInterface::Release()
// {





// }




TPlayerSession* TDaVinciLoadSaveInterface::GetCurrentSession() const { return m_pCurrentSession; }

void TDaVinciLoadSaveInterface::SetCurrentSession(TPlayerSession* playerSession)
{
	if (m_pCurrentSession)
	{
		delete m_pCurrentSession;
		m_pCurrentSession = 0;
	}

	m_pCurrentSession = playerSession;
	UpdateSessionSettings();
}

void TDaVinciLoadSaveInterface::UnloadCurrentSession()
{
	if (m_pCurrentSession)
	{
		delete m_pCurrentSession;
		m_pCurrentSession = 0;
	}

	m_pCurrentSession = new TPlayerSession;
	UpdateSessionSettings();
}

// UNWRITTEN: void TDaVinciLoadSaveInterface::UpdateSessionSettings()
// {
//   int newResolution;
//   int oldResolution;


















































// }

void TDaVinciLoadSaveInterface::BeginLevel()
{
	m_sbLevelBegan = true;


	int currentMapIndex = IStandard->base.pIF->pMapSequencer->GetIndexOfCurrentMap();

	if (currentMapIndex > 0)

		m_pCurrentSession->m_header.m_currentLevelIndex = currentMapIndex;

}

void TDaVinciLoadSaveInterface::EndLevel()
{
	m_pCurrentSession->CompleteCurrentLevel();
	ClearCheckpoint();
}

void TDaVinciLoadSaveInterface::UnlockCurrentLevelArtifact() // NONMATCHING: 12/27, retail keeps &m_checkpointData in a register across the inlined IsCurrentLevel*Unlocked and tests its result with branches
{
	if (IsCurrentLevelArtifactUnlocked() != true)


		m_pCurrentSession->m_checkpointData.m_bLevelArtifactUnlocked = true;
}

void TDaVinciLoadSaveInterface::UnlockCurrentLevelCoin() // NONMATCHING: 12/27, retail keeps &m_checkpointData in a register across the inlined IsCurrentLevel*Unlocked and tests its result with branches
{
	if (IsCurrentLevelCoinUnlocked() != true)


		m_pCurrentSession->m_checkpointData.m_bLevelCoinUnlocked = true;
}

void TDaVinciLoadSaveInterface::UnlockCurrentLevelPlanet() // NONMATCHING: 12/27, retail keeps &m_checkpointData in a register across the inlined IsCurrentLevel*Unlocked and tests its result with branches
{
	if (IsCurrentLevelPlanetUnlocked() != true)


		m_pCurrentSession->m_checkpointData.m_bLevelPlanetUnlocked = true;
}

bool TDaVinciLoadSaveInterface::IsCurrentLevelArtifactUnlocked() const
{
	if (m_pCurrentSession->m_checkpointData.m_bLevelArtifactUnlocked == true)
		return true;




	return m_pCurrentSession->IsLevelArtifactUnlocked(m_pCurrentSession->m_header.m_currentLevelIndex) == true;


}

bool TDaVinciLoadSaveInterface::IsCurrentLevelCoinUnlocked() const
{
	if (m_pCurrentSession->m_checkpointData.m_bLevelCoinUnlocked == true)
		return true;




	return m_pCurrentSession->IsLevelCoinUnlocked(m_pCurrentSession->m_header.m_currentLevelIndex) == true;


}

bool TDaVinciLoadSaveInterface::IsCurrentLevelPlanetUnlocked() const
{
	if (m_pCurrentSession->m_checkpointData.m_bLevelPlanetUnlocked == true)
		return true;




	return m_pCurrentSession->IsLevelPlanetUnlocked(m_pCurrentSession->m_header.m_currentLevelIndex) == true;


}




void TDaVinciLoadSaveInterface::SaveCheckpoint(int checkpointIndex, bool)
{

	m_pCurrentSession->m_checkpointData.m_checkpointIndex = checkpointIndex;
	TFileMemory file;
	file.Open(0, sizeof(m_pCurrentSession->m_checkpointData.m_checkpointData));
	TArchiveWriteFile archive(file, false);
	ISaveLinker::SerializeSaveData(archive);



	MemCpy(m_pCurrentSession->m_checkpointData.m_checkpointData, file.GetData(), sizeof(m_pCurrentSession->m_checkpointData.m_checkpointData));
}


int TDaVinciLoadSaveInterface::GetLastCheckPoint()
{
	return m_pCurrentSession->m_checkpointData.m_checkpointIndex;
}

// UNWRITTEN: void TDaVinciLoadSaveInterface::RestoreLastCheckpoint()
// {
//   IDaVinciCheckpointSpawn* checkpointSpawn;
//   TFileMemory file;
//   TArchiveReadFile archive;
























// }


void TDaVinciLoadSaveInterface::ClearCheckpoint()
{
	m_pCurrentSession->m_checkpointData.Clear();
}
