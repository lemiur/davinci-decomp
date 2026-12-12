#ifndef GAMEUI_H
#define GAMEUI_H

#include "ReactionSystem.h"

class TWatch;
class TMessage;

class TGUIMemRecord
{
public:
	unsigned int nAllocs;
	unsigned int nDeallocs;
	float aps;
	float dps;
};

class TGameInterface
{
public:
	TWatch* pWatch;
	TMessage* pTimed;
	TMessage* pImmediate;
	float m_fMemElapsed;
	TGUIMemRecord m_aMemRecordOld;
	unsigned char unk20[12]; // m_dComboDisplays
	TReactionDescDetailed m_detailedReaction;
	// Members from dReaction through m_pSpikeDisplayTimes are not declared yet.
};

#endif
