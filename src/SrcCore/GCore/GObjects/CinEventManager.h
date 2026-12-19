#ifndef CINEVENTMANAGER_H
#define CINEVENTMANAGER_H

#include "StdDynArray.h"
#include "TProperty.h"

class IStreamedCinematicManager;
class TFileName;
class TXMLPropertyFormatter;

// TAnimEventTree -- The base of the event trees loaded from an animation's event file.
class TAnimEventTree
{
};






// TCinEventNode -- One event of a streamed cinematic's event tree. Each hook does nothing unless an event overrides it.
class TCinEventNode : public TRTTI
{
public:
	PROPERTY_RTTI(TCinEventNode, TRTTI)
	virtual const char* XML_GetInstName() const { return "CinEventNode"; } static const char* XML_GetName() { return "CinEventNode"; }

	TCinEventNode() {}
	virtual void Init(IStreamedCinematicManager* pCine) {}
	virtual void InitInLevel(IStreamedCinematicManager* pCine) {}
	virtual void FrameTick(int tick, IStreamedCinematicManager* pCine) {}
	virtual void Event_StartPlaying(IStreamedCinematicManager* pCine) {}
	virtual void Event_StopPlaying(IStreamedCinematicManager* pCine) {}
	virtual void Event_Trigger(IStreamedCinematicManager* pCine) {}
	virtual void XML_Serialize(TXMLPropertyFormatter& formatter) {}
};

// TCinEventTree -- The events of one streamed cinematic, in file order.
class TCinEventTree : public TAnimEventTree
{
public:
	virtual ~TCinEventTree();
	void Init(IStreamedCinematicManager* pCine);
	void InitInLevel(IStreamedCinematicManager* pCine);
	void FrameTick(int tick, IStreamedCinematicManager* pCine);
	void Event_StartPlaying(IStreamedCinematicManager* pCine);
	void Event_StopPlaying(IStreamedCinematicManager* pCine);
	void XML_Serialize(TXMLPropertyFormatter& formatter);

	TArray<TCinEventNode*> m_events;
};

// TCinEventManager -- Runs a cinematic's event tree as the cinematic plays.
class TCinEventManager
{
public:
	static TCinEventManager* Create(const TFileName& resource, IStreamedCinematicManager* pParent);
	void Init();
	void InitInLevel();
	void Tick(float elapsed);
	void Event_StartPlaying();
	void Event_StopPlaying();

	float m_elapsed;
	int m_lastTick;
	TCinEventTree* m_pEventTree;
	IStreamedCinematicManager* m_pParent;
};

// TCinEventTreeSerializer -- Loads event trees from their XML files.
class TCinEventTreeSerializer
{
public:
	static TCinEventTree* Lock(const TFileName& resource);
};

#endif
