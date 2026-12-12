// console.cpp -- command, variable and constant registration
// Bottom-up inlining preserves the calls from Insert to HashKey and from InitCvar to LateUpdate.
// flags: -inline bottomup

#include "consolebase.h"
#include "StdFile.h"
#include <string.h>
#include "StdTextReader.h"
#include "StdFileName.h"
#include "stdMemory.h"

TConsoleInterface* g_lpConsole = 0;

// Explicit instances stand in for unrecovered template callers.
// The value table stores strings directly, so clearing it also releases its values.
template <> inline void THashString<TString, 37>::ClearAndDelete() { Clear(); }
template class THashAllocator<cvar*>;
template class THashAllocator<TConsoleCommand*>;
template class THashNode<TString>;
template class THashAllocator<TString>;
template class THashString<cvar*, 37>;
template class THashString<TConsoleCommand*, 37>;
template class THashString<TString, 37>;











// Init -- Register the built-in commands and bind stepping to the active console.
void TConsoleBase::Init()
{
	TCommandContainer& commands = Commands();
	commands.AddCommand("help", new TConsoleCommandHelp);
	commands.AddCommand("listvars", new TConsoleCommandListVars);
	commands.AddCommand("set", new TConsoleCommandSet);
	commands.AddCommand("move_window", new TConsoleCommandMoveWindow);
	commands.AddCommand("size_window", new TConsoleCommandSizeWindow);
	commands.AddCommand("save_prefs", new TConsoleCommandSavePrefs);
	commands.AddCommand("save_vars", new TConsoleCommandSaveVars);
	Variables().AddVariable("stepping", &static_cast<TConsoleBase*>(g_lpConsole)->m_iStepping,
		0, 0, false, -2147483646, 2147483647);
}















// CreateConsole -- Allocate the console and register its built-ins.
TConsoleInterface* CreateConsole()
{




	TConsoleInterface* console = new TConsoleBase;

	static_cast<TConsoleBase*>(console)->Init();
	return console;
}
// DestroyConsole -- Release the concrete console through its interface.
void DestroyConsole(TConsoleInterface* pConsole)
{



	delete static_cast<TConsoleBase*>(pConsole);

}


// AlphaAscendingSortProc -- Compare console names without regard to case.
int AlphaAscendingSortProc(const TString* lpString1, const TString* lpString2)
{
	return StrICmp(lpString1->pData, lpString2->pData);
}










// TConsoleBase::CommandFinalImpl::~CommandFinalImpl -- Delete the registered commands.
TConsoleBase::CommandFinalImpl::~CommandFinalImpl()
{
	m_Commands.ClearAndDelete();
}
// TConsoleBase::CommandFinalImpl::AddCommand -- Keep the first command registered under this name.
void TConsoleBase::CommandFinalImpl::AddCommand(const char* lpszName, TConsoleCommand* lpCommand)
{

	if (!m_Commands.Find(lpszName))
	{
		m_Commands.Insert(lpszName, lpCommand);
	}
}

// TConsoleBase::CommandFinalImpl::AddCommand -- Optionally replace and delete an existing command.
void TConsoleBase::CommandFinalImpl::AddCommand(const char* lpszName, TConsoleCommand* lpCommand, bool Overwrite, bool DeleteOld)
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
		{
			m_Commands.Insert(lpszName, lpCommand);
		}
	}

	else
	{
		if (!m_Commands.Find(lpszName))
		{
			m_Commands.Insert(lpszName, lpCommand);
		}
	}
}
// TConsoleBase::CommandFinalImpl::Get
TConsoleCommand* TConsoleBase::CommandFinalImpl::Get(const char* lpszName)
{
	return m_Commands.Find(lpszName);
}














// TConsoleBase::CommandFinalImpl::Count -- Return the table size used to reserve the command list.
unsigned int TConsoleBase::CommandFinalImpl::Count() const { return m_Commands.m_iSize; }









// TConsoleBase::VariableFinalImpl::~VariableFinalImpl -- Delete the variable wrappers. Their linked values belong to the caller.
TConsoleBase::VariableFinalImpl::~VariableFinalImpl()
{
	m_Variables.ClearAndDelete();
}




// TConsoleBase::VariableFinalImpl::Count -- Return the table size used to reserve the variable list.
unsigned int TConsoleBase::VariableFinalImpl::Count() const { return m_Variables.m_iSize; }
// TConsoleBase::VariableFinalImpl::Get
cvar* TConsoleBase::VariableFinalImpl::Get(const char* name) const
{
	return m_Variables.Find(name);
}
// TConsoleBase::VariableFinalImpl::GetValue -- Leave the output untouched on a failed lookup.
bool TConsoleBase::VariableFinalImpl::GetValue(const TString& name, TString* outValue) const
{
	cvar* variable = m_Variables.Find(name.pData);
	
	if (variable)
	{
		variable->getstring(outValue);
		return true;
	}
	return false;
}
// TConsoleBase::VariableFinalImpl::SetDelayed -- Save the text if the variable has yet to register.
void TConsoleBase::VariableFinalImpl::SetDelayed(const char* name, const char* value, bool)
{
	cvar* variable = m_Variables.Find(name);
	if (variable)
		variable->setstring(TString(value));
	else
		m_Unprocessed.Insert(name, TString(value));
}
// TConsoleBase::VariableFinalImpl::Insert
void TConsoleBase::VariableFinalImpl::Insert(const char* name, cvar* value)
{
	m_Variables.Insert(name, value);
}





// TConsoleBase::VariableFinalImpl::LateUpdate -- Apply a value supplied before registration.
void TConsoleBase::VariableFinalImpl::LateUpdate(const char* name, cvar* variable)
{
	TString* initializer;
	if (m_Unprocessed.Find(initializer, name))
	{
		variable->setstring(*initializer);
		m_Unprocessed.Remove(name);
	}
}
// TConsoleBase::VariableFinalImpl::ReportUnprocessed -- Report variable names that never registered.
void TConsoleBase::VariableFinalImpl::ReportUnprocessed()
{
	TArray<const char*> names;
	m_Unprocessed.AccumulateNames(names);
	if (names.Length() > 0)
	{
		TArray<TString> values;
		m_Unprocessed.AccumulateData(values);







		m_Unprocessed.Clear();
	}
}
// TConsoleBase::VariableFinalImpl::AddVariable -- Bind caller-owned values through typed wrappers.
bool TConsoleBase::VariableFinalImpl::AddVariable(const char* name, bool* varRef, const char* description, void (*onchange)(void*), bool pack)
{
	if (m_Variables.Find(name)) return false;
	cvbool* variable = new cvbool(varRef);
	InitCvar(variable, name, description, onchange, pack);
	return true;
}
bool TConsoleBase::VariableFinalImpl::AddVariable(const char* name, TString* varRef, const char* description, void (*onchange)(void*), bool pack)
{
	if (m_Variables.Find(name)) return false;
	cvstring* variable = new cvstring(varRef);
	InitCvar(variable, name, description, onchange, pack);
	return true;
}
bool TConsoleBase::VariableFinalImpl::AddVariable(const char* name, float* varRef, const char* description, void (*onchange)(void*), bool pack, float low, float high)
{
	if (m_Variables.Find(name)) return false;
	cvfloat* variable = new cvfloat(varRef);
	InitCvar(variable, name, description, onchange, pack);
	variable->m_rMin = low;
	variable->m_rMax = high;
	return true;
}
bool TConsoleBase::VariableFinalImpl::AddVariable(const char* name, int* varRef, const char* description, void (*onchange)(void*), bool pack, int low, int high)
{
	if (m_Variables.Find(name)) return false;
	cvint* variable = new cvint(varRef);
	InitCvar(variable, name, description, onchange, pack);
	variable->m_iMin = low;
	variable->m_iMax = high;
	return true;
}
bool TConsoleBase::VariableFinalImpl::AddVariable(const char* name, TColor* varRef, const char* description, void (*onchange)(void*), bool pack)
{
	if (m_Variables.Find(name)) return false;
	cvcolor* variable = new cvcolor(varRef);
	InitCvar(variable, name, description, onchange, pack);
	return true;
}
// TConsoleBase::VariableFinalImpl::InitCvar -- Install the change callback and apply any pending value.
void TConsoleBase::VariableFinalImpl::InitCvar(cvar* variable, const char* name, const char*, void (*onchange)(void*), bool pack)
{

	variable->m_fPack = pack;
	variable->OnChange = onchange;
	LateUpdate(name, variable);
	Insert(name, variable);
}














// TConsoleBase::ConstantFinalImpl::~ConstantFinalImpl -- Delete the constant wrappers.
TConsoleBase::ConstantFinalImpl::~ConstantFinalImpl()
{
	m_Constants.ClearAndDelete();
}
// TConsoleBase::ConstantFinalImpl::Add
void TConsoleBase::ConstantFinalImpl::Add(const char* name, const char* value)
{
	cvar* variable = m_Constants.Find(name);
	
	if (variable)
		variable->setstring(TString(value));
	else
		m_Unprocessed.Insert(name, TString(value));
}
// TConsoleBase::ConstantFinalImpl::AddConstant
bool TConsoleBase::ConstantFinalImpl::AddConstant(const char* name, bool* varRef)
{


	if (m_Constants.Find(name))
	{
		return false;
	}

	cvbool* constant = new cvbool(varRef);
	SetDelayed(name, constant);
	m_Constants.Insert(name, constant);
	return true;
}
// TConsoleBase::ConstantFinalImpl::AddConstant
bool TConsoleBase::ConstantFinalImpl::AddConstant(const char* name, TString* varRef)
{


	if (m_Constants.Find(name))
	{
		return false;
	}

	cvstring* constant = new cvstring(varRef);
	SetDelayed(name, constant);
	m_Constants.Insert(name, constant);
	return true;
}
// TConsoleBase::ConstantFinalImpl::AddConstant
bool TConsoleBase::ConstantFinalImpl::AddConstant(const char* name, float* varRef, float low, float high)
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
}
// TConsoleBase::ConstantFinalImpl::AddConstant
bool TConsoleBase::ConstantFinalImpl::AddConstant(const char* name, int* varRef, int low, int high)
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
}

// TConsoleBase::ConstantFinalImpl::SetDelayed -- Apply a pending assignment to a newly registered constant.
void TConsoleBase::ConstantFinalImpl::SetDelayed(const char* name, cvar* constant)
{
	TString* initializer;
	if (m_Unprocessed.Find(initializer, name))
	{
		constant->setstring(*initializer);
		m_Unprocessed.Remove(name);
	}
}

// TConsoleBase::ConstantFinalImpl::ReportUnprocessed -- Report constant names that never registered.
void TConsoleBase::ConstantFinalImpl::ReportUnprocessed()
{
	TArray<const char*> names;
	m_Unprocessed.AccumulateNames(names);
	if (names.Length() > 0)
	{
		TArray<TString> values;
		m_Unprocessed.AccumulateData(values);







		m_Unprocessed.Clear();
	}
}




















// TConsoleBase::TConsoleBase
TConsoleBase::TConsoleBase()
	: m_iStepping(1), m_fInFile(false)
{

}
// TConsoleBase::~TConsoleBase
TConsoleBase::~TConsoleBase()
{
}









// TConsoleBase::Shutdown
void TConsoleBase::Shutdown() {  }
// TConsoleBase::ExecLine -- Split a console line into a command and arguments.
void TConsoleBase::ExecLine(const char* lpszLine, bool fEcho)
{
	TString strCmd;
	TArray<TString> dArgs;


	if (!lpszLine)

		return;


	strCmd.Set(lpszLine);
	strCmd.GetMultiDelimited(dArgs, 2, " \t", false);

	if (!dArgs.Length())
	{

		TArray<TString> dList;
		strCmd.GetMultiDelimited(dList, 2, ":=", false);

		if (dList.Length())
		{
			strCmd.Set("set %s", lpszLine);
			ExecLine(*strCmd, true);
		}

		return;
	}

	if (fEcho)
	{

		printf(TString("%s%s", "> ", lpszLine));
	}


	TConsoleCommand* lpCommand = Commands().Get(*dArgs[0]);

	if (!lpCommand)
	{
		char buffer[2048];

		StrCpy(buffer, dArgs[0].pData);
		StrCat(buffer, ": invalid command");
		printf(buffer);
		return;
	}


	lpCommand->Execute(dArgs);
}
// TConsoleBase::ExecFile -- Run the named configuration file with file mode enabled.
bool TConsoleBase::ExecFile(const char* lpszFile, bool)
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
}
// TConsoleBase::ScriptShutdown
void TConsoleBase::ScriptShutdown()
{
	SavePreferences();
	SaveVariables();
}
// TConsoleBase::ReportUnprocessed -- Report outstanding variable and constant assignments.
void TConsoleBase::ReportUnprocessed()
{



	static_cast<ConstantFinalImpl&>(Constants()).ReportUnprocessed();
	static_cast<VariableFinalImpl&>(Variables()).ReportUnprocessed();
}
// TConsoleBase::ParseCommandLine
void TConsoleBase::ParseCommandLine(const TArray<TString>& dArg)
{
	ParseParams(dArg);
}





















































































































































































// TConsoleBase::SaveVariables
void TConsoleBase::SaveVariables() {  }



// TConsoleBase::OnVariableChange -- Mark variables changed from a file for packing.
void TConsoleBase::OnVariableChange(cvar* lpcv)
{
	if (m_fInFile)
	{
		lpcv->m_fPack = true;
	}
}
// TConsoleBase::LoadVariables -- Read vars_ps2.cfg or consume the supplied PS2 buffer.
void TConsoleBase::LoadVariables() // NONMATCHING: open failure cleanup row missing at +0x1f4
{
	TTextReaderParams params(" :=", "", " \t", "#");
	params.bReturnSeparators = false;

	TFileName fileName(TString("%s%s", m_relativeVarsPath.pData, "vars_ps2.cfg"), CASE_LOWER);



















































	void* pRaw = g_pPS2VarsBuffer;
	if (!pRaw)
		return;


	int len;
	if (!g_PS2VarsBufferSize)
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
	else
		len = g_PS2VarsBufferSize;




	TTextReader reader(static_cast<const char*>(pRaw), len, params);

	if (pRaw)
		delete[] static_cast<char*>(pRaw); // QUIRK: also frees the supplied PS2 buffer.









	for (int i = 0; i < (int)reader.nStrings - 1; i += 2)
	{
		const char* szBuf = reader.GetString(i);
		const char* lpszValue = reader.GetString(i + 1);
		Variables().SetDelayed(szBuf, lpszValue, true);
	}
}
// TConsoleBase::ReloadVariables -- Replay the buffered PS2 variable assignments.
void TConsoleBase::ReloadVariables()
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
				if (!StrCmp(*dVars[i], IOPVarString))
				{

					const char* IOPVarValue = reader.GetString(j + 1);
					Variables().SetDelayed(*dVars[i], IOPVarValue, false);
				}
			}
		}
	}

}
// TConsoleBase::ParseParams -- Split assignments at the first colon or equals sign.
void TConsoleBase::ParseParams(const TArray<TString>& dArg)
{
	char c;
	char* lpc;
	char* lpe;

	for (int i = 0; i < dArg.Length(); ++i)
	{
		const TString& arg = dArg[i];
		bool skip = false;
		for (int j = 0; arg.pData[j]; ++j)
		{
			if (!StrNICmp(*arg + j, ".exe", 4))
			{
				skip = true;
				break;
			}
		}
		if (skip) continue;


		char str[256];
		StrCpy(str, *arg);


		lpc = strchr(str, ':');
		lpe = strchr(str, '=');
		// QUIRK: The delimiter addresses are compared as signed words (slt at 00709e74).
		if (lpe && (!lpc || reinterpret_cast<int>(lpe) < reinterpret_cast<int>(lpc)))
			lpc = lpe;
		if (!lpc) continue;


		c = *lpc;
		*lpc = 0;


		static_cast<ConstantFinalImpl&>(Constants()).Add(str, lpc + 1);
		*lpc = c; // QUIRK: the second lookup includes the delimiter and value.

		static_cast<ConstantFinalImpl&>(Constants()).SetValue(str, lpc + 1);
	}
}
// TConsoleBase::LoadConstants -- Read constant assignments from the named file.
void TConsoleBase::LoadConstants(const char* lpszFile) // NONMATCHING: open failure cleanup row missing at +0x50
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
			for (int j = 1; j < reader.dLine[i].indexStringCount; ++j)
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

}



























// TConsoleBase::SavePreferences
void TConsoleBase::SavePreferences() {  }
