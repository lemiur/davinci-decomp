#ifndef IDIRECTORINTERACTIVE_H
#define IDIRECTORINTERACTIVE_H

#include "IDirector.h"

// Only what ISingleAnimAmbushObject uses is declared so far; the RTTI (recorded on line 13), the
// virtuals and the members after m_EndTime are not reconstructed yet.
class IDirectorInteractive : public IDirector
{
public:
	static TScriptDef* GetClassScriptDef();
	void Rewind(float scalar);
	float m_StartTime; // +0x580
	float m_EndTime; // +0x584
	unsigned char unk588[0x5d0 - 0x588]; // two flags, m_playModifier through m_CurrentTime, m_Button, m_Text, m_DisplayText, m_TriggerOnStart and m_TriggerOnEnd
};

#endif
