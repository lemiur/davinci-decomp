// console.cpp -- command, variable and constant registration
#include "consolebase.h"
#include "consolevariables.h"

TConsoleInterface* g_lpConsole = 0;

#include "StdTextReader.h"
#include "StdFileName.h"
#include "stdMemory.h"























































TConsoleInterface* CreateConsole() // NONMATCHING: needs THashString and TString constructors in Standard
{




	TConsoleInterface* console = new TConsoleBase;

	static_cast<TConsoleBase*>(console)->Init();
	return console;
}

void DestroyConsole(TConsoleInterface* pConsole)
{



	delete static_cast<TConsoleBase*>(pConsole);

}



int AlphaAscendingSortProc(const TString* lpString1, const TString* lpString2)
{
	return StrICmp(lpString1->pData, lpString2->pData);
}











/* TConsoleBase::CommandFinalImpl::~CommandFinalImpl() // NONMATCHING: needs THashString in StdHashString.h
{
	m_Commands.ClearAndDelete();
} */

/* void TConsoleBase::CommandFinalImpl::AddCommand(const char* lpszName, TConsoleCommand* lpCommand) // NONMATCHING: needs THashString in StdHashString.h
{

	if (!m_Commands.Find(lpszName))
	{
		m_Commands.Insert(lpszName, lpCommand);
	}
} */


/* void TConsoleBase::CommandFinalImpl::AddCommand(const char* lpszName, TConsoleCommand* lpCommand, bool Overwrite, bool DeleteOld) // NONMATCHING: needs THashString in StdHashString.h
{
	if (Overwrite)
	{
		TConsoleCommand** pContainer = 0;
		m_Commands.Find(pContainer, lpszName);

		if (pContainer)
		{
			TConsoleCommand* pCommand = *pContainer;



			*pContainer = lpCommand;
			if (DeleteOld && pCommand)
				delete pCommand;
		}
		else
			m_Commands.Insert(lpszName, lpCommand);
	}


	else
	{
		if (!m_Commands.Find(lpszName))
		{
			m_Commands.Insert(lpszName, lpCommand);
		}
	}
} */

/* TConsoleCommand* TConsoleBase::CommandFinalImpl::Get(const char* lpszName) // NONMATCHING: needs THashString in StdHashString.h
{
	return m_Commands.Find(lpszName);
} */















/* unsigned int TConsoleBase::CommandFinalImpl::Count() const { return m_Commands.Size(); } */ // NONMATCHING: needs THashString in StdHashString.h










/* TConsoleBase::VariableFinalImpl::~VariableFinalImpl() // NONMATCHING: needs THashString in StdHashString.h
{
	m_Variables.ClearAndDelete();
} */





/* unsigned int TConsoleBase::VariableFinalImpl::Count() const { return m_Variables.Size(); } */ // NONMATCHING: needs THashString in StdHashString.h

/* cvar* TConsoleBase::VariableFinalImpl::Get(const char* name) const // NONMATCHING: needs THashString in StdHashString.h
{
	return m_Variables.Find(name);
} */

/* bool TConsoleBase::VariableFinalImpl::GetValue(const TString& name, TString* outValue) const // NONMATCHING: needs THashString in StdHashString.h
{
	cvar* variable = m_Variables.Find(name.pData);
	if (variable)
	{
		variable->getstring(outValue);
		return true;
	}

	return false;
} */

/* void TConsoleBase::VariableFinalImpl::SetDelayed(const char* name, const char* value, bool) // NONMATCHING: needs THashString in StdHashString.h
{
	cvar* variable = m_Variables.Find(name);
	if (variable)
		variable->setstring(TString(value));
	else
		m_Unprocessed.Insert(name, TString(value));
} */

/* void TConsoleBase::VariableFinalImpl::Insert(const char* name, cvar* value) // NONMATCHING: needs THashString in StdHashString.h
{
	m_Variables.Insert(name, value);
} */






/* void TConsoleBase::VariableFinalImpl::LateUpdate(const char* name, cvar* variable) // NONMATCHING: needs THashString in StdHashString.h
{
	TString* initializer = 0;
	if (m_Unprocessed.Find(initializer, name))
	{
		variable->setstring(*initializer);
		m_Unprocessed.Remove(name);
	}
} */

/* void TConsoleBase::VariableFinalImpl::ReportUnprocessed() // NONMATCHING: needs THashString in StdHashString.h
{
	TArray<const char*> names;
	m_Unprocessed.GetKeys(names);
	if (names.Length() > 0)
	{
		TArray<TString> values;
		m_Unprocessed.GetValues(values);







		m_Unprocessed.Clear();
	}
} */

/* bool TConsoleBase::VariableFinalImpl::AddVariable(const char* name, bool* varRef, const char* description, void (*onchange)(void*), bool pack) // NONMATCHING: needs THashString in StdHashString.h
{
	if (m_Variables.Find(name)) return false;
	cvbool* variable = new cvbool(varRef);
	InitCvar(variable, name, description, onchange, pack);
	return true;
} */
/* bool TConsoleBase::VariableFinalImpl::AddVariable(const char* name, TString* varRef, const char* description, void (*onchange)(void*), bool pack) // NONMATCHING: needs THashString in StdHashString.h
{
	if (m_Variables.Find(name)) return false;
	cvstring* variable = new cvstring(varRef);
	InitCvar(variable, name, description, onchange, pack);
	return true;
} */
/* bool TConsoleBase::VariableFinalImpl::AddVariable(const char* name, float* varRef, const char* description, void (*onchange)(void*), bool pack, float low, float high) // NONMATCHING: needs THashString in StdHashString.h
{
	if (m_Variables.Find(name)) return false;
	cvfloat* variable = new cvfloat(varRef);
	InitCvar(variable, name, description, onchange, pack);
	variable->m_rMin = low;
	variable->m_rMax = high;
	return true;
} */
/* bool TConsoleBase::VariableFinalImpl::AddVariable(const char* name, int* varRef, const char* description, void (*onchange)(void*), bool pack, int low, int high) // NONMATCHING: needs THashString in StdHashString.h
{
	if (m_Variables.Find(name)) return false;
	cvint* variable = new cvint(varRef);
	InitCvar(variable, name, description, onchange, pack);
	variable->m_iMin = low;
	variable->m_iMax = high;
	return true;
} */
/* bool TConsoleBase::VariableFinalImpl::AddVariable(const char* name, TColor* varRef, const char* description, void (*onchange)(void*), bool pack) // NONMATCHING: needs THashString in StdHashString.h
{
	if (m_Variables.Find(name)) return false;
	cvcolor* variable = new cvcolor(varRef);
	InitCvar(variable, name, description, onchange, pack);
	return true;
} */

void TConsoleBase::VariableFinalImpl::InitCvar(cvar* variable, const char* name, const char*, void (*onchange)(void*), bool pack)
{

	variable->m_fPack = pack;
	variable->OnChange = onchange;
	LateUpdate(name, variable);
	Insert(name, variable);
}















/* TConsoleBase::ConstantFinalImpl::~ConstantFinalImpl() // NONMATCHING: needs THashString in StdHashString.h
{
	m_Constants.ClearAndDelete();
} */

/* void TConsoleBase::ConstantFinalImpl::Add(const char* name, const char* value) // NONMATCHING: needs THashString in StdHashString.h
{
	cvar* variable = m_Constants.Find(name);
	if (variable)
		variable->setstring(TString(value));
	else
		m_Unprocessed.Insert(name, TString(value));

} */

/* bool TConsoleBase::ConstantFinalImpl::AddConstant(const char* name, bool* varRef) // NONMATCHING: needs THashString in StdHashString.h
{


	if (m_Constants.Find(name))
	{
		return false;
	}

	cvbool* constant = new cvbool(varRef);
	SetDelayed(name, constant);
	m_Constants.Insert(name, constant);
	return true;
} */

/* bool TConsoleBase::ConstantFinalImpl::AddConstant(const char* name, TString* varRef) // NONMATCHING: needs THashString in StdHashString.h
{


	if (m_Constants.Find(name))
	{
		return false;
	}

	cvstring* constant = new cvstring(varRef);
	SetDelayed(name, constant);
	m_Constants.Insert(name, constant);
	return true;
} */

/* bool TConsoleBase::ConstantFinalImpl::AddConstant(const char* name, float* varRef, float low, float high) // NONMATCHING: needs THashString in StdHashString.h
{


	if (m_Constants.Find(name))
	{
		return false;
	}

	cvfloat* constant = new cvfloat(varRef);
	constant->m_rMin = low;
	constant->m_rMax = high;

	SetDelayed(name, constant);
	m_Constants.Insert(name, constant);
	return true;
} */

/* bool TConsoleBase::ConstantFinalImpl::AddConstant(const char* name, int* varRef, int low, int high) // NONMATCHING: needs THashString in StdHashString.h
{


	if (m_Constants.Find(name))
	{
		return false;
	}

	cvint* constant = new cvint(varRef);
	constant->m_iMin = low;
	constant->m_iMax = high;

	SetDelayed(name, constant);
	m_Constants.Insert(name, constant);
	return true;
} */


/* void TConsoleBase::ConstantFinalImpl::SetDelayed(const char* name, cvar* constant) // NONMATCHING: needs THashString in StdHashString.h
{
	TString* initializer = 0;
	if (m_Unprocessed.Find(initializer, name))
	{
		constant->setstring(*initializer);
		m_Unprocessed.Remove(name);
	}
} */


/* void TConsoleBase::ConstantFinalImpl::ReportUnprocessed() // NONMATCHING: needs THashString in StdHashString.h
{
	TArray<const char*> names;
	m_Unprocessed.GetKeys(names);
	if (names.Length() > 0)
	{
		TArray<TString> values;
		m_Unprocessed.GetValues(values);







		m_Unprocessed.Clear();
	}
} */





















TConsoleBase::TConsoleBase() // NONMATCHING: needs THashString and TString constructors in Standard
	: m_iStepping(1), m_fInFile(false)
{

}

TConsoleBase::~TConsoleBase() // NONMATCHING: needs TString destruction in StdString.h
{
}










void TConsoleBase::Shutdown() {  }

/* void TConsoleBase::ExecLine(const char* lpszLine, bool fEcho) // NONMATCHING: needs Set and GetMultiDelimited in StdString.h
{
	TString strCmd;
	TArray<TString> dArgs;


	if (!lpszLine) return;

	strCmd.Set(lpszLine);


	strCmd.GetMultiDelimited(dArgs, 2, " \t", false);
	if (!dArgs.Length())
	{
		TArray<TString> dList;


		strCmd.GetMultiDelimited(dList, 2, ":=", false);
		if (dList.Length())
		{
			strCmd.Set("set %s", lpszLine);

			ExecLine(strCmd.pData, true);
		}
		return;
	}
	if (fEcho)
	{

		printf(TString("%s%s", "> ", lpszLine));
	}

	TConsoleCommand* lpCommand = Commands().Get(dArgs[0].pData);



	if (!lpCommand)
	{
		char buffer[2048];



		StrCpy(buffer, dArgs[0].pData);
		StrCat(buffer, ": invalid command");
		printf(buffer);
		return;
	}


	lpCommand->Execute(dArgs);
} */

/* bool TConsoleBase::ExecFile(const char* lpszFile, bool) // NONMATCHING: needs TString constructors and destruction in StdString.h
{
	TString file("%s.cfg", lpszFile);

	TTextReaderParams params("", "", " \t", "#;");
	TTextReader reader(TFileName(file, CASE_LOWER), params);





	char buffer[2048];
	m_fInFile = true;

	for (int i = 0; i < (int)reader.nLines; ++i)
	{
		char* pStart = buffer;
		buffer[0] = 0;

		TTextReader::TTextLine& line = reader.dLine[i];
		if (!line.indexStringCount)
			continue;

		StrCpy(pStart, reader.GetString(line.indexFirstString));
		pStart += StrLen(pStart);
		for (int j = 1; j < (int)line.indexStringCount; ++j)
		{

			*pStart++ = ' ';
			StrCpy(pStart, reader.GetString(line.indexFirstString + j));
			pStart += StrLen(pStart);
		}

		ExecLine(buffer, false);
	}
	m_fInFile = false;

	return true;
} */

void TConsoleBase::ScriptShutdown()
{
	SavePreferences();
	SaveVariables();
}

void TConsoleBase::ReportUnprocessed()
{



	static_cast<ConstantFinalImpl&>(Constants()).ReportUnprocessed();
	static_cast<VariableFinalImpl&>(Variables()).ReportUnprocessed();
}

void TConsoleBase::ParseCommandLine(const TArray<TString>& dArg)
{
	ParseParams(dArg);
}






















































































































































































void TConsoleBase::SaveVariables() {  }




void TConsoleBase::OnVariableChange(cvar* lpcv)
{
	if (m_fInFile)
	{
		lpcv->m_fPack = true;
	}
}

/* void TConsoleBase::LoadVariables() // NONMATCHING: needs TFileReadStream in Standard and formatted TString in StdString.h
{
	TTextReaderParams params(" :=", "", " \t", "#");
	params.bReturnSeparators = false;

	TFileName fileName(TString("%s%s", m_relativeVarsPath.pData, "vars_ps2.cfg"), CASE_LOWER);




















































	void* pRaw = g_pPS2VarsBuffer;
	if (!pRaw)
		return;


	int len = g_PS2VarsBufferSize;
	if (!len)
	{
		TFileReadStream file(fileName, -1);
		if (!file.Open())
		{
			return;
		}

		len = file.Length();
		if (!len)
		{
			file.Close();
			return;
		}

		pRaw = new char[len + 1];

		file.Read(pRaw, len);
		file.Close();
	}






	TTextReader reader(static_cast<const char*>(pRaw), len, params);

	if (pRaw)
		delete[] static_cast<char*>(pRaw); // QUIRK: also frees the supplied PS2 buffer.









	for (int i = 0; i < (int)reader.nStrings - 1; i += 2)
	{
		const char* szBuf = reader.GetString(i);
		const char* lpszValue = reader.GetString(i + 1);
		Variables().SetDelayed(szBuf, lpszValue, true);
	}
} */

void TConsoleBase::ReloadVariables() // NONMATCHING: needs inline TTextReaderParams and TString destruction in Standard
{




	if (!g_pPS2VarsBuffer || !g_PS2VarsBufferSize)
		return;


	TTextReaderParams params(" :=", "", " \t", "#");
	params.bReturnSeparators = false;
	TTextReader reader(static_cast<const char*>(g_pPS2VarsBuffer), g_PS2VarsBufferSize, params);


	TArray<TString> dVars;
	Variables().GetSortedList(&dVars);


	for (int i = 0; i < dVars.Length(); ++i)
	{
		cvar* currVar = Variables().Get(dVars[i].pData);

		if (currVar->m_fPack)
		{

			for (int j = 0; j < (int)reader.nStrings - 1; j += 2)
			{
				const char* IOPVarString = reader.GetString(j);
				if (!StrCmp(dVars[i].pData, IOPVarString))
				{

					const char* IOPVarValue = reader.GetString(j + 1);
					Variables().SetDelayed(dVars[i].pData, IOPVarValue, false);
				}
			}
		}
	}

}

/* void TConsoleBase::ParseParams(const TArray<TString>& dArg) // NONMATCHING: needs const indexing in StdDynArray.hpp and THashString in StdHashString.h
{
	char c;
	char* lpc;
	char* lpe;

	for (int i = 0; i < dArg.Length(); ++i)
	{
		bool skip = false;
		lpc = 0;
		for (int j = 0; dArg[i].pData[j]; ++j)
		{
			if (!StrNICmp(dArg[i].pData + j, ".exe", 4))
			{

				skip = true;

				break;
			}
		}


		if (skip) continue;

		char str[256];
		StrCpy(str, dArg[i].pData);
		lpc = strchr(str, ':');

		lpe = strchr(str, '=');
		if (lpe && (!lpc || lpe < lpc))
			lpc = lpe;

		if (!lpc) continue;
		c = *lpc;
		*lpc = 0;


		static_cast<ConstantFinalImpl&>(Constants()).Add(str, lpc + 1);
		*lpc = c; // QUIRK: the second lookup includes the delimiter and value.

		static_cast<ConstantFinalImpl&>(Constants()).SetValue(str, lpc + 1);
	}
} */

/* void TConsoleBase::LoadConstants(const char* lpszFile) // NONMATCHING: needs TFileReadStream in Standard and formatted TString in StdString.h
{
	char* pBuffer;
	unsigned int bytes;


	TFileReadStream file(TFileName(lpszFile, CASE_LOWER), -1);
	if (!file.Open())
	{
		return;
	}

	bytes = file.Length();
	if (!bytes)
	{
		file.Close();
		return;
	}

	pBuffer = new char[bytes + 1];

	file.Read(pBuffer, bytes);
	file.Close();

















	pBuffer[bytes] = 0;

	TTextReaderParams params(" :=", "", " \t", "#");
	params.bReturnSeparators = true;
	TTextReader reader(pBuffer, bytes, params);

	delete pBuffer; // BUG: scalar delete follows array new.

	for (unsigned int i = 0; i < reader.nLines; ++i)
	{
		if (!reader.dLine[i].indexStringCount)
			continue;

		if (!StrNCmp(reader.GetString(reader.dLine[i].indexFirstString), "[", 1))
		{
			TString str("%s", reader.GetLineString(i, 0));
			for (int j = 1; j < (int)reader.dLine[i].indexStringCount; ++j)
			{
				str.Append(TString(" %s", reader.GetLineString(i, j)));
			}
			m_dCustomCommand.Add(str);
		}


		else if (reader.dLine[i].indexStringCount >= 3)
		{
			const char* szBuf = reader.GetString(reader.dLine[i].indexFirstString);
			const char* lpszValue = reader.GetString(reader.dLine[i].indexFirstString + 2);

			static_cast<ConstantFinalImpl&>(Constants()).Add(szBuf, lpszValue);
		}
	}

} */




























void TConsoleBase::SavePreferences() {  }
