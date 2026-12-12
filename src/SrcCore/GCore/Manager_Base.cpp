#include "GameExec.h"
#include "Manager_Object.h"
#include "TGCoreInterface.h"
#include "ICameraControl.h"
#include "IMasterCamera.h"
#include "ICharacter.h"
#include "StdSimple.h"

TManager_Base* TManager_Base::s_pManager;
TStandardPersistent* TManager_Base::s_pPersistent;

static const unsigned int OBJECT_GROUP_PLAYER = 2;

























TStandardPersistent* TStandardPersistent::Get(bool required) { return TManager_Base::s_pPersistent; }

void TStandardPersistent::Create()
{

	static const TIDString idMasterCamera(TIDStringLiteral("Master camera"));
	m_pMasterCamera = TGCoreInterface::GetGCoreInterface()->CreateCamera();
	m_pMasterCamera->id = gGame->m_pManagerObject->AllocSingularId();
	m_pMasterCamera->m_instanceName = idMasterCamera;
	m_idMasterCamera = m_pMasterCamera->id;
	IInstance::SetCameraTransform(&m_pMasterCamera->Mtx_GetWorld());


	static const TIDString idCameraManager(TIDStringLiteral("camera manager"));
	m_pCameraManager = ICameraControlManager::GetCameraControlManager();
	m_pCameraManager->id = gGame->m_pManagerObject->AllocSingularId();
	m_pCameraManager->m_instanceName = idCameraManager;
	m_idCameraManager = m_pCameraManager->id;
}


void TStandardPersistent::Create(const TString& playerClass, int playerMesh)
{
	Create();


	pCharacter = TGCoreInterface::GetGCoreInterface()->CreateCharacter(*playerClass);
	if (pCharacter)
	{
		static const TIDString idPlayer1(TIDStringLiteral("Player1"));
		idCharacter = gGame->m_pManagerObject->AllocSingularId();
		pCharacter->id = idCharacter;
		pCharacter->m_instanceName = idPlayer1;
		pCharacter->Set_Mesh(playerMesh);
		pCharacter->UnGhost();
		pCharacter->m_aObjectGroup = OBJECT_GROUP_PLAYER;
		pCharacter->inputId = 0;
		IInstance::SetPlayerTransform(&pCharacter->Mtx_GetWorld());
	}
	else
		gGame->m_bNoPlayer = true;

}
void TStandardPersistent::AddAndInit()
{
	gGame->m_pManagerObject->Add_Persistent(m_pMasterCamera, false);
	gGame->m_pManagerObject->Add_Persistent(m_pCameraManager, false);

	if (pCharacter)
	{

		if (!gGame->m_pManagerObject->Add_Persistent(pCharacter, false))
			IStandard->base.pAbort(*TString("Failed to initialize the primary character!"));



		pCharacter->SetCamera(m_pMasterCamera);


		pCharacter->m_bIsPlayer = true;
	}
}
// void TStandardPersistent::FinishLoad() // NONMATCHING: needs TEInterface::pDynamicParams in EGInterface.h
// {
// 	gGame->BindPlayerToInputStream(IStandard->base.pIF->pDynamicParams->inputstream);
// }





// TManager_Base::TManager_Base(TGameStatus* pStatus) // NONMATCHING: needs TEInterface::pSaxParser in EGInterface.h
// {
// 	m_pGameStatus = pStatus;

// 	if (gGame)
// 		gGame->m_dManager.Add(this);

// 	g_pGInterface->pSaxParser = TSaxParser::CreateParser(SAX_PARSIFAL);

// }
// TManager_Base::~TManager_Base() // NONMATCHING: needs TEInterface::pSaxParser in EGInterface.h
// {
// 	TSaxParser::DestroyParser(g_pGInterface->pSaxParser);
// 	g_pGInterface->pSaxParser = 0;
// }

void TManager_Base::CreatePersistent(const TString& playerName, int playerMesh)
{

	s_pPersistent = new TStandardPersistent;
	s_pPersistent->Create(playerName, playerMesh == -1 ? gGame->m_initMesh : playerMesh);
}






void TManager_Base::RemovePersistent()
{
	delete s_pPersistent;
	s_pPersistent = 0;
}






// UNWRITTEN: /* static */ unsigned char TManager_Base::ConvertMapName(const TString& inputName, TFileName& outputName)
// {
//   TArray foundMatches;
//   TFileName fileName;
//   TFileName search;






































// }




void TManager_Base::Game_SetManager(TManager_Base* pValue) { s_pManager = pValue; }



TManager_Base* TManager_Base::Game_GetManager() { return s_pManager; }
