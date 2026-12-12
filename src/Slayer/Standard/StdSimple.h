#ifndef STDSIMPLE_H
#define STDSIMPLE_H

class TTrivialMemoryPool;
class TEInterface;
class TCrcPathList;
class TMemoryCategory;
class TString;
enum EPhysicalMemoryType { PHYSICAL_MEMORY_DEFAULT };
enum TMemoryGroup { MEMORY_GROUP_DEFAULT, MEMORY_GROUP_HIDDEN = 6 };
enum TWarningCategory
{
	WARNING_Animation,
	WARNING_Audio,
	WARNING_Cinematics,
	WARNING_CharacterArt,
	WARNING_Design,
	WARNING_EnvironmentalArt,
	WARNING_FXArt,
	WARNING_Scripting,
	WARNING_LevelDesign,
	WARNING_MiscArt,
	WARNING_Programming,
	WARNING_Count,
};
enum TErrorToUser { ERROR_TO_USER_DEFAULT };

class TIF_BaseGlobal
{
public:
	TIF_BaseGlobal();
	TEInterface* pIF;
	void* (*Mem_LockTemp)(unsigned int);
	void (*Mem_UnlockTemp)();
	void (*Mem_FreeTemp)();
	void (*LogMemory)();
	void (*GracefulOutOfMemory)(bool);
	void* (*AlignAllocate)(unsigned int, unsigned int);
	void* (*Allocate)(unsigned int);
	void (*Free)(void*);
	void (*pLog)(const char*);
	void (*pTrace)(const char*);
	void (*pError)(const char*);
	void (*pWarning)(TWarningCategory, const char*);
	bool (*pAbort)(const char*);
	void (*GetFileAndLine)(const char*, int);
	void (*NetLog)(const char*);
	void (*Mem_Verify)(const char*, int);
	void (*Mem_Verify_Ext)(const char*, int, const char*, int);
	void (*Mem_BeginHiddenCategory)(const char*);
	void (*Mem_EndHiddenCategory)();
	void (*Mem_SetArtificialCategory)(const char*, const char*, TMemoryGroup, unsigned int, int);
	void (*MemCat_SetStrings)(bool);
	void (*MemCat_SetIdStrings)(bool);
	void (*Mem_PushCategory)(const char*, TMemoryGroup);
	void (*Mem_PopCategory)(const char*);
	TMemoryCategory* (*Mem_QueryCategory)(int&);
	TMemoryCategory* (*Mem_QueryCurrentCategory)();
	void (*Mem_QueryTotal)(unsigned int*, unsigned int*);
	void (*Mem_QueryCount)(unsigned int*, unsigned int*);
	void (*Mem_LogGroup)(TMemoryGroup, const char*);
	void (*Mem_LogCategory)(const TMemoryCategory*);
	void (*Mem_LogSequenceGroup)(int);
	void (*Mem_LogRefinementGroup)(int);
	void (*Mem_LockCategory)(bool);
	void* (*PhysicalMem_Allocate)(int, char*, int, EPhysicalMemoryType);
	void (*PhysicalMem_Protect)(int, void*);
	void (*PhysicalMem_Free)(void*);
	void (*Mem_SetRefinementCategory)(short);
	short (*Mem_GetRefinementCategory)();
	void (*Mem_QueryRefinementCategory)(short, short, bool (*)(int, short));
	void (*Mem_QueryRefinementCategory_Extended)(short, short, bool (*)(int, short, const char*, int));
	void (*Mem_QueryAllocations)(unsigned int*, unsigned int*);
	void (*ErrorToUser)(TErrorToUser, bool, const TString&);
	char* (*RegisterString)(const char*);
	void (*AddStringRef)(char*);
	void (*UnregisterString)(char*);
	void (*IndicateStringUse)(char*);
	void (*QueryStringAllocs)(int&, bool);
	void (*ClearStringUseCounts)();
	void (*LogStrings)();
	void (*StdDXTConverter_Init)();
	void (*StdDXTConverter_Uninit)();
	char* (*GetRoot)();
	int (*GetRootLength)();
	void (*SetRoot)(const char*);
	TCrcPathList* (*GetPathList)();
	const char* allocFile;
	int allocLine;
	bool isExtern;
	int* m_memAllocForTimers;
	int* m_memFreeForTimers;
	int* m_memBytesLoaded;
	int* m_memAtomsLoaded;
	int* m_memBytesLoaded_2;
	int* m_memAtomsLoaded_2;
	int* m_memAllocs;
	int* m_memFrees;
	float* m_timeDiskSerialize;
	TTrivialMemoryPool* m_pMemoryPool;
};

class TIF_Standard
{
public:
	int version;
	unsigned int flags;
	char desc[32];
	int size;
	void* pReserved;
	bool fInterfaceLock;
	TIF_BaseGlobal base;

	TIF_Standard(int _version, const char* _desc, unsigned int _flags, int strucSize);
	virtual ~TIF_Standard();
};

extern TIF_Standard InstStandard;
extern TIF_Standard* IStandard;

// This build strips warnings before the message expression is evaluated.
#ifdef _DEBUG
#define Warning(category, message) IStandard->base.pWarning(category, *(message))
#else
#define Warning(category, message)
#endif

void StdInterfaceReset();
void StdInterfaceAssign(const TIF_BaseGlobal& source);
void StdInterfaceLock(bool fLock);
TIF_Standard* StdGetInterface();
bool CmpInterface(const TIF_Standard* i1, const char* pDesc, int size, int ver);

#endif
