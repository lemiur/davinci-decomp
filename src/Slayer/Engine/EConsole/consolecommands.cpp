// consolecommands.cpp -- built-in console commands
#include "consolecommands.h"


















int L_StringSort(const TString* p1, const TString* p2)
{
	return StrICmp(p1->pData, p2->pData);
}

/* bool TConsoleCommandHelp::Execute(const TArray<TString>&) // NONMATCHING: needs Sort in StdDynArray.hpp and TString destruction in StdString.h
{
	g_lpConsole->printf("");
	g_lpConsole->printf("Available commands:");
	g_lpConsole->printf("___________________");

	TArray<TString> helpList;
	helpList.Reserve(g_lpConsole->Commands().Count());
	g_lpConsole->Commands().GetCommandStrings(helpList);

	helpList.Sort(L_StringSort);
	for (int i = 0; i < helpList.Length(); ++i)
	{

		g_lpConsole->printf(helpList[i].pData);
	}

	g_lpConsole->printf("");

	return true;
} */

/* bool TConsoleCommandListVars::Execute(const TArray<TString>&) // NONMATCHING: needs Sort in StdDynArray.hpp and TString destruction in StdString.h
{
	TArray<TString> varList;
	g_lpConsole->Variables().GetList(varList);

	varList.Sort(L_StringSort);
	for (int i = 0; i < varList.Length(); ++i)
	{

		g_lpConsole->printf(varList[i].pData);
	}
	g_lpConsole->printf("");

	return true;
} */







/* TConsoleCommandSet::TConsoleCommandSet() // NONMATCHING: needs TString construction, Set and destruction in StdString.h
{
	m_strUsage.Set("set <variable> <value>");
} */

/* bool TConsoleCommandSet::Execute(const TArray<TString>& dArgs) // NONMATCHING: needs GetMultiDelimited in StdString.h and const indexing in StdDynArray.hpp
{
	if (dArgs.Length() >= 2)
	{

		TArray<TString> dList;

		const char* lpszVar = dArgs[1].pData;
		const char* lpszVal = 0;

		if (dArgs.Length() >= 3)
			lpszVal = dArgs[2].pData;
		else
		{

			dArgs[1].GetMultiDelimited(dList, 2, ":=", false);

			if (dList.Length() == 2)
			{
				lpszVar = dList[0].pData;
				lpszVal = dList[1].pData;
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
} */

/* void TConsoleCommandSet::GetCompletions(char* lpszCmd, TArray<TString>* lpdMatches) // NONMATCHING: needs Sort in StdDynArray.hpp and TString destruction in StdString.h
{
	lpdMatches->Clear();
	g_lpConsole->Variables().GetByPattern(lpszCmd, *lpdMatches);

	if (lpdMatches->Length())

		lpdMatches->Sort(AlphaAscendingSortProc);

} */

/* TConsoleCommandMoveWindow::TConsoleCommandMoveWindow() // NONMATCHING: needs TString construction, Set and destruction in StdString.h
{
	m_strUsage.Set("move_window <window name> <x> <y>");
} */

/* bool TConsoleCommandMoveWindow::Execute(const TArray<TString>& dArgs) // NONMATCHING: needs TString construction, Set and destruction in StdString.h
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
} */

/* TConsoleCommandSizeWindow::TConsoleCommandSizeWindow() // NONMATCHING: needs TString construction, Set and destruction in StdString.h
{
	m_strUsage.Set("size_window <window name> <x> <y>");
} */

/* bool TConsoleCommandSizeWindow::Execute(const TArray<TString>& dArgs) // NONMATCHING: needs TString construction, Set and destruction in StdString.h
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
} */

bool TConsoleCommandSavePrefs::Execute(const TArray<TString>&)
{
	g_lpConsole->SavePreferences();
	g_lpConsole->printf("Preferences saved");
	return true;
}

bool TConsoleCommandSaveVars::Execute(const TArray<TString>&)
{
	g_lpConsole->SaveVariables();
	g_lpConsole->printf("Variables saved");
	return true;
}
