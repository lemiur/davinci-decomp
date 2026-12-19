#include "GameLoadLog.h"
#include "StdStringTable.h"
#include "GameAPI.h"
#include "EGInterface.h"
TStrTable* TGameLoadLog::m_stringTable;
int TGameLoadLog::m_nString;
unsigned short TGameLoadLog::m_dString[25];
bool TGameLoadLog::m_overwriteLatestMessage;
bool TGameLoadLog::m_enabled = true;























void TGameLoadLog::Clear()
{
	delete m_stringTable;
	m_stringTable = 0;
	m_nString = 0;
}
void TGameLoadLog::Message(const char* string, bool treatAsTemporary, bool updateRender)
{
	if (!m_enabled)
		return;



	if (!m_stringTable)
		m_stringTable = new TStrTable;

	unsigned short index = m_stringTable->Insert(string, false); // not in the debug info
	if (m_overwriteLatestMessage)
		m_nString--;

	if (m_nString == 25)
	{
		m_nString--;
		for (int i = 0; i < m_nString; i++)
			m_dString[i] = m_dString[i + 1];
	}

	m_dString[m_nString++] = index;
	m_overwriteLatestMessage = treatAsTemporary;

	if (updateRender)
		{ IStandard->base.pIF->pEngine->Context_FrameBegin(true, 0); RenderMemory(false); IStandard->base.pIF->pEngine->Context_FrameEnd(true, 0); }


}
void TGameLoadLog::SetEnabled(bool enable)
{
	m_enabled = enable;
	if (enable && !m_stringTable)

		m_stringTable = new TStrTable;

}

// UNWRITTEN: void TGameLoadLog::RenderMemory(bool force)
