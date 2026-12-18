#include "TDaVinciLoadSaveInterface.h"
#include "GO.h"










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

	for (int i = 0; i < 12; i++)
	{
		if (m_dLevelData[i].m_bArtifactUnlocked == true)
			counter++;
	}

	return counter;
}

int TPlayerSession::CountCoinsUnlocked() const
{
	int counter = 0;

	for (int i = 0; i < 12; i++)
	{
		if (m_dLevelData[i].m_bCoinUnlocked == true)
			counter++;
	}

	return counter;
}

int TPlayerSession::CountPlanetsUnlocked() const
{
	int counter = 0;

	for (int i = 0; i < 12; i++)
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




// UNWRITTEN: TPlayerSession* TDaVinciLoadSaveInterface::GetCurrentSession() const { }

// UNWRITTEN: void TDaVinciLoadSaveInterface::SetCurrentSession(TPlayerSession* playerSession)
// {








// }

// UNWRITTEN: void TDaVinciLoadSaveInterface::UnloadCurrentSession()
// {








// }

// UNWRITTEN: void TDaVinciLoadSaveInterface::UpdateSessionSettings()
// {
//   int newResolution;
//   int oldResolution;


















































// }

// UNWRITTEN: void TDaVinciLoadSaveInterface::BeginLevel()
// {
//   int currentMapIndex;








// }

// UNWRITTEN: void TDaVinciLoadSaveInterface::EndLevel()
// {


// }
// UNWRITTEN: void TDaVinciLoadSaveInterface::UnlockCurrentLevelArtifact()
// {





// }
// UNWRITTEN: void TDaVinciLoadSaveInterface::UnlockCurrentLevelCoin()
// {





// }
// UNWRITTEN: void TDaVinciLoadSaveInterface::UnlockCurrentLevelPlanet()
// {





// }
// UNWRITTEN: unsigned char TDaVinciLoadSaveInterface::IsCurrentLevelArtifactUnlocked() const
// {










// }
// UNWRITTEN: unsigned char TDaVinciLoadSaveInterface::IsCurrentLevelCoinUnlocked() const
// {










// }
// UNWRITTEN: unsigned char TDaVinciLoadSaveInterface::IsCurrentLevelPlanetUnlocked() const
// {










// }




// UNWRITTEN: void TDaVinciLoadSaveInterface::SaveCheckpoint(int checkpointIndex, bool)
// {
//   TFileMemory file;
//   TArchiveWriteFile archive;








// }


// UNWRITTEN: int TDaVinciLoadSaveInterface::GetLastCheckPoint()
// {

// }

// UNWRITTEN: void TDaVinciLoadSaveInterface::RestoreLastCheckpoint()
// {
//   IDaVinciCheckpointSpawn* checkpointSpawn;
//   TFileMemory file;
//   TArchiveReadFile archive;
























// }


// UNWRITTEN: void TDaVinciLoadSaveInterface::ClearCheckpoint()
// {

// }
