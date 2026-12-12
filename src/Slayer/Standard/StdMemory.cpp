// StdMemory.cpp -- memory, string and deferred DMA storage operations
#include "stdMemory.h"
#include <eetypes.h>
#include <string.h>

const unsigned int QWORD_MASK = sizeof(u_long128) - 1;
const unsigned int WORD_MASK = sizeof(unsigned int) - 1;














void TPersistentDataPrim::DebugLog(const char*, const char*, int) { }




void TPersistentDataPrim::VerifyReady(int, void*, const char*, int) { }

void MemSet(void* pDst, int pData, unsigned int pLen)
{
	if (!pLen)
		return;





	int length = pLen;
	if (pDst && !pData)
	{
		char* pTmp = static_cast<char*>(pDst);
		if (reinterpret_cast<unsigned int>(pTmp) & QWORD_MASK)
		{


			int amount = sizeof(u_long128) - (reinterpret_cast<unsigned int>(pTmp) & QWORD_MASK);

			amount = length < amount ? length : amount;

			length -= amount;

			while (amount > 0)
			{
				*pTmp++ = 0;
				--amount;
			}
		}





		if (length > 0)
		{
			int numQWord = length >> 4;
			int rest = length & QWORD_MASK;
			u_long128* pQWDes = reinterpret_cast<u_long128*>(pTmp);


			while (numQWord > 0)
			{
				*pQWDes++ = 0;
				--numQWord;
			}

			char* pBDes = reinterpret_cast<char*>(pQWDes);
			while (rest > 0)
			{
				*pBDes++ = 0;
				--rest;
			}
		}

	}
	else
		memset(pDst, pData, pLen);


















































}

void MemSet2(void* pDst, unsigned short sData, unsigned int numShorts)
{
	if (!numShorts)
		return;


	if (pDst)
	{

		unsigned int data = sData;
















































		unsigned short* tmp = static_cast<unsigned short*>(pDst);
		for (int a = numShorts - 1; a >= 0; --a)
		{
			*tmp++ = data;
		}
	}

}

void MemSet4(void* pDst, unsigned int data, unsigned int numLongs)
{
	if (!numLongs)
		return;


	if (pDst)
	{























		unsigned int* tmp = static_cast<unsigned int*>(pDst);
		for (int a = numLongs - 1; a >= 0; --a)
		{
			*tmp++ = data;
		}
	}

}











void MemCpy(void* pDst, const void* pSrc, unsigned int pLen)
{
	if (!pLen)
		return;



	if (pSrc && pDst)
	{
		if ((reinterpret_cast<unsigned int>(pSrc) & QWORD_MASK) || (reinterpret_cast<unsigned int>(pDst) & QWORD_MASK))
		{
			if (!(reinterpret_cast<unsigned int>(pSrc) & WORD_MASK) && !(reinterpret_cast<unsigned int>(pDst) & WORD_MASK))
			{
				int numWord = pLen >> 2;
				int rest = pLen & WORD_MASK;
				unsigned int* pWDes = static_cast<unsigned int*>(pDst);
				const unsigned int* pWSrc = static_cast<const unsigned int*>(pSrc);


				while (numWord > 0)
				{
					*pWDes++ = *pWSrc++;
					--numWord;
				}

				if (rest > 0)
				{
					signed char* pBDes = reinterpret_cast<signed char*>(pWDes);
					const signed char* pBSrc = reinterpret_cast<const signed char*>(pWSrc);

					while (rest > 0)
					{
						*pBDes++ = *pBSrc++;
						--rest;
					}
				}
			}
			else
			{
				memcpy(pDst, pSrc, pLen);
			}
		}
		else
		{
			int numQword = pLen >> 4;
			int rest = pLen & QWORD_MASK;
			u_long128* pQDes = static_cast<u_long128*>(pDst);
			const u_long128* pQSrc = static_cast<const u_long128*>(pSrc);




			while (numQword > 0)
			{
				*pQDes++ = *pQSrc++;
				--numQword;
			}

			if (rest > 0)
			{
				signed char* pBDes = reinterpret_cast<signed char*>(pQDes);
				const signed char* pBSrc = reinterpret_cast<const signed char*>(pQSrc);

				while (rest > 0)
				{
					*pBDes++ = *pBSrc++;
					--rest;
				}
			}
		}
	}
}











































void MemMove(void* pDst, const void* pSrc, unsigned int pLen)
{
	if (!pLen)
		return;


	if (pSrc && pDst)
		memmove(pDst, pSrc, pLen);
}
int MemCmp(const void* pDst, const void* pSrc, unsigned int pLen)
{

	return pLen ? memcmp(pDst, pSrc, pLen) : 0;



}
void StrCpy(char* pDst, const char* pSrc)
{

	if (pSrc && pDst)
		strcpy(pDst, pSrc);
}













void StrNCpy(char* pDst, const char* pSrc, unsigned int len)
{
	if (!len)
		return;


	if (pSrc && pDst)
		strncpy(pDst, pSrc, len);
}


void StrCat(char* pDst, const char* pSrc)
{

	if (pSrc && pDst)
		strcat(pDst, pSrc);
}
int StrCmp(const char* pDst, const char* pSrc)
{




	int diff = strcmp(pDst, pSrc);
	if (!diff)
		return diff;
	else
		return diff < 0 ? -1 : 1;



}
int StrICmp(const char* pDst, const char* pSrc)
{




	int diff = strcasecmp(pDst, pSrc);
	if (!diff)
		return diff;
	else
		return diff < 0 ? -1 : 1;



}
int StrNCmp(const char* pS1, const char* pS2, unsigned int pLen)
{
	if (!pLen)
		return 0;





	int diff = strncmp(pS1, pS2, pLen);
	if (!diff)
		return diff;
	else
		return diff < 0 ? -1 : 1;



}
int StrNICmp(const char* pS1, const char* pS2, unsigned int pLen)
{
	if (!pLen)
		return 0;





	int diff = strncasecmp(pS1, pS2, pLen);
	if (!diff)
		return diff;
	else
		return diff < 0 ? -1 : 1;



}

unsigned int StrLen(const char* pSrc)
{
	return strlen(pSrc);
}

char* StrStr(const char* fullString, const char* containedString)
{
	return strstr(fullString, containedString);
}

char* StrIStr(const char* fullString, const char* containedString)
{

	int n1 = strlen(fullString);
	int n2 = strlen(containedString);
	while (n1 >= n2)
	{
		if (!strncasecmp(fullString, containedString, n2))
			return const_cast<char*>(fullString);

		++fullString;
		--n1;
	}
	return 0;
}


char* StrChr(const char* ps1, int ch)
{
	return strchr(ps1, ch);
}


char* StrRChr(const char* ps1, int ch)
{
	return strrchr(ps1, ch);
}

bool IsDigit(char c)
{
	return c >= '0' && c <= '9';
}

















CDMAMemManager::MemToGo CDMAMemManager::s_dmaMemToGo[2];
int CDMAMemManager::s_currentDeadList;
bool CDMAMemManager::s_isRendering;








CDMAMemManager::MemToGo::MemToGo()
{
	m_numHandles = 0;
}

inline void CDMAMemManager::MemToGo::Add(void* handle)
{
	m_hHandle[m_numHandles++] = reinterpret_cast<unsigned int>(handle);
}

inline void CDMAMemManager::MemToGo::DeletePending()
{
	unsigned int* pHandle = m_hHandle;
	while (m_numHandles--)
	{
		operator delete(reinterpret_cast<void*>(*pHandle));
		++pHandle;
	}
	m_numHandles = 0;
}


















void CDMAMemManager::SetRenderingStatus(bool bIsRendering) { s_isRendering = bIsRendering; }


void CDMAMemManager::DeferredDelete(void* handle)
{
	if (s_isRendering)
		s_dmaMemToGo[s_currentDeadList].Add(handle);
	else
		operator delete(handle);
}


void CDMAMemManager::DeletePending()
{
	s_currentDeadList = (s_currentDeadList + 1) & 1;

	s_dmaMemToGo[s_currentDeadList].DeletePending();
}
