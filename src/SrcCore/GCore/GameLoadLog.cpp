#include <string.h>
#include "GameLoadLog.h"
#include "StdStringTable.h"
#include "GameAPI.h"
#include "EGInterface.h"
#include "RenderInterface.h"
#include "GO.h"
#include "StdGlobalParams.h"
#include "GInterface.h"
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

void TGameLoadLog::RenderMemory(bool force) // NONMATCHING: retail keeps the originals of three instructions it copies into branch delay slots, and leaves two slots as nop; b38, b50 and b52 under -O4 and every optimizer pragma tried drop them
{
	const char* dString[25];
	for (int i = 0; i < m_nString; i++)
		dString[i] = (*m_stringTable)[m_dString[i]];

	TGOFont::SetCurrentFont("");
	IStandard->base.pIF->pEngine->Draw_ASCIITextArray(32.0f, 32.0f, 16.0f, dString, m_nString, TColor(255, 255, 255, 255), 0.4f, 0.5f);

	int alloc, avail;
	if (!force && IStandard->base.pIF->pDynamicParams && IStandard->base.pIF->pDynamicParams->showNoText)
		return;
	if (!g_pGInterface->pEngine->Sys_GetMemory(alloc, avail))
		return;




	char str[256];

	char s[256] = "Memory: ";
	char f[64];

	FToA(alloc / 1048576.0f, f, 2);
	strcat(s, f);
	strcat(s, alloc < 32u * 1024 * 1024 ? " Available " : " Over ");
	FToA(alloc < 32u * 1024 * 1024 ? (32u * 1024 * 1024 - alloc) / 1048576.0f : (alloc - 32u * 1024 * 1024) / 1048576.0f, f, 2);



	strcat(s, f);
	strcat(s, " MB");

	StrCpy(str, s);


	float w = g_pGInterface->pEngine->Draw_ASCIITextGetStringWidth(str, 1.0f);
	float h = g_pGInterface->pEngine->Draw_TextGetHeight(1.0f);
	IStandard->base.pIF->pEngine->Draw_Rectangle(TRectangle(251 - (int)(0.5f * w), 27, (int)w + 10, (int)h + 10), true, TRGBA(1.0f, 0.0f, 0.0f, 0.0f), false);
	IStandard->base.pIF->pEngine->Draw_ASCIIText(0.5f * (512.0f - w), 32.0f, str, TColor(255, 0, 255, 0), 0.8f, 0.8f, 0.0f);




}
