#ifndef CONSOLECOMMANDS_H
#define CONSOLECOMMANDS_H
#include "EGlobalConsoleInterface.h"
class TConsoleCommandHelp : public TConsoleCommand
{
public:
	virtual bool Execute(const TArray<TString>&);
	virtual const char* GetDescription() const { return "Get a list of available commands"; }
};
class TConsoleCommandListVars : public TConsoleCommand
{
public:
	virtual bool Execute(const TArray<TString>&);
	virtual const char* GetDescription() const { return "Get a list of available console variables"; }
};
class TConsoleCommandSet : public TConsoleCommand
{
public:
	virtual bool Execute(const TArray<TString>&);
	virtual const char* GetDescription() const { return "Set a console variable"; }
	TConsoleCommandSet();
	virtual void GetCompletions(char*, TArray<TString>*);
};
class TConsoleCommandMoveWindow : public TConsoleCommand
{
public:
	TConsoleCommandMoveWindow();
	virtual const char* GetDescription() const { return "Move specified console window"; }
	virtual bool Execute(const TArray<TString>&);
};
class TConsoleCommandSizeWindow : public TConsoleCommand
{
public:
	TConsoleCommandSizeWindow();
	virtual const char* GetDescription() const { return "Set specified console window size"; }
	virtual bool Execute(const TArray<TString>&);
};
class TConsoleCommandSavePrefs : public TConsoleCommand
{
public:
	virtual bool Execute(const TArray<TString>&);
	virtual const char* GetDescription() const { return "Save out preferences"; }
};
class TConsoleCommandSaveVars : public TConsoleCommand
{
public:
	virtual bool Execute(const TArray<TString>&);
	virtual const char* GetDescription() const { return "Save out console variables"; }
};

#endif
