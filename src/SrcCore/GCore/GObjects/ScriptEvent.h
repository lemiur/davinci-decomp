#ifndef SCRIPTEVENT_H
#define SCRIPTEVENT_H

#include "StdDynArray.h"
#include "StdString.h"

class ICharacter;

// TCharScriptEvent -- Something a character's script does when its animation or sequence reaches a frame.
class TCharScriptEvent
{
public:






	virtual void Trigger(TArray<TCharScriptEvent*>&);
	virtual void UnTrigger() {}
	virtual void Activate() {}
	virtual void Deactivate() {}

	TString m_compareName;
	int m_frame;
	bool m_bExecuted;
	bool m_bCompareNameIsAnim;
	float m_chance;
};

// TCharScriptEventSet -- The events read from one script event file.
class TCharScriptEventSet
{
public:
	TArray<TCharScriptEvent*> m_dpEvents;
	virtual void Clear();
	~TCharScriptEventSet() { Clear(); }
	TString m_fileName;
};

// TCharScriptEventManager -- Fires a character's script events as its current sequence plays.
class TCharScriptEventManager
{
public:
	virtual void Update(bool);
	virtual void UpdateManager();
	~TCharScriptEventManager();

	TArray<TCharScriptEvent*> m_dpCurrentEvents;
	ICharacter* m_pCharacter;
	TCharScriptEventSet* m_pEventSet;
	TString m_currentSequence;
	int m_lastFrame;
};

#endif
