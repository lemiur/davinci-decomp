// consolecommands.cpp -- built-in console commands
#include "consolecommands.h"

















// L_StringSort -- Compare list entries without regard to case.
int L_StringSort(const TString* p1, const TString* p2)
{
	return StrICmp(p1->pData, p2->pData);
}
// TConsoleCommandHelp::Execute -- Print command names in alphabetical order.
bool TConsoleCommandHelp::Execute(const TArray<TString>&)
{
	g_lpConsole->printf("");
	g_lpConsole->printf("Available commands:");
	g_lpConsole->printf("___________________");

	TArray<TString> helpList;
	helpList.Reserve(g_lpConsole->Commands().Count());
	g_lpConsole->Commands().GetCommandStrings(helpList);

	helpList.Sort(L_StringSort);
	for (int i = 0, len = helpList.Length(); i < len; ++i)
	{

		g_lpConsole->printf(helpList[i].pData);
	}

	g_lpConsole->printf("");

	return true;
}
// TConsoleCommandListVars::Execute -- Print registered variables in alphabetical order.
bool TConsoleCommandListVars::Execute(const TArray<TString>&)
{
	TArray<TString> varList;
	g_lpConsole->Variables().GetList(varList);

	varList.Sort(L_StringSort);
	for (int i = 0, len = varList.Length(); i < len; ++i)
	{

		g_lpConsole->printf(varList[i].pData);
	}
	g_lpConsole->printf("");

	return true;
}






// TConsoleCommandSet::TConsoleCommandSet
TConsoleCommandSet::TConsoleCommandSet()
{
	m_strUsage.Set("set <variable> <value>");
}
// TConsoleCommandSet::Execute -- Accept a separate value or a name and value joined by a colon or equals sign.
bool TConsoleCommandSet::Execute(const TArray<TString>& dArgs)
{
	if (dArgs.Length() > 1)
	{
		const char* lpszVar;
		TArray<TString> dList;

		const char* lpszVal = 0;
		lpszVar = *dArgs[1];

		if (dArgs.Length() > 2)
		{
			lpszVal = *dArgs[2];
		}
		else
		{
			dArgs[1].GetMultiDelimited(dList, 2, ":=", false);

			if (dList.Length() == 2)
			{
				lpszVar = *dList[0];
				lpszVal = *dList[1];
			}
		}

		g_lpConsole->Variables().SetOrPrint(lpszVar, lpszVal);
	}
	else
	{

		TString strValue;
		TArray<TString> dVariables;

		g_lpConsole->Variables().GetSortedList(&dVariables);

		g_lpConsole->printf("Current variables:");

		for (int i = 0; i < dVariables.Length(); ++i)
		{
			g_lpConsole->Variables().GetValue(dVariables[i], &strValue);
			g_lpConsole->printf(TString("%s = %s", dVariables[i].pData, strValue.pData));
	
		}
	}

	return true;
}
// TConsoleCommandSet::GetCompletions
void TConsoleCommandSet::GetCompletions(char* lpszCmd, TArray<TString>* lpdMatches)
{
	lpdMatches->Clear();
	g_lpConsole->Variables().GetByPattern(lpszCmd, *lpdMatches);

	if (lpdMatches->Length())

		lpdMatches->Sort(AlphaAscendingSortProc);

}
// TConsoleCommandMoveWindow::TConsoleCommandMoveWindow
TConsoleCommandMoveWindow::TConsoleCommandMoveWindow()
{
	m_strUsage.Set("move_window <window name> <x> <y>");
}
// TConsoleCommandMoveWindow::Execute
bool TConsoleCommandMoveWindow::Execute(const TArray<TString>& dArgs)
{



	if (dArgs.Length() < 2)
	{
		g_lpConsole->printf(m_strUsage.pData);
		return false;
	}

	TConsoleWindow* lpControl = g_lpConsole->GetDebugWindow(dArgs[1].pData);

	if (!lpControl)
	{
		g_lpConsole->printf(TString("unable to locate window \"%s\"", dArgs[1].pData));
		return false;
	}




















	return true;
}
// TConsoleCommandSizeWindow::TConsoleCommandSizeWindow
TConsoleCommandSizeWindow::TConsoleCommandSizeWindow()
{
	m_strUsage.Set("size_window <window name> <x> <y>");
}
// TConsoleCommandSizeWindow::Execute
bool TConsoleCommandSizeWindow::Execute(const TArray<TString>& dArgs)
{



	if (dArgs.Length() < 2)
	{
		g_lpConsole->printf(m_strUsage.pData);
		return false;
	}

	TConsoleWindow* lpControl = g_lpConsole->GetDebugWindow(dArgs[1].pData);

	if (!lpControl)
	{
		g_lpConsole->printf(TString("Unable to locate window \"%s\"", dArgs[1].pData));
		return false;
	}



























	return true;
}
// TConsoleCommandSavePrefs::Execute
bool TConsoleCommandSavePrefs::Execute(const TArray<TString>&)
{
	g_lpConsole->SavePreferences();
	g_lpConsole->printf("Preferences saved");
	return true;
}
// TConsoleCommandSaveVars::Execute
bool TConsoleCommandSaveVars::Execute(const TArray<TString>&)
{
	g_lpConsole->SaveVariables();
	g_lpConsole->printf("Variables saved");
	return true;
}
