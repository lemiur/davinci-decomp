#include "RenderInterface.h"
#include "EGInterface.h"
#include "StdString.h"

TIF_Standard_RenderToEngine* IRenderToEngine;
TIF_Render* IRenderInterface;


// flags: -inline noauto
// RenderConnectLibrary calls CompleteInterface out of line at 0x496b1c.















































void CompleteInterface(TIF_Standard_RenderToEngine* pDst, void* _pWindowHandle)
{
	TIF_Standard* pGet = StdGetInterface();
	pDst->base = pGet->base;






	pDst->pWindowHandle = _pWindowHandle;

}










TIF_Render* RenderConnectLibrary(const TString& pPath, void* pData)
{




	IRenderToEngine = new TIF_Standard_RenderToEngine;
	IRenderToEngine->DisplayOnscreenText = gI->DisplayOnscreenText;

	CompleteInterface(IRenderToEngine, pData);


	TIF_Render* pRet = _R_PS2_InterfaceCreate(IRenderToEngine, pData);






	if (!pRet)
	{



		IStandard->base.pAbort(*TString("Couldn't link to render library '%s'", *pPath));
	}





	if (!CmpInterface(pRet, "Rasterize driver", sizeof(TIF_Render), 0x20000))
		IStandard->base.pAbort(*TString("Incompatible render driver versions!"));



	IRenderInterface = pRet;
	return pRet;
}

bool RenderDisconnectLibrary(TIF_Render* pIF)
{




	bool status = _R_PS2_InterfaceDestroy(pIF);






	delete IRenderToEngine;
	return status;
}
