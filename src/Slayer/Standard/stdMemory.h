#ifndef STDMEMORY_H
#define STDMEMORY_H

class TPersistentDataPrim
{
public:
	static void DebugLog(const char*, const char*, int);
	static void VerifyReady(int, void*, const char*, int);
};

class CDMAMemManager
{
public:
	static void SetRenderingStatus(bool bIsRendering);
	static void DeferredDelete(void* handle);
	static void DeletePending();

private:
	class MemToGo
	{
	public:
		MemToGo();
		void Add(void* handle);
		void DeletePending();

		unsigned int m_numHandles;
		unsigned int m_hHandle[2304];
	};

	static MemToGo s_dmaMemToGo[2];
	static int s_currentDeadList;
	static bool s_isRendering;
};

void MemSet(void* pDst, int pData, unsigned int pLen);
void MemSet2(void* pDst, unsigned short sData, unsigned int numShorts);
void MemSet4(void* pDst, unsigned int data, unsigned int numLongs);
void MemCpy(void* pDst, const void* pSrc, unsigned int pLen);
void MemMove(void* pDst, const void* pSrc, unsigned int pLen);
int MemCmp(const void* pDst, const void* pSrc, unsigned int pLen);
void StrCpy(char* pDst, const char* pSrc);
void StrNCpy(char* pDst, const char* pSrc, unsigned int len);
void StrCat(char* pDst, const char* pSrc);
int StrCmp(const char* pDst, const char* pSrc);
int StrICmp(const char* pDst, const char* pSrc);
int StrNCmp(const char* pS1, const char* pS2, unsigned int pLen);
int StrNICmp(const char* pS1, const char* pS2, unsigned int pLen);
unsigned int StrLen(const char* pSrc);
char* StrStr(const char* fullString, const char* containedString);
char* StrIStr(const char* fullString, const char* containedString);
char* StrChr(const char* ps1, int ch);
char* StrRChr(const char* ps1, int ch);
bool IsDigit(char c);

#endif
