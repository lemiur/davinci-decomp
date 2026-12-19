#include "GameTool.h"
#include "stdMemory.h"




















bool TGameTool::Execute(const TString& mode, const TString&)
{
	bool bScript = !StrICmp(*mode, *TString("Script"));



	return bScript;


}
