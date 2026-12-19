#ifndef IDIRECTOR_H
#define IDIRECTOR_H

#include "IStreamedCinematicManager.h"

class TDirectorItem;
class TItemList;


































































// IDirector -- A streamed cinematic driven by a tree of director items. The virtuals and the layout to
// m_playIfPlayerIsDead are declared; the item lists are spans named by comment.
class IDirector : public IStreamedCinematicManager
{
public:
	ENTITY_RTTI(IDirector, IStreamedCinematicManager)
	virtual void UpdateCinematicTree(); // slot 144
	virtual TItemList& GetItemList(TDirectorItem* pItem);
	virtual TDirectorItem* AddCinematicItem(TDirectorItem* pItem, const char* pszName, IObject* pObject, TDirectorItem* pItemAfter);
	virtual void RemoveCinematicItem(TDirectorItem* pItemParent, TDirectorItem* pItem);
	virtual void StartRunning(TDirectorItem* pItem, float fSplitTime);
	virtual void StopRunning(TDirectorItem* pItem, float fSplitTime);
	virtual float GetLastEventTime();
	virtual void ElapseToEnd(); // slot 151
	bool PlayIfPlayerIsDead() const { return m_playIfPlayerIsDead; }
	unsigned char unk540[0x568 - 0x540]; // m_aItemList, m_aRuntimeList, m_aRunningHash
	bool m_bElapseToEndNextTick; // +0x568
	bool m_playIfPlayerIsDead;
	unsigned char unk56a[0x580 - 0x56a]; // m_dTriggerWhenDone and m_bDirectChildren
};

#endif
