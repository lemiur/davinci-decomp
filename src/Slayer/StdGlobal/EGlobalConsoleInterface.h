#ifndef EGLOBALCONSOLEINTERFACE_H
#define EGLOBALCONSOLEINTERFACE_H

#include "StdString.h"
#include "StdDynArray.h"
#include "StdMathVector.h"

class TColor;
class TRectangle;
class TConsoleWindow;
class TConsoleDebugDisplay;
class cvar;
struct __sFILE;
enum DBGALIGN { DBG_LEFT, DBG_RIGHT, DBG_CENTER };

int StrICmp(const char*, const char*);
int AToI(const char*);
float AToF(const char*);
int AlphaAscendingSortProc(const TString*, const TString*);

class TConsoleCommand
{
protected:
	TString m_strUsage;
public:
	virtual bool Execute(const TArray<TString>&) = 0;
	virtual const TString& GetUsage() const { return m_strUsage; }
	virtual const char* GetDescription() const = 0;





	virtual void GetCompletions(char*, TArray<TString>*) {}
};

class TConsoleInterface
{
public:
	class TVariableContainer
	{
	public:
		virtual unsigned int Count() const = 0;
		virtual cvar* Get(const char*) const = 0;
		virtual bool SetOrPrint(const char*, const char*) = 0;
		virtual void GetList(TArray<TString>&) const = 0;
		virtual void GetByPattern(const char*, TArray<TString>&) = 0;
		virtual void GetSortedList(TArray<TString>*) const = 0;
		virtual bool GetValue(const TString&, TString*) const = 0;
		virtual void SetDelayed(const char*, const char*, bool) = 0;
		virtual bool AddVariable(const char*, bool*, const char*, void (*)(void*), bool) = 0;
		virtual bool AddVariable(const char*, TString*, const char*, void (*)(void*), bool) = 0;
		virtual bool AddVariable(const char*, float*, const char*, void (*)(void*), bool, float, float) = 0;
		virtual bool AddVariable(const char*, int*, const char*, void (*)(void*), bool, int, int) = 0;
		virtual bool AddVariable(const char*, TColor*, const char*, void (*)(void*), bool) = 0;
	};

	class TConstantContainer
	{
	public:
		virtual bool AddConstant(const char*, bool*) = 0;
		virtual bool AddConstant(const char*, TString*) = 0;
		virtual bool AddConstant(const char*, float*, float, float) = 0;
		virtual bool AddConstant(const char*, int*, int, int) = 0;
	};

	class TCommandContainer
	{
	public:
		virtual TConsoleCommand* Get(const char*) = 0;
		virtual void AddCommand(const char*, TConsoleCommand*, bool, bool) = 0;
		virtual void AddCommand(const char*, TConsoleCommand*) = 0;
		virtual unsigned int Count() const = 0;
		virtual void GetCommandStrings(TArray<TString>&) const = 0;
	};

	virtual void Shutdown() = 0;
	virtual void ExecLine(const char* lpszLine, bool fEcho) = 0;
	virtual bool ExecFile(const char* lpszFile, bool) = 0;
	virtual void ProcessInput() = 0;
	virtual void Render() = 0;
	virtual void RenderWindows() = 0;
	virtual void ScriptStartup() = 0;
	virtual void ScriptShutdown() = 0;
	virtual void ReportUnprocessed() = 0;
	virtual TConsoleWindow* GetDebugWindow(const char*) = 0;
	virtual TConsoleDebugDisplay* GetDebugWindowDisplay(const char*) = 0;
	virtual void* AddDebugDisplay(char*, TConsoleDebugDisplay*, unsigned int, unsigned int, bool, bool) = 0;
	virtual bool VisibleDebugDisplay(void*) = 0;
	virtual void ShowDebugDisplay(void*, bool) = 0;
	virtual void SizeDebugDisplay(void*, int, int) = 0;
	virtual void MoveDebugDisplay(void*, int, int) = 0;
	virtual void DockDebugDisplay(void*, unsigned int) = 0;
	virtual void DrawDebugString(void*, const char*, TVector2&, const TColor&, DBGALIGN) = 0;
	virtual bool DrawRectangle(const TRectangle*, bool, TColor&, bool, float, bool) = 0;
	virtual bool DrawRectangles(TRectangle*, TColor*, int) = 0;
	virtual void LogRegisteredWindows() const = 0;
	virtual void printf(const char*) = 0;
	virtual void printf(const TString&) = 0;
	virtual bool GetActive() = 0;
	virtual bool GetMini() = 0;
	virtual TVector2 GetTextExtents() const = 0;
	virtual void SetActive(bool, bool) = 0;
	virtual void SavePreferences() = 0;
	virtual void SetCommandLine(const char*) = 0;
	virtual void ParseCommandLine(const TArray<TString>& dArg) = 0;
	virtual void OnVariableChange(cvar* lpcv) = 0;
	virtual void LoadConstants(const char* lpszFile) = 0;
	virtual int CustomCommand_GetCount() = 0;
	virtual const char* CustomCommand_Get(int idx) = 0;
	virtual TConsoleWindow* GetMovingWindow() const = 0;
	virtual void SetMovingWindow(TConsoleWindow*) = 0;
	virtual TConsoleWindow* GetSizingWindow() const = 0;
	virtual void SetSizingWindow(TConsoleWindow*) = 0;
	virtual void SaveVariables() = 0;
	virtual void LoadVariables() = 0;
	virtual void ReloadVariables() = 0;
	virtual TVariableContainer& Variables() = 0;
	virtual TConstantContainer& Constants() = 0;
	virtual TCommandContainer& Commands() = 0;
};

extern TConsoleInterface* g_lpConsole;

TConsoleInterface* CreateConsole();
void DestroyConsole(TConsoleInterface*);

#endif
