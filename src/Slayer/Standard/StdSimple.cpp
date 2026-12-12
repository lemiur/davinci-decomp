#include "StdSimple.h"
#include "StdCrcPathList.h"
#include "StdStringManage.h"
#include "StdTrivialMemoryPool.h"
#include "stdMemory.h"
#include "stdheap.h"
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

class TMemoryCategory
{
public:
	char pName[64];
	char pDisplayName[64];
	TMemoryGroup group;
	unsigned int current;
	int countAllocs;
	unsigned int mark;
	int index;
	int systemAlloc_bytes;
	int systemAlloc_count;
	TMemoryCategory* pNext;
};

class TMemState
{
public:
	TMemoryCategory* pMemCategoryList;
	TMemoryCategory* pMemCategoryTail;
	TMemoryCategory* pMemCategoryCur;
	TMemoryCategory* pMemCategoryStack[64];
	TMemoryCategory* pMemHidden;
	TMemoryCategory* pMemStrings;
	TMemoryCategory* pMemIDStrings;
	TMemoryCategory* pQuickBackup;
	int nMemCategoryStack;
	int bytesDuringHidden;
	TMemoryCategory dMemCategory_Buffer[128];
	int nMemCategory_Buffer;
	unsigned int peakMemory;
	unsigned int curMemory;
	unsigned int curMemoryCount;
	unsigned int peakMemoryCount;
	int nSequence;
	int nDeletes;
	short refinement;
	int currentCategoryLocked;
	bool gracefulOutOfMemory;
	void Reset();
};

static TMemState s_state;
int g_memoryPeakAllocation;
const char* __allocFile;
int __allocLine = -1;
void GlobalMemory(int*, int*);

static inline int GetAllocatedMemory()
{
	int allocated, remaining;
	GlobalMemory(&allocated, &remaining);
	return allocated;
}

#include "StdMem_System.h"



static char rootComponent[260];
static int rootLength;
static bool rootLocked;
static TCrcPathList tfilenamePathList;


TIF_Standard* IStandard = &InstStandard;

void* _PhysicalMem_Allocate(int size, char*, int, EPhysicalMemoryType);
void _PhysicalMem_Protect(int, void*);
void _PhysicalMem_Free(void* pData);














void TMemState::Reset() // NONMATCHING: short string literals use GP-relative addressing
{
	refinement = 0;
	TMemoryCategory& mem_default = dMemCategory_Buffer[0];
	nMemCategory_Buffer = 1;
	mem_default.group = MEMORY_GROUP_DEFAULT;
	mem_default.current = mem_default.mark = mem_default.countAllocs = 0;
	mem_default.pNext = 0;
	mem_default.index = 0;
	currentCategoryLocked = 0;
	StrCpy(mem_default.pName, "Default");
	StrCpy(mem_default.pDisplayName, "");

	pMemCategoryList = pMemCategoryTail = pMemCategoryCur = &mem_default;





	pMemHidden = 0;

	pMemCategoryStack[0] = &mem_default;
	nMemCategoryStack = 1;
	bytesDuringHidden = 0;

	peakMemory = 0;
	curMemory = 0;
	curMemoryCount = 0;
	peakMemoryCount = 0;
	nSequence = 0;
	nDeletes = 0;

	pQuickBackup = 0;
	pMemStrings = 0;
	pMemIDStrings = 0;
}













void _Cat_SetStrings(bool status) // NONMATCHING: Strings literal uses GP-relative addressing
{












	if (status)
	{
		if (!s_state.pMemStrings)
		{
			IStandard->base.Mem_PushCategory("Strings", MEMORY_GROUP_DEFAULT);
			s_state.pQuickBackup = 0;
			s_state.pMemStrings = s_state.pMemCategoryCur;
			IStandard->base.Mem_PopCategory("Strings");
		}

		s_state.pQuickBackup = s_state.pMemCategoryCur;
		s_state.pMemCategoryCur = s_state.pMemStrings;
	}
	else
	{
		s_state.pMemCategoryCur = s_state.pQuickBackup;
		s_state.pQuickBackup = 0;
	}





}
void _Cat_SetIDStrings(bool status)
{











	if (status)
	{
		if (!s_state.pMemIDStrings)
		{
			IStandard->base.Mem_PushCategory("Strings(ID)", MEMORY_GROUP_DEFAULT);
			s_state.pQuickBackup = 0;
			s_state.pMemIDStrings = s_state.pMemCategoryCur;
			IStandard->base.Mem_PopCategory("Strings(ID)");
		}

		s_state.pQuickBackup = s_state.pMemCategoryCur;
		s_state.pMemCategoryCur = s_state.pMemIDStrings;
	}
	else
	{
		s_state.pMemCategoryCur = s_state.pQuickBackup;
		s_state.pQuickBackup = 0;
	}





}











void* g_pTempBuffer;
unsigned int g_iTempBufferSize;
bool g_iTempBufferLock;






















void* _Mem_LockTemp(unsigned int size)
{

	g_iTempBufferLock = true;

	if (size > g_iTempBufferSize)
	{
		if (g_pTempBuffer)
			Heap_Free(g_pTempBuffer);
		g_pTempBuffer = Heap_Alloc(g_iTempBufferSize = size);
	}

	return g_pTempBuffer;
}





void _Mem_UnlockTemp() { g_iTempBufferLock = false; }

void _Mem_FreeTemp()
{
	if (g_pTempBuffer)
	{
		Heap_Free(g_pTempBuffer);
		g_pTempBuffer = 0;
		g_iTempBufferSize = 0;
	}
}






























































































































void _SetArtificialCategory(const char* pBuffer, const char* pDisplayMessage, TMemoryGroup group, unsigned int currentByteTotal, int allocCount) // NONMATCHING: existing category return and new entry scheduling differ
{
	TMemoryCategory* pScan;
	for (pScan = s_state.pMemCategoryList; pScan; pScan = pScan->pNext)
	{
		if (group == pScan->group && pScan->pDisplayName[0] && !StrCmp(pScan->pName, pBuffer))
			break;
	}

	if (pScan)
	{


		StrCpy(pScan->pDisplayName, pDisplayMessage);
		pScan->current = currentByteTotal;
		return;
	}
	pScan = &s_state.dMemCategory_Buffer[s_state.nMemCategory_Buffer];
	pScan->group = group;
	pScan->current = currentByteTotal;
	pScan->countAllocs = allocCount;
	pScan->mark = 0;
	pScan->index = s_state.nMemCategory_Buffer;
	pScan->systemAlloc_bytes = pScan->systemAlloc_count = 0;


	StrCpy(pScan->pName, pBuffer);
	StrCpy(pScan->pDisplayName, pDisplayMessage);
	pScan->pNext = 0;

	++s_state.nMemCategory_Buffer;

	s_state.pMemCategoryTail->pNext = pScan;
	s_state.pMemCategoryTail = pScan;
}


void _PushCategory(const char* pBuffer, TMemoryGroup group) // NONMATCHING: dvc rebuild pairs interleaved s_state HI16 incorrectly at +0xb8
{
	if (s_state.nMemCategoryStack >= 64)
		return;









	s_state.pMemCategoryStack[s_state.nMemCategoryStack++] = s_state.pMemCategoryCur;


	TMemoryCategory* pScan = s_state.pMemCategoryList;
	while (pScan) {
		if (group == pScan->group && !StrCmp(pScan->pName, pBuffer))
			break;
		pScan = pScan->pNext;
	}
	if (!pScan)
	{
		if (s_state.nMemCategory_Buffer >= 128)
			return;







		pScan = &s_state.dMemCategory_Buffer[s_state.nMemCategory_Buffer++];
		pScan->group = group;
		pScan->current = 0;
		pScan->countAllocs = 0;
		pScan->index = s_state.nMemCategory_Buffer - 1;
		pScan->mark = 0;
		pScan->systemAlloc_bytes = pScan->systemAlloc_count = 0;

		StrCpy(pScan->pName, pBuffer);
		pScan->pNext = 0;

		s_state.pMemCategoryTail->pNext = pScan;
		s_state.pMemCategoryTail = pScan;
	}
	if (s_state.currentCategoryLocked > 0)
		pScan = s_state.pMemCategoryCur;

	s_state.pMemCategoryCur = pScan;





}
void _PopCategory(const char* pBuffer)
{
	if (s_state.nMemCategoryStack <= 0)
		return;





	if (strcmp(s_state.pMemCategoryCur->pName, pBuffer)) {
		if (s_state.currentCategoryLocked > 0)
			--s_state.nMemCategoryStack;






		return;
	}





	s_state.pMemCategoryCur = s_state.pMemCategoryStack[--s_state.nMemCategoryStack];





}













void _BeginHiddenCategory(const char* pBuffer) // NONMATCHING: dvc rebuild pairs interleaved s_state HI16 incorrectly at +0x48
{
	TMemoryCategory* pScan;

	for (pScan = s_state.pMemCategoryList; pScan; pScan = pScan->pNext)
	{
		if (!StrICmp(pScan->pName, pBuffer))
			break;
	}
	if (!pScan)
	{

		pScan = &s_state.dMemCategory_Buffer[s_state.nMemCategory_Buffer++];
		pScan->group = MEMORY_GROUP_HIDDEN;
		pScan->current = 0;
		pScan->countAllocs = 0;
		pScan->systemAlloc_bytes = pScan->systemAlloc_count = 0;

		StrCpy(pScan->pName, pBuffer);
		pScan->pNext = 0;

		s_state.pMemCategoryTail->pNext = pScan;
		s_state.pMemCategoryTail = pScan;
	}

	pScan->mark = GetAllocatedMemory();
	s_state.pMemHidden = pScan;

	s_state.bytesDuringHidden = 0;
}
void _EndHiddenCategory()
{

	++s_state.pMemHidden->countAllocs;
	int bytes = GetAllocatedMemory() - s_state.pMemHidden->mark - s_state.bytesDuringHidden;
	s_state.pMemHidden->current += bytes;
	s_state.pMemHidden->mark = 0;
	s_state.pMemHidden = 0;

	s_state.curMemory += bytes;
	if (s_state.curMemory > s_state.peakMemory)
		s_state.peakMemory = s_state.curMemory;

	s_state.bytesDuringHidden = 0;

}





































































void _LogCategory(const TMemoryCategory*) { }
















































void _LogGroup(TMemoryGroup, const char*) { }























































































void _LogSequenceGroup(int) { }

































void _SetRefinementCategory(short index)
{
	s_state.refinement = index;
}
short _GetRefinementCategory()
{
	return s_state.refinement;
}





















void _LogRefinementGroup(int) { }
void _LockCategory(bool status)
{
	if (status)
		++s_state.currentCategoryLocked;
	else
		--s_state.currentCategoryLocked;
}
void _QueryTotal(unsigned int* pCurrent, unsigned int* pPeak)
{
	*pCurrent = s_state.curMemory;
	*pPeak = s_state.peakMemory;
}
void _QueryCount(unsigned int* pCurrent, unsigned int* pPeak)
{
	*pCurrent = s_state.curMemoryCount;
	*pPeak = s_state.peakMemoryCount;
}

void _QueryAllocations(unsigned int* pNews, unsigned int* pDeletes)
{
	*pNews = s_state.nSequence;
	*pDeletes = s_state.nDeletes;
}



void _ErrorToUser(TErrorToUser, bool, const TString&) { }





void _Log(const char*) { }


void _Trace(const char*) { }


void _Error(const char*) { }


void _Warning(TWarningCategory, const char*) { }















bool _Abort(const char* pMessage)
{
	char buffer[256];
	if (StrLen(pMessage) < 220)
	{
		sprintf(buffer, "(FATAL ERROR) %s", pMessage);
		IStandard->base.pLog(buffer);
	}
	else
	{
		IStandard->base.pLog("(FATAL ERROR)");
		IStandard->base.pLog(pMessage);
	}




	exit(-1);


	return false;
}
void _GetFileAndLine(const char* file, int line)
{
	__allocFile = file;
	__allocLine = line;
}


char* _GetRoot()
{
	return rootComponent;
}




int _GetRootLength() { return rootLength; }

void _SetRoot(const char* path)
{
	if (rootLocked)
		return;

	StrCpy(rootComponent, path);

	rootLength = StrLen(rootComponent);
}

TCrcPathList* _GetPathList()
{
	return &tfilenamePathList;
}

void _GracefulOutOfMemory(bool status)
{
	s_state.gracefulOutOfMemory = status;
}
int g_memAllocForTimers;
int g_memFreeForTimers;
int g_memBytesLoaded;
int g_memAtomsLoaded;
int g_memBytesLoaded_2;
int g_memAtomsLoaded_2;
int g_memAllocs;
int g_memFrees;
float g_timeDiskSerialize;

inline TIF_BaseGlobal::TIF_BaseGlobal()
{
	pIF = 0;
	m_memAllocForTimers = &g_memAllocForTimers;
	m_memFreeForTimers = &g_memFreeForTimers;
	m_memBytesLoaded = &g_memBytesLoaded;
	m_memAtomsLoaded = &g_memAtomsLoaded;
	m_memBytesLoaded_2 = &g_memBytesLoaded_2;
	m_memAtomsLoaded_2 = &g_memAtomsLoaded_2;
	m_memAllocs = &g_memAllocs;
	m_memFrees = &g_memFrees;
	m_timeDiskSerialize = &g_timeDiskSerialize;
	m_pMemoryPool = 0;
	Allocate = 0;
	Free = 0;
	LogMemory = 0;
	pLog = 0;
	pTrace = 0;
	pError = 0;
	pWarning = 0;
	pAbort = 0;
	GetFileAndLine = 0;
	AddStringRef = 0;
	RegisterString = 0;
	UnregisterString = 0;
	QueryStringAllocs = 0;
	IndicateStringUse = 0;
	LogStrings = 0;
	ClearStringUseCounts = 0;
	NetLog = 0;
	Mem_BeginHiddenCategory = 0;
	Mem_EndHiddenCategory = 0;
	MemCat_SetStrings = 0;
	MemCat_SetIdStrings = 0;
	Mem_PushCategory = 0;
	Mem_PopCategory = 0;
	Mem_QueryCategory = 0;
	Mem_QueryCurrentCategory = 0;
	Mem_QueryTotal = 0;
	Mem_QueryCount = 0;
	Mem_QueryAllocations = 0;
	Mem_LogGroup = 0;
	Mem_LogCategory = 0;
	Mem_LogSequenceGroup = 0;
	Mem_LogRefinementGroup = 0;
	Mem_LockCategory = 0;
	Mem_Verify = 0;
	Mem_Verify_Ext = 0;
	Mem_SetArtificialCategory = 0;
	Mem_SetRefinementCategory = 0;
	Mem_GetRefinementCategory = 0;
	Mem_QueryRefinementCategory = 0;
	Mem_QueryRefinementCategory_Extended = 0;
	PhysicalMem_Allocate = 0;
	PhysicalMem_Protect = 0;
	PhysicalMem_Free = 0;
	allocFile = 0;
	allocLine = -1;
	isExtern = true;
	GetRoot = 0;
	SetRoot = 0;
	GetRootLength = 0;
	GetPathList = 0;
	Mem_LockTemp = 0;
	Mem_UnlockTemp = 0;
	Mem_FreeTemp = 0;
	ErrorToUser = 0;
	StdDXTConverter_Init = 0;
	StdDXTConverter_Uninit = 0;
}




TIF_Standard::TIF_Standard(int _version, const char* _desc, unsigned int _flags, int strucSize)
	: fInterfaceLock(false)
{

	StrCpy(desc, _desc);
	version = _version;
	flags = _flags;
	size = strucSize;
	pReserved = 0;

	if (this == &InstStandard)
		StdInterfaceReset();
}

TIF_Standard::~TIF_Standard()
{
}












bool CmpInterface(const TIF_Standard* i1, const char* pDesc, int size, int ver)
{
	if (i1->version != ver)
		return false;

	if (i1->size != size) return false;
	return StrCmp(i1->desc, pDesc) == 0;
}





TIF_Standard* StdGetInterface() { return IStandard; }




void StdInterfaceLock(bool fLock)
{
	IStandard->fInterfaceLock = fLock;
}
void StdInterfaceAssign(const TIF_BaseGlobal& source)
{
	if (IStandard->fInterfaceLock)
		return;
	if (source.pIF) IStandard->base.pIF = source.pIF;





	IStandard->base.m_memAllocForTimers = source.m_memAllocForTimers;
	IStandard->base.m_memFreeForTimers = source.m_memFreeForTimers;
	IStandard->base.m_memBytesLoaded = source.m_memBytesLoaded;
	IStandard->base.m_memAtomsLoaded = source.m_memAtomsLoaded;
	IStandard->base.m_memBytesLoaded_2 = source.m_memBytesLoaded_2;
	IStandard->base.m_memAtomsLoaded_2 = source.m_memAtomsLoaded_2;
	IStandard->base.m_memAllocs = source.m_memAllocs;
	IStandard->base.m_memFrees = source.m_memFrees;
	IStandard->base.m_timeDiskSerialize = source.m_timeDiskSerialize;

	if (source.LogMemory) IStandard->base.LogMemory = source.LogMemory;
	if (source.GracefulOutOfMemory) IStandard->base.GracefulOutOfMemory = source.GracefulOutOfMemory;
	if (source.Allocate) IStandard->base.Allocate = source.Allocate;
	if (source.Free) IStandard->base.Free = source.Free;
	if (source.pLog) IStandard->base.pLog = source.pLog;
	if (source.pTrace) IStandard->base.pTrace = source.pTrace;
	if (source.pError) IStandard->base.pError = source.pError;
	if (source.pWarning) IStandard->base.pWarning = source.pWarning;
	if (source.pAbort) IStandard->base.pAbort = source.pAbort;

	if (source.NetLog) IStandard->base.NetLog = source.NetLog;
	if (source.GetFileAndLine) IStandard->base.GetFileAndLine = source.GetFileAndLine;
	if (source.Mem_Verify) IStandard->base.Mem_Verify = source.Mem_Verify;
	if (source.Mem_Verify_Ext) IStandard->base.Mem_Verify_Ext = source.Mem_Verify_Ext;
	if (source.Mem_QueryRefinementCategory) IStandard->base.Mem_QueryRefinementCategory = source.Mem_QueryRefinementCategory;
	if (source.Mem_QueryRefinementCategory_Extended) IStandard->base.Mem_QueryRefinementCategory_Extended = source.Mem_QueryRefinementCategory_Extended;


	if (source.Mem_QueryTotal) IStandard->base.Mem_QueryTotal = source.Mem_QueryTotal;
	if (source.Mem_QueryCount) IStandard->base.Mem_QueryCount = source.Mem_QueryCount;
	if (source.Mem_QueryCategory) IStandard->base.Mem_QueryCategory = source.Mem_QueryCategory;
	if (source.Mem_QueryCurrentCategory) IStandard->base.Mem_QueryCurrentCategory = source.Mem_QueryCurrentCategory;
	if (source.Mem_BeginHiddenCategory) IStandard->base.Mem_BeginHiddenCategory = source.Mem_BeginHiddenCategory;
	if (source.Mem_EndHiddenCategory) IStandard->base.Mem_EndHiddenCategory = source.Mem_EndHiddenCategory;
	if (source.Mem_SetArtificialCategory) IStandard->base.Mem_SetArtificialCategory = source.Mem_SetArtificialCategory;

	if (source.MemCat_SetStrings) IStandard->base.MemCat_SetStrings = source.MemCat_SetStrings;
	if (source.MemCat_SetIdStrings) IStandard->base.MemCat_SetIdStrings = source.MemCat_SetIdStrings;

	if (source.Mem_PushCategory) IStandard->base.Mem_PushCategory = source.Mem_PushCategory;
	if (source.Mem_PopCategory) IStandard->base.Mem_PopCategory = source.Mem_PopCategory;
	if (source.Mem_LogGroup) IStandard->base.Mem_LogGroup = source.Mem_LogGroup;
	if (source.Mem_LogCategory) IStandard->base.Mem_LogCategory = source.Mem_LogCategory;
	if (source.Mem_LogSequenceGroup) IStandard->base.Mem_LogSequenceGroup = source.Mem_LogSequenceGroup;
	if (source.Mem_LogRefinementGroup) IStandard->base.Mem_LogRefinementGroup = source.Mem_LogRefinementGroup;

	if (source.Mem_LockCategory) IStandard->base.Mem_LockCategory = source.Mem_LockCategory;
	if (source.PhysicalMem_Allocate) IStandard->base.PhysicalMem_Allocate = source.PhysicalMem_Allocate;
	if (source.PhysicalMem_Protect) IStandard->base.PhysicalMem_Protect = source.PhysicalMem_Protect;
	if (source.PhysicalMem_Free) IStandard->base.PhysicalMem_Free = source.PhysicalMem_Free;



	if (source.Mem_QueryAllocations) IStandard->base.Mem_QueryAllocations = source.Mem_QueryAllocations;

	if (source.ErrorToUser) IStandard->base.ErrorToUser = source.ErrorToUser;

	if (source.IndicateStringUse) IStandard->base.IndicateStringUse = source.IndicateStringUse;
	if (source.RegisterString) IStandard->base.RegisterString = source.RegisterString;
	if (source.AddStringRef) IStandard->base.AddStringRef = source.AddStringRef;
	if (source.UnregisterString) IStandard->base.UnregisterString = source.UnregisterString;
	if (source.QueryStringAllocs) IStandard->base.QueryStringAllocs = source.QueryStringAllocs;
	if (source.LogStrings) IStandard->base.LogStrings = source.LogStrings;
	if (source.ClearStringUseCounts) IStandard->base.ClearStringUseCounts = source.ClearStringUseCounts;
















	if (source.StdDXTConverter_Init) IStandard->base.StdDXTConverter_Init = source.StdDXTConverter_Init;
	if (source.StdDXTConverter_Uninit) IStandard->base.StdDXTConverter_Uninit = source.StdDXTConverter_Uninit;


	if (source.GetRoot) IStandard->base.GetRoot = source.GetRoot;
	if (source.SetRoot) IStandard->base.SetRoot = source.SetRoot;
	if (source.GetRootLength) IStandard->base.GetRootLength = source.GetRootLength;
	if (source.GetPathList) IStandard->base.GetPathList = source.GetPathList;


	if (source.Mem_LockTemp) IStandard->base.Mem_LockTemp = source.Mem_LockTemp;
	if (source.Mem_FreeTemp) IStandard->base.Mem_FreeTemp = source.Mem_FreeTemp;
	if (source.Mem_UnlockTemp) IStandard->base.Mem_UnlockTemp = source.Mem_UnlockTemp;

}

void StdInterfaceReset()
{
	IStandard = &InstStandard;





	*IStandard->base.m_memAllocForTimers = *IStandard->base.m_memFreeForTimers = 0;
	*IStandard->base.m_memBytesLoaded = *IStandard->base.m_memAtomsLoaded = 0;
	*IStandard->base.m_memBytesLoaded_2 = *IStandard->base.m_memAtomsLoaded_2 = 0;
	*IStandard->base.m_memAllocs = *IStandard->base.m_memFrees = 0;
	*IStandard->base.m_timeDiskSerialize = 0;

	IStandard->base.Allocate = _Allocate;






	IStandard->base.Free = _Free;
	IStandard->base.pLog = _Log;
	IStandard->base.pTrace = _Trace;
	IStandard->base.pError = _Error;
	IStandard->base.pWarning = _Warning;
	IStandard->base.pAbort = _Abort;

	IStandard->base.GetFileAndLine = _GetFileAndLine;

	IStandard->base.Mem_Verify = _Verify;
	IStandard->base.Mem_Verify_Ext = _Verify_Ext;
	IStandard->base.Mem_BeginHiddenCategory = _BeginHiddenCategory;
	IStandard->base.Mem_EndHiddenCategory = _EndHiddenCategory;
	IStandard->base.MemCat_SetStrings = _Cat_SetStrings;
	IStandard->base.MemCat_SetIdStrings = _Cat_SetIDStrings;
	IStandard->base.Mem_PushCategory = _PushCategory;
	IStandard->base.Mem_PopCategory = _PopCategory;
	IStandard->base.Mem_QueryTotal = _QueryTotal;
	IStandard->base.Mem_QueryCount = _QueryCount;
	IStandard->base.Mem_QueryCategory = _QueryCategory;
	IStandard->base.Mem_QueryCurrentCategory = _QueryCurrentCategory;
	IStandard->base.Mem_LogCategory = _LogCategory;
	IStandard->base.Mem_LogGroup = _LogGroup;
	IStandard->base.Mem_LogSequenceGroup = _LogSequenceGroup;
	IStandard->base.Mem_LogRefinementGroup = _LogRefinementGroup;
	IStandard->base.Mem_LockCategory = _LockCategory;
	IStandard->base.Mem_SetArtificialCategory = _SetArtificialCategory;
	IStandard->base.Mem_QueryRefinementCategory = _QueryRefinementCategory;
	IStandard->base.Mem_QueryRefinementCategory_Extended = _QueryRefinementCategory_Extended;
	IStandard->base.Mem_SetRefinementCategory = _SetRefinementCategory;
	IStandard->base.Mem_GetRefinementCategory = _GetRefinementCategory;
	IStandard->base.PhysicalMem_Allocate = _PhysicalMem_Allocate;
	IStandard->base.PhysicalMem_Protect = _PhysicalMem_Protect;
	IStandard->base.PhysicalMem_Free = _PhysicalMem_Free;

	IStandard->base.RegisterString = StringsManager::RegisterString;
	IStandard->base.AddStringRef = StringsManager::AddStringRef;
	IStandard->base.UnregisterString = StringsManager::UnregisterString;
	IStandard->base.QueryStringAllocs = StringsManager::QueryStringAllocs;
	IStandard->base.LogStrings = StringsManager::LogStrings;
	IStandard->base.ClearStringUseCounts = StringsManager::ClearStringUseCounts;
















	IStandard->base.StdDXTConverter_Init = 0;
	IStandard->base.StdDXTConverter_Uninit = 0;

	IStandard->base.ErrorToUser = _ErrorToUser;

	IStandard->base.Mem_QueryAllocations = _QueryAllocations;


	IStandard->base.GetRoot = _GetRoot;
	IStandard->base.SetRoot = _SetRoot;
	IStandard->base.GetRootLength = _GetRootLength;
	IStandard->base.GetPathList = _GetPathList;


	IStandard->base.Mem_LockTemp = _Mem_LockTemp;
	IStandard->base.Mem_FreeTemp = _Mem_FreeTemp;
	IStandard->base.Mem_UnlockTemp = _Mem_UnlockTemp;



	IStandard->base.AlignAllocate = _memAlignAlloc;




	IStandard->base.GracefulOutOfMemory = _GracefulOutOfMemory;
}



















































































































































































































































































































































































































































































































































































































































































































































































































































































































































































































































































































































































































































void* _PhysicalMem_Allocate(int size, char*, int, EPhysicalMemoryType)
{
	return new char[size];
}




void _PhysicalMem_Protect(int, void*) { }

void _PhysicalMem_Free(void* pData)
{
	delete pData; // BUG: the allocation uses new[], but 00419ff0 jumps to scalar delete.
}
