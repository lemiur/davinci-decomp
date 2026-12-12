// EngineScript.cpp -- game script interface lifetime and frame updates
#include "EngineMain.h"
#include "GameAPI.h"

















void ScriptInit(const TString& scriptName)
{
	TStaticParams& opt = *gI->pStaticParams;

	gI->pScript = static_cast<TIF_ScriptAPI*>(_G_Main_InterfaceCreate(gI->pEngine, gI));

	if (!gI->pScript)
		IStandard->base.pAbort(*TString("Couldn't load script DLL %s", *scriptName));

	if (opt.inToolMode)
		gI->pScript->ScriptExecute(opt.toolDesc, opt.toolData);
	else
		gI->pScript->Init();
}
void ScriptTerm()
{
	if (gI->pScript)
	{


		_G_Main_InterfaceDestroy(gI->pScript);

		gI->pScript = 0;
	}
}
bool ScriptUpdate(float elapsed, bool isActive)
{
	if (!gI->pScript->Tick(elapsed, isActive))
		return false;

	gI->pEngine->InternalTick(elapsed, isActive);
	return true;
}
