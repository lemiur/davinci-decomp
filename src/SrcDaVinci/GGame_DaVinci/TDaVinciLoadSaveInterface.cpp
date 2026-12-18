#include "TDaVinciLoadSaveInterface.h"











// UNWRITTEN: TPlayerSessionHeader::TPlayerSessionHeader()
// {




// }







// UNWRITTEN: void TPlayerSessionHeader::GetSessionName(TString& sessionName)
// {

// }


// UNWRITTEN: void TPlayerSessionHeader::SetSessionFileName(TString& sessionFileName)
// {

// }

// UNWRITTEN: void TPlayerSessionHeader::GetSessionFileName(TString& sessionFileName)
// {

// }

// UNWRITTEN: void TPlayerSessionHeader::GenerateNewRandomNumber()
// {

// }

// UNWRITTEN: unsigned char TPlayerSessionHeader::Serialize(TArchive& arch)
// {






// }























































// UNWRITTEN: TPlayerSession::TPlayerSession()
// {
//   int i;


























// }

// UNWRITTEN: void TPlayerSession::RestoreDefaultSettings()
// {
















// }

// UNWRITTEN: void TPlayerSession::NameSession(TString& sessionName)
// {

// }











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

// UNWRITTEN: unsigned char TPlayerSession::IsLevelUnlocked(int levelIndex) const
// {

// }

// UNWRITTEN: unsigned char TPlayerSession::IsLevelArtifactUnlocked(int levelIndex) const
// {

// }

// UNWRITTEN: unsigned char TPlayerSession::IsLevelCoinUnlocked(int levelIndex) const
// {

// }

// UNWRITTEN: unsigned char TPlayerSession::IsLevelPlanetUnlocked(int levelIndex) const
// {

// }

// UNWRITTEN: int TPlayerSession::CountArtifactsUnlocked() const
// {
//   int counter;
//   int i;







// }

// UNWRITTEN: int TPlayerSession::CountCoinsUnlocked() const
// {
//   int counter;
//   int i;







// }

// UNWRITTEN: int TPlayerSession::CountPlanetsUnlocked() const
// {
//   int counter;
//   int i;







// }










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
