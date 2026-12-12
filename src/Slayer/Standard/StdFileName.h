#ifndef STDFILENAME_H
#define STDFILENAME_H

class TString;

enum CaseType { CASE_KEEP, CASE_LOWER };
enum AppendFileType { APPEND_EXT, FILE_ONLY };

class TFileName
{
public:
	CaseType useCase;
	bool bAbsolutePath;
	short pathIndex;
	char fileComponent[64];
	char extComponent[12];
	bool Compare(const TFileName& test, int with) const;
	bool ComparePathFile(const TFileName& test) const;
	bool ComparePath(const TFileName& test) const;
	void FileAppend(const char* appendText);
	bool ChildPath(const TString& child);
	bool ChildPath(const char* child);
	bool ParentPath();
	int GetPathLen() const;
	int GetFileLen() const;
	int GetExtLen(bool addExtSeparator) const;
	const char* GetExt(bool addExtSeparator) const;
	char* GetPath() const;
	const char* GetFile(AppendFileType appendExt = FILE_ONLY) const;
	char* GetFilePath(AppendFileType appendExt = APPEND_EXT) const;
	char* ErrorPath() const;
	static char CorrectSeparator();
	static char WrongSeparator();
	void _GetFullFilePath_OptionalErrors(char* fullPathName, bool bLogErrors) const;
	char* GetFullFilePath() const;
	void SetFileOnly(const TFileName& newFile);
	void SetFile(const TFileName& newFile);
	void SetPath(const TFileName& newPath);
	void Set(const TFileName& filename);
	void SetExt(const TString& ext);
	void SetFile(const TString& file);
	void SetPath(const TString& path);
	void Set(const TString& path);
	void SetExt(const char* ext);
	void SetFileOnly(const char* file);
	void SetFile(const char* file);
	void SetPath(const char* path);
	void Set(const char* path);
	static char* GetRoot();
	static void InitRoot(const TString& root, bool ignoreCase);
	TFileName(const char* path, CaseType eLowerCase = CASE_LOWER);
	TFileName(const TString& path, CaseType eLowerCase = CASE_LOWER);









	void Clear()
	{
		bAbsolutePath = false;
		pathIndex = -1;
		fileComponent[0] = 0;
		extComponent[0] = 0;
	}






	TFileName(const TFileName& filename) : useCase(CASE_LOWER)
	{
		Set(filename);
	}





	TFileName(CaseType eLowerCase = CASE_LOWER)
		: useCase(eLowerCase)
	{
		Clear();
	}









	~TFileName()
	{
	}
};


// TCrcPathList storage and remaining methods are not declared yet.
class TCrcPathList
{
public:
	short AddString(char* string);
	char* GetString(short index);
};
class TTrivialMemoryPool;
struct TIF_BaseGlobal
{
	// pIF, Mem_LockTemp, Mem_UnlockTemp, Mem_FreeTemp
	// LogMemory, GracefulOutOfMemory, AlignAllocate, Allocate
	// Free, pLog, pTrace, pError
	// pWarning
	unsigned char unk0[0x34];
	bool (*pAbort)(const char* message);
	// GetFileAndLine, NetLog
	// Mem_Verify, Mem_Verify_Ext, Mem_BeginHiddenCategory, Mem_EndHiddenCategory
	// Mem_SetArtificialCategory, MemCat_SetStrings, MemCat_SetIdStrings, Mem_PushCategory
	// Mem_PopCategory, Mem_QueryCategory, Mem_QueryCurrentCategory, Mem_QueryTotal
	// Mem_QueryCount, Mem_LogGroup, Mem_LogCategory, Mem_LogSequenceGroup
	// Mem_LogRefinementGroup, Mem_LockCategory, PhysicalMem_Allocate, PhysicalMem_Protect
	// PhysicalMem_Free, Mem_SetRefinementCategory, Mem_GetRefinementCategory, Mem_QueryRefinementCategory
	// Mem_QueryRefinementCategory_Extended, Mem_QueryAllocations, ErrorToUser, RegisterString
	// AddStringRef, UnregisterString, IndicateStringUse, QueryStringAllocs
	// ClearStringUseCounts, LogStrings, StdDXTConverter_Init, StdDXTConverter_Uninit
	unsigned char unk38[0x98];
	char* (*GetRoot)();
	int (*GetRootLength)();
	void (*SetRoot)(const char*);
	TCrcPathList* (*GetPathList)();
	char* allocFile;
	int allocLine;
	unsigned char isExtern;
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
struct TIF_Standard
{
	int version;
	unsigned int flags;
	char desc[32];
	int size;
	void* pReserved;
	bool fInterfaceLock;
	TIF_BaseGlobal base;
	virtual ~TIF_Standard();
};
extern TIF_Standard* IStandard;

#endif
