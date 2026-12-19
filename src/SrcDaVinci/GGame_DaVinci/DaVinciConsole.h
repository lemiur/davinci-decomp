#ifndef DAVINCICONSOLE_H
#define DAVINCICONSOLE_H

#include "IObject.h"
#include "StdMathVector.h"

// TConsoleDebugDisplay -- A debug window the console draws; the layout is the debug info's.
class TConsoleDebugDisplay : public TRTTI
{
public:
	void* m_hDbgWnd;
	TVector2_i m_vLastExtent;
};

// TConsoleDebugDisplayGrappleCam -- The grapple camera's debug display; its tick does nothing in this build.
class TConsoleDebugDisplayGrappleCam : public TConsoleDebugDisplay
{
public:
	static void Tick();
};

// TDaVinciConsoleTicker -- Ticks the game options and the console's debug displays each frame.

class TDaVinciConsoleTicker : public IObject
{
public:
	PROPERTY_RTTI(TDaVinciConsoleTicker, IObject) virtual bool IsEditorType() const { return false; }
	TDaVinciConsoleTicker();
	virtual TScriptDef* GetScriptDef();
	virtual unsigned int GetScriptSize();
	virtual const char* GetScriptName() const;
	virtual void Tick(const TGTickParams& params);
};

#endif
