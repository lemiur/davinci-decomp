#ifndef GAMECONSOLECOMMANDS_H
#define GAMECONSOLECOMMANDS_H

#include "EGlobalConsoleInterface.h"



class TConsoleCommandSetBind : public TConsoleCommand
{
public:
	virtual bool Execute(const TArray<TString>&);
	virtual const char* GetDescription() const { return "Create a controller binding"; }
};
class TConsoleCommandAddBind : public TConsoleCommand
{
public:
	virtual bool Execute(const TArray<TString>&);
	virtual const char* GetDescription() const { return "Add a controller binding to an existing location"; }
};
class TConsoleCommandSetConfig : public TConsoleCommand
{
public:
	virtual bool Execute(const TArray<TString>&);
	virtual const char* GetDescription() const { return "Set a custom controller configuration"; }
};
class TConsoleCommandQuit : public TConsoleCommand
{
public:
	virtual bool Execute(const TArray<TString>&);
	virtual const char* GetDescription() const { return "Quit the game"; }
};

#endif
