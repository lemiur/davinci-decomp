#ifndef GAMELOADLOG_H
#define GAMELOADLOG_H

class TStrTable;

// TGameLoadLog -- The loading screen's log: the last messages shown while a level loads, and the memory they take.
class TGameLoadLog
{
public:
	static void Clear();
	static void Message(const char* string, bool treatAsTemporary, bool updateRender);
	static void SetEnabled(bool enable);
	static void RenderMemory(bool force);

	static TStrTable* m_stringTable;
	static int m_nString;
	static unsigned short m_dString[25];
	static bool m_overwriteLatestMessage;
	static bool m_enabled;
};

#endif
