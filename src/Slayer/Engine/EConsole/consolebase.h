#ifndef CONSOLEBASE_H
#define CONSOLEBASE_H
#include "StdHashString.h"
#include "consolecommands.h"
#include "consolevariables.h"
class TConsoleBase : public TConsoleInterface
{
public:
	TConsoleBase();
	void Init();

















































	class VariableFinalImpl : public TVariableContainer
	{
	public:
		virtual ~VariableFinalImpl();
		virtual unsigned int Count() const;
		virtual cvar* Get(const char*) const;
		virtual bool GetValue(const TString&, TString*) const;
		virtual void SetDelayed(const char*, const char*, bool);
		virtual bool AddVariable(const char*, bool*, const char*, void (*)(void*), bool);
		virtual bool AddVariable(const char*, TString*, const char*, void (*)(void*), bool);
		virtual bool AddVariable(const char*, float*, const char*, void (*)(void*), bool, float, float);
		virtual bool AddVariable(const char*, int*, const char*, void (*)(void*), bool, int, int);
		virtual bool AddVariable(const char*, TColor*, const char*, void (*)(void*), bool);
		void Insert(const char*, cvar*);
		void LateUpdate(const char*, cvar*);
		void ReportUnprocessed();
		void InitCvar(cvar*, const char*, const char*, void (*)(void*), bool);





		// GetList -- The final build leaves variable listing and interactive queries disabled.
		virtual void GetList(TArray<TString>&) const {}
		virtual void GetByPattern(const char*, TArray<TString>&) {}
		virtual bool SetOrPrint(const char*, const char*) { return false; }
		virtual void GetSortedList(TArray<TString>*) const {}
	private:
		THashString<cvar*> m_Variables;
		THashString<TString> m_Unprocessed;
	};
	class ConstantFinalImpl : public TConstantContainer
	{
	public:
		virtual ~ConstantFinalImpl();
		virtual bool AddConstant(const char*, bool*);
		virtual bool AddConstant(const char*, TString*);
		virtual bool AddConstant(const char*, float*, float, float);
		virtual bool AddConstant(const char*, int*, int, int);
		void Add(const char*, const char*);
		void SetDelayed(const char*, cvar*);
		void ReportUnprocessed();
		// SetValue -- Update a constant only if it has registered.
		void SetValue(const char* name, const char* value)
		{
			if (cvar* constant = m_Constants.Find(name))
				constant->setstring(TString(value));
		}
	private:
		THashString<cvar*> m_Constants;
		THashString<TString> m_Unprocessed;
	};


























	class CommandFinalImpl : public TCommandContainer
	{
	public:
		virtual ~CommandFinalImpl();
		virtual TConsoleCommand* Get(const char*);
		virtual void AddCommand(const char*, TConsoleCommand*, bool, bool);
		virtual void AddCommand(const char*, TConsoleCommand*);
		virtual unsigned int Count() const;

		// GetCommandStrings -- The final build omits command enumeration.
		virtual void GetCommandStrings(TArray<TString>&) const {}

	private:
		THashString<TConsoleCommand*> m_Commands;
	};



	TArray<TString> m_dCustomCommand;
	int m_iStepping;
	bool m_fInFile;
	TString m_relativeVarsPath;
	VariableFinalImpl m_Variables;
	ConstantFinalImpl m_Constants;
	CommandFinalImpl m_Commands;

	// Variables
	virtual TVariableContainer& Variables() { return m_Variables; }
	virtual TConstantContainer& Constants() { return m_Constants; }
	virtual TCommandContainer& Commands() { return m_Commands; }





	// CustomCommand_GetCount
	virtual int CustomCommand_GetCount() { return m_dCustomCommand.Length(); }
	virtual const char* CustomCommand_Get(int idx) { return m_dCustomCommand[idx].pData; }

	virtual ~TConsoleBase();
	virtual void Shutdown();
	virtual void ExecLine(const char*, bool);
	virtual bool ExecFile(const char*, bool);

	// ProcessInput -- The final build has no interactive console input.
	virtual void ProcessInput() {}
	// Render
	virtual void Render() {}
	virtual void RenderWindows() {}
	// ScriptStartup
	virtual void ScriptStartup() {}
	virtual void ScriptShutdown();
	virtual void ReportUnprocessed();

	// GetDebugWindow
	virtual TConsoleWindow* GetDebugWindow(const char*) { return 0; }
	virtual TConsoleDebugDisplay* GetDebugWindowDisplay(const char*) { return 0; }
	// AddDebugDisplay -- The debug display operations are stubs in this build.
	virtual void* AddDebugDisplay(char*, TConsoleDebugDisplay*, unsigned int, unsigned int, bool, bool) { return 0; }
	virtual bool VisibleDebugDisplay(void*) { return false;}
	virtual void ShowDebugDisplay(void*, bool) {}
	virtual void SizeDebugDisplay(void*, int, int) {}
	virtual void MoveDebugDisplay(void*, int, int) {}
	virtual void DockDebugDisplay(void*, unsigned int) {}
	virtual void DrawDebugString(void*, const char*, TVector2&, const TColor&, DBGALIGN) {}
	virtual bool DrawRectangle(const TRectangle*, bool, TColor&, bool, float, bool) { return false;}
	virtual bool DrawRectangles(TRectangle*, TColor*, int) { return false;}
	virtual void LogRegisteredWindows() const {}
	// printf
	virtual void printf(const char*) {}
	virtual void printf(const TString&) {}
	// GetActive
	virtual bool GetActive() { return false;}
	virtual bool GetMini() { return false;}
	virtual TVector2 GetTextExtents() const { return TVector2(0.0f, 0.0f);}
	virtual void SetActive(bool, bool) {}
	virtual void SavePreferences();
	virtual void SaveVariables();
	virtual void LoadVariables();
	virtual void ReloadVariables();

	// SetCommandLine
	virtual void SetCommandLine(const char*) {}
	virtual void ParseCommandLine(const TArray<TString>&);
	virtual void OnVariableChange(cvar*);
	virtual void LoadConstants(const char*);
	void ParseParams(const TArray<TString>&);
	// GetMovingWindow
	virtual TConsoleWindow* GetMovingWindow() const { return 0; }
	virtual void SetMovingWindow(TConsoleWindow*) {}
	virtual TConsoleWindow* GetSizingWindow() const { return 0; }
	virtual void SetSizingWindow(TConsoleWindow*) {}
	// GetConsoleWindow
	virtual TConsoleWindow* GetConsoleWindow() { return 0; }







	// SaveWindowSettings
	virtual void SaveWindowSettings(__sFILE*, TConsoleWindow*) {}
};

extern void* g_pPS2VarsBuffer;
extern unsigned int g_PS2VarsBufferSize;

#endif
