#include "StdFileIOPS2.h"
#include "StdTextReader.h"
#include "ps2StdFile.h"
#include <libcdvd.h>
#include <sifdev.h>

extern "C" unsigned int strlen(const char*);
extern "C" char* strcpy(char*, const char*);
extern "C" int sprintf(char*, const char*, ...);
extern "C" int abs(int);
unsigned int StrLen(const char*);
void StrCpy(char*, const char*);
char* StrChr(const char*, int);
int StrNCmp(const char*, const char*, unsigned int);
int StrNICmp(const char*, const char*, unsigned int);
int StrICmp(const char*, const char*);
int AToI(const char*);
void MemCpy(void*, const void*, unsigned int);
void MemSet(void*, int, unsigned int);

enum
{
	SECTOR_SHIFT = 11,
	SECTOR_SIZE = 1 << SECTOR_SHIFT,
	CACHE_LINE = 64,
	DEFAULT_BLOCK_SIZE = 64 * 1024,
	LARGE_BLOCK_SIZE = 1024 * 1024,
	HEAP_THRESHOLD = 4 * 1024 * 1024,
	MAX_DIRECTORIES = 2000
};

enum StreamFlags { READ_AHEAD = 1, READ_PENDING = 2, DYNAMIC_BUFFER = 4 };

bool g_sPS2AsyncCDRead = true;
bool TFileReadStream::s_UseMultiStreamFileIO = true;

static unsigned char* AlignBuffer(unsigned char* buffer)
{
	return (unsigned char*)(((unsigned int)buffer + CACHE_LINE - 1) & ~(CACHE_LINE - 1));
}















































bool PS2SyncDiskRead(int fd, void* buf, int size, int& bytesRead, sceCdRMode* mode) // NONMATCHING: sector rounding shift scheduled before the comparison shift
{
	void* readBuffer;
	char* sectorReadBuf = 0;
	sceCdRMode CDMode;


	if (mode)
		CDMode = *mode;
	else
	{
		CDMode.trycount = 0;
		CDMode.spindlctrl = SCECdSpinNom;
		CDMode.datapattern = SCECdSecS2048;
	}

	readBuffer = buf;
	unsigned int numSectors = (size + SECTOR_SIZE - 1) >> SECTOR_SHIFT;

	if (numSectors != (size >> SECTOR_SHIFT))
	{

		sectorReadBuf = new char[numSectors * SECTOR_SIZE];
		readBuffer = sectorReadBuf;
	}






	while (sceCdDiskReady(0) != SCECdComplete) {}

	while (sceCdRead(fd, numSectors, readBuffer, &CDMode) != 1 ||
		   sceCdSync(0) || sceCdGetError())
	{





		while (sceCdDiskReady(0) != SCECdComplete) {}



	}

	if (sectorReadBuf)
	{

		MemCpy(buf, sectorReadBuf, size);
		delete sectorReadBuf; // BUG: original uses scalar delete for a sector array.
	}

	bytesRead = size;

	return true;
}



bool PS2AsyncDiskRead(int fd, void* buf, int size, int& bytesRead, sceCdRMode* mode) // NONMATCHING: sector rounding shift scheduled before the comparison shift
{
	void* readBuffer;
	char* sectorReadBuf = 0;
	sceCdRMode CDMode;
	static bool asyncReadStarted;
	static bool skipNormalRead;
	static char* asyncReadBufferBase;
	static char* asyncReadBuffer;
	static int sectorReady;


	if (mode)
		CDMode = *mode;
	else
	{
		CDMode.trycount = 0;
		CDMode.spindlctrl = SCECdSpinNom;
		CDMode.datapattern = SCECdSecS2048;
	}

	readBuffer = buf;
	unsigned int numSectors = (size + SECTOR_SIZE - 1) >> SECTOR_SHIFT;

	if (numSectors != (size >> SECTOR_SHIFT))
	{

		sectorReadBuf = new char[numSectors * SECTOR_SIZE];
		readBuffer = sectorReadBuf;
	}



	skipNormalRead = false;

	if (asyncReadStarted)
	{
		if (sectorReady != fd || size > DEFAULT_BLOCK_SIZE)
		{

			sceCdPause();
			while (sceCdSync(0)) {}
			asyncReadStarted = false;
		}
		else
		{

			while (sceCdSync(0) || sceCdDiskReady(0) != SCECdComplete) {}
			if (!sceCdGetError())
			{
				MemCpy(readBuffer, asyncReadBuffer, size);
				skipNormalRead = true;
			}

			asyncReadStarted = false;
		}
	}

	while (sceCdDiskReady(0) != SCECdComplete) {}

	if (!skipNormalRead)
	{
		while (sceCdRead(fd, numSectors, readBuffer, &CDMode) != 1 ||
			   sceCdSync(0) || sceCdGetError())
		{

			while (sceCdDiskReady(0) != SCECdComplete) {}
		}
	}

	asyncReadStarted = false;

	if (!asyncReadBuffer)
	{
		asyncReadBufferBase = new char[DEFAULT_BLOCK_SIZE + CACHE_LINE];
		asyncReadBuffer = asyncReadBufferBase;


		while ((unsigned int)asyncReadBuffer & (CACHE_LINE - 1))
			++asyncReadBuffer;
	}
	if (size == DEFAULT_BLOCK_SIZE)
	{
		if (asyncReadBuffer)
		{
			sectorReady = fd + numSectors;
			if (sceCdRead(sectorReady, numSectors, asyncReadBuffer, &CDMode) == 1)
				asyncReadStarted = true;
		}
	}

	if (sectorReadBuf)
	{

		MemCpy(buf, sectorReadBuf, size);
		delete sectorReadBuf; // BUG: original uses scalar delete for a sector array.
	}

	bytesRead = size;

	return true;
}



bool PS2Read(int fd, void* buf, int size, int& bytesRead, sceCdRMode* mode)
{

	if (g_sPS2AsyncCDRead)
	{
		if (!PS2AsyncDiskRead(fd, buf, size, bytesRead, mode))
			return false;
	}
	else
	{
		if (!PS2SyncDiskRead(fd, buf, size, bytesRead, mode))
			return false;
	}





	return true;
}






int TFileInterface::PreSeek_Initiate(const TString&) { return 1; }






bool TFileInterface::PreSeek_Status(int, bool) { return true; }



bool Dir_SetRoot(const char* optionalName) // NONMATCHING: needs TString formatting in StdString.h
{
	if (!optionalName || !*optionalName)
	{
		TString root = { "cdrom0:\\ENGINE\\" };
		TFileName::InitRoot(root, false);
	}
	else
	{
		TString root = { const_cast<char*>(optionalName) };
		TFileName::InitRoot(root, true);
	}


	return true;
}



bool Dir_Create(const TFileName& dir)
{

	bool result = !sceMkdir(dir.GetFullFilePath(), 07777);

	return result;
}












bool Dir_Change(const TFileName&) { return true; }







struct _dirEntry
{
	char* fileName;
	char** resourceList;
	unsigned int fileSize;
	unsigned short extOffset;
	unsigned short resCount;
};

struct _dirspec
{
	int fileCount;
	int dirCount;
	int maxFiles;
	char* dirName;
	int* subdirList;
	_dirEntry* fileList;
};

class DirSystem
{
public:
	DirSystem();
	~DirSystem();
	void LoadDirectory();
	_dirspec* FindDirectory(const char* path);
	int maxDirsAvail;
	_dirspec* directories;
	void AddDirectory(int index, int numSubDir, int numFile, const char* dirName);
	void AddDir(int index, int dirIndex);
	int GetIndexFromDirText(const char* string);
	_dirEntry* AddResourceList(int index, int count);
	void AddFile(int index, const char* file, int fileSize);
};

DirSystem* gDirectorySystem;
DirSystem::DirSystem() : maxDirsAvail(MAX_DIRECTORIES)
{
	directories = new _dirspec[maxDirsAvail];
	if (directories)
		MemSet(directories, 0, sizeof(_dirspec) * maxDirsAvail);
}































void DirSystem::AddDirectory(int index, int numSubDir, int numFile, const char* dirName) // NONMATCHING: needs TString formatting in StdString.h
{
	if (index > maxDirsAvail)
	{
		char message[80];
		sprintf(message, "Out of max dirs! (max = %d)", MAX_DIRECTORIES);
		IStandard->base.pAbort(message);
	}
	directories[index].maxFiles = numFile;
	directories[index].fileList = new _dirEntry[numFile];
	if (directories[index].fileList) MemSet(directories[index].fileList, 0, sizeof(_dirEntry) * numFile);

	directories[index].subdirList = new int[numSubDir];


	directories[index].fileCount = 0;
	directories[index].dirCount = 0;

	directories[index].dirName = new char[strlen(dirName) + 1];
	StrCpy(directories[index].dirName, dirName);
}


void DirSystem::AddFile(int index, const char* file, int fileSize) // NONMATCHING: extension position and name allocation differ
{

	int i = directories[index].fileCount++;


	const char* tmp = StrChr(file, '.');


	unsigned char extPos = tmp ? (unsigned char)(tmp - file) : 0;

	_dirEntry* entry = &directories[index].fileList[i];

	entry->fileName = new char[strlen(file) + 1];
	entry->fileSize = fileSize;
	entry->extOffset = extPos;
	entry->resCount = 0;

	strcpy(entry->fileName, file);
}

_dirEntry* DirSystem::AddResourceList(int index, int count)
{




	_dirEntry* entry = &directories[index].fileList[directories[index].fileCount - 1];


	entry->resourceList = new char*[count];
	if (entry->resourceList)
		MemSet(entry->resourceList, 0, sizeof(char*) * count);

	entry->resCount = count;

	return entry;
}


void DirSystem::AddDir(int index, int dirIndex)
{
	int i = directories[index].dirCount++;
	directories[index].subdirList[i] = dirIndex;
}

int DirSystem::GetIndexFromDirText(const char* string)
{

	while (*string < '0' || *string > '9') ++string;

	return AToI(string) + 1;
}







DirSystem::~DirSystem()
{
	if (directories)
	{
		for (int i = 0; i < maxDirsAvail; ++i)
		{
			_dirspec& dir = directories[i];
			if (dir.subdirList)
			{
				delete[] dir.subdirList;
				dir.subdirList = 0;
			}
			if (dir.dirName)
			{
				delete[] dir.dirName;
				dir.dirName = 0;
			}
			if (!dir.fileList)
				continue;
			for (int j = 0; j < dir.maxFiles; ++j)
			{
				_dirEntry& entry = dir.fileList[j];
				if (entry.fileName)
				{
					delete[] entry.fileName;
					entry.fileName = 0;
				}
				if (!entry.resourceList)
					continue;
				for (int k = 0; k < entry.resCount; ++k)
				{
					if (entry.resourceList[k])
					{
						delete[] entry.resourceList[k];
						entry.resourceList[k] = 0;
					}
				}
				delete[] entry.resourceList;
			}
			delete[] dir.fileList;
		}
		delete[] directories;
	}
}

inline void DirSystem::LoadDirectory()
{
	TFileName name;
	name.SetFile("directory.txt");
	TTextReaderParams params("", "'\"", " \t", "#");
	params.bReturnDelimiters = false;
	params.bConvertToLowerCase = false;
	TTextReader reader(name, params);
	int index = 0;

	for (unsigned int i = 0; i < reader.nLines; ++i)
	{
		if (!reader.GetLineStringCount(i))
			continue;
		const char* tag = reader.GetLineString(i, 0);
		if (*tag != '[')
			continue;
		++tag;
		if (!StrNCmp(tag, "FILE", 4))
		{
			const char* file = reader.GetLineString(i, 1);
			AddFile(index, file, AToI(reader.GetLineString(i, 2)));
		}
		else if (!StrNCmp(tag, "RSRC", 4))
		{
			int count = AToI(reader.GetLineString(i, 1));
			_dirEntry* entry = AddResourceList(index, count);
			for (int j = 0; j < count; ++j)
			{
				char* resource = reader.GetLineString(i, j + 2);
				entry->resourceList[j] = new char[StrLen(resource) + 1];
				StrCpy(entry->resourceList[j], resource);
			}
		}
		else if (!StrNCmp(tag, "INDX", 4))
		{
			int child = GetIndexFromDirText(reader.GetLineString(i, 1));
			if (child)
				AddDir(index, child);
		}
		else if (!StrNCmp(tag, "DIR", 3) || !StrNCmp(tag, "ROOT", 4))
		{
			index = *tag == 'D' ? GetIndexFromDirText(tag) : 0;
			const char* dir = reader.GetLineString(i, 1);
			unsigned int end = i + 1;
			while (end < reader.nLines && (!reader.GetLineString(end, 0) ||
			       StrNCmp(reader.GetLineString(end, 0), "[END]", 5)))
				++end;
			int subdirs = AToI(reader.GetLineString(end, 1));
			int files = AToI(reader.GetLineString(end, 2));
			AddDirectory(index, subdirs, files, dir);
		}
	}
}

inline _dirspec* DirSystem::FindDirectory(const char* path)
{
	int index = 0;
	const char* next = StrChr(path, TFileName::CorrectSeparator());
	while (*path && next)
	{
		int len = next - path;
		if (*path == TFileName::CorrectSeparator())
		{
			++path;
			--len;
		}
		_dirspec* dir = &directories[index];
		index = -1;
		for (int i = 0; i < dir->dirCount; ++i)
		{
			int child = dir->subdirList[i];
			const char* name = directories[child].dirName;
			if (!StrNICmp(name, path, len) && !name[len])
			{
				index = child;
				break;
			}
		}
		if (index < 0)
			return 0;
		path = next + 1;
		next = StrChr(path, TFileName::CorrectSeparator());
	}
	return &directories[index];
}

enum _wildcardenum { EXACT_NAME, PARTIAL_WILDCARD, FULL_WILDCARD };

static bool Matches(const TFileName& filespec, const char* name, int extOffset,
                    _wildcardenum file, _wildcardenum ext)
{
	if (file == FULL_WILDCARD && ext == FULL_WILDCARD)
		return true;
	if (file == EXACT_NAME && StrNICmp(name, filespec.GetFile(), extOffset - 1))
		return false;
	if (ext == EXACT_NAME && StrICmp(name + extOffset + 1, filespec.GetExt(false)))
		return false;
	return true;
}

















































void Dir_CleanUp() // NONMATCHING: directory destructor remains out of line
{
	if (gDirectorySystem)
		delete gDirectorySystem;
	gDirectorySystem = 0;

}




bool Dir_Find(TArray<TRefFile*>& dDstList, const TFileName& filespec, bool getFiles, bool getDirs, bool) // NONMATCHING: needs TString assignment and TArray pointer specialization in StdString.h and StdDynArray.h
{



	if (!gDirectorySystem)
	{
		gDirectorySystem = new DirSystem;
		gDirectorySystem->LoadDirectory();
	}

	_wildcardenum wildCardExt;
	if (!StrChr(filespec.GetExt(false), '*'))
	{

		wildCardExt = EXACT_NAME;
	}
	else if (filespec.GetExtLen(false) >= 2)
	{
		wildCardExt = PARTIAL_WILDCARD;
	}
	else
		wildCardExt = FULL_WILDCARD;


	_wildcardenum wildCardFile;
	if (!StrChr(filespec.GetFile(), '*'))
	{

		wildCardFile = EXACT_NAME;
	}
	else if (filespec.GetFileLen() >= 2)
	{
		wildCardFile = PARTIAL_WILDCARD;
	}
	else
		wildCardFile = FULL_WILDCARD;



	_dirspec* dir = gDirectorySystem->FindDirectory(filespec.GetPath());

	if (!dir) return false;

	if (getFiles)
	{
		for (int a = 0; a < dir->fileCount; ++a)
		{
			bool match = Matches(filespec, dir->fileList[a].fileName, dir->fileList[a].extOffset, wildCardFile, wildCardExt);

			if (match)
			{
				TRefFile* pRef = new TRefFile;
				pRef->name.pData = dir->fileList[a].fileName;
				pRef->attr = 0;
				pRef->size = dir->fileList[a].fileSize;

				dDstList.Add(pRef);
			}
		}
	}

	if (getDirs)
	{
		for (int a = 0; a < dir->dirCount; ++a)
		{
			char* name = gDirectorySystem->directories[dir->subdirList[a]].dirName;

			bool match = Matches(filespec, name, 0, wildCardFile, FULL_WILDCARD);

			if (match)
			{
				TRefFile* pRef = new TRefFile;
				pRef->name.pData = name;
				pRef->attr = 0;
				pRef->size = 0;

				dDstList.Add(pRef);
			}
		}
	}

	return dDstList.Length() != 0;








































}








































unsigned int File_TimeAndDate(const TFileName& filename)
{
	unsigned int fileTime;
	sce_stat stats;
	int err = sceGetstat(filename.GetFullFilePath(), &stats);
	if (err)
	{

		return 1;
	}


	fileTime = stats.st_mtime[1];
	fileTime |= stats.st_mtime[2] << 6;
	fileTime |= stats.st_mtime[3] << 12;
	fileTime |= stats.st_mtime[4] << 17;
	fileTime |= stats.st_mtime[5] << 22;

	fileTime |= (stats.st_mtime[6] + (stats.st_mtime[7] << 8) - 1980) << 26;

	return fileTime;
}







bool File_SetReadOnly(const TFileName&, bool) { return true; }



























bool File_Read(const TFileName& filename, void*& pData, int& size, int maxSize) // NONMATCHING: stream constructor and cleanup inlining differ
{


	TFileReadStream file(filename, -1);

	if (!file.Open())
	{

		return false;
	}

	int fileLength = file.Length();
	if (fileLength < 0)
	{

		file.Close();
		return false;
	}

	if (maxSize && maxSize < fileLength)
	{
		file.Close();
		return false;
	}


	size = fileLength;
	pData = new unsigned char[size + 1];

	file.Read(pData, size);
	file.Close();

	return true;
}











int File_Length(const TFileName& filename)
{



	TPS2PakFileEntryInfo fileInfo;
	return PakFileFind(filename.GetFullFilePath(), fileInfo) ? fileInfo.size : 0;
















}



bool File_Exists(const TFileName& filename)
{



	TPS2PakFileEntryInfo fileInfo;
	return PakFileFind(filename.GetFullFilePath(), fileInfo);













}

extern "C" unsigned int stricrc32(const char* text);

namespace std
{
	template<class Iterator> void sort(Iterator first, Iterator last);
	template<class Iterator, class T> Iterator lower_bound(Iterator first, Iterator last, const T& value);
}

static TIDString PakFileId(const char* name)
{
	TIDString id;
	id.m_CRC = stricrc32(name);
	return id;
}

static TPS2PakFileEntryInfo* FindPakEntry(const TIDString& name)
{
	TPS2PakFileEntryInfo key;
	key.name = name;
	TPS2PakFileEntryInfo* first = pPS2PakFileDirectory->pData;
	return std::lower_bound(first, first + pPS2PakFileDirectory->Length(), key);
}















void ConstructPS2FilePakHashTable(const char* lpszName) // NONMATCHING: needs TIDString(const char*), TArrayImpl::SetAllocLength and MSL sort
{




	int ps2DiskHashFile = sceOpen(lpszName, SCE_RDONLY, 0777);

	if (ps2DiskHashFile < 0)
	{
		char message[384];
		sprintf(message, "Error Opening Disk Pak Hash File %s!\n", lpszName);
		IStandard->base.pAbort(message);
	}

	int fileSize = sceLseek(ps2DiskHashFile, 0, SCE_SEEK_END);


	sceLseek(ps2DiskHashFile, 0, SCE_SEEK_SET);


	char* pRawBuffer = new char[fileSize];
	char* pHashFileBuffer = pRawBuffer;



	int bytesRead;
	sceCdlFILE cdFileInfo;
	const char* hashFileName = StrChr(lpszName, ':') + 1;
	sceCdSearchFile(&cdFileInfo, hashFileName);

	PS2Read(cdFileInfo.lsn, pHashFileBuffer, fileSize, bytesRead, 0);


	sceClose(ps2DiskHashFile);


	pPS2PakFileDirectory = new TArray<TPS2PakFileEntryInfo>;





	char* currChar = pHashFileBuffer;
	while (currChar - pHashFileBuffer < fileSize)
	{
		char* filename = currChar;
		unsigned char currBreak = 0;
		char* lineSpaces[3];
		while (*currChar != '\r')
		{
			if (*currChar == ' ')
			{
				*currChar = 0;
				if (currBreak == 3)
				{
					lineSpaces[0] = lineSpaces[1];
					lineSpaces[1] = lineSpaces[2];
					currBreak--;
				}
				lineSpaces[currBreak++] = currChar + 1;
			}
			currChar++;
		}
		*currChar = 0;
		currChar += 2;

		unsigned char pakFileNum = AToI(lineSpaces[0]);
		unsigned int size = AToI(lineSpaces[1]);
		unsigned int offset = AToI(lineSpaces[2]);

		int lsn = ps2PakFileLSN[pakFileNum] + (offset >> SECTOR_SHIFT);




		char filenameinpak[256];
		sprintf(filenameinpak, "%s%s", "", filename);
		TPS2PakFileEntryInfo entry = { size, offset, lsn, PakFileId(filenameinpak), pakFileNum };
		pPS2PakFileDirectory->Add(entry);
	}

	TPS2PakFileEntryInfo* first = pPS2PakFileDirectory->pData;

	std::sort(first, first + pPS2PakFileDirectory->Length());

	delete[] pRawBuffer;
}



bool PakFileFind(const char* file, TPS2PakFileEntryInfo& node) // NONMATCHING: needs TString::FindNext, Remove and Insert, TIDString(const char*) and MSL lower_bound
{

	char localName[256];
	StrCpy(localName, file);


	char* hashFileName = StrChr(localName, ':');
	if (!hashFileName)
	{
		const char* root = TFileName::GetRoot();
		unsigned int rootLength = StrLen(root);
		const char* relative = file;
		while (rootLength && !StrNICmp(relative, root, rootLength))
			relative += rootLength;
		while (*relative == '\\')
			++relative;
		sprintf(localName, "%s%s", root, relative);
		hashFileName = localName;
	}
	else
	{
		++hashFileName;
		while (*hashFileName == '\\' || *hashFileName == '/')
			++hashFileName;
	}



























	TIDString idFile = PakFileId(hashFileName);
	TPS2PakFileEntryInfo* itr = FindPakEntry(idFile);
	TPS2PakFileEntryInfo* closestEntryItr = 0;
	int shortestDistance = 0x7fffffff;
	TPS2PakFileEntryInfo* end = pPS2PakFileDirectory->pData + pPS2PakFileDirectory->Length();
	for (; itr != end && itr->name.m_CRC == idFile.m_CRC; ++itr)
	{
		int distance = abs(itr->lsn - gPS2CurrHeadPos);
		if (distance < shortestDistance)
		{
			shortestDistance = distance;
			closestEntryItr = itr;
		}
	}
	if (closestEntryItr)
	{
		node = *closestEntryItr;
		return true;
	}



	for (char* c = hashFileName; *c; ++c)
	{
		if (*c == TFileName::CorrectSeparator())
			*c = TFileName::WrongSeparator();
	}

	idFile = PakFileId(hashFileName);
	itr = FindPakEntry(idFile);
	closestEntryItr = 0;
	shortestDistance = 0x7fffffff;
	end = pPS2PakFileDirectory->pData + pPS2PakFileDirectory->Length();
	for (; itr != end && itr->name.m_CRC == idFile.m_CRC; ++itr)
	{
		int distance = abs(itr->lsn - gPS2CurrHeadPos);
		if (distance < shortestDistance)
		{
			shortestDistance = distance;
			closestEntryItr = itr;
		}
	}
	if (closestEntryItr)
	{
		node = *closestEntryItr;
		return true;
	}









	return false;
}



TFileName MakePakFilename(const TPS2PakFileEntryInfo& entryInfo) // NONMATCHING: pak name format string relocation differs
{
	char buffer[16];
	sprintf(buffer, "%s_%d.%s", pPS2DiskPakFile->pData, entryInfo.pakFileNum, "PK2");
	return TFileName(buffer, CASE_KEEP);
}





TFileReadStream::TFileReadStream(TTimerManager* pTimer, bool dynamicAlloc)
{


	m_path[0] = 0;
	m_blockSize = DEFAULT_BLOCK_SIZE;
	m_fileSize = 0;
	m_fileBeginBlock = m_fileBlockOffset = 0;
	m_dataLoaded = false;
	m_callback = 0;
	m_availableBytes = 0;
	m_pTimer = pTimer;
	m_bOpen = false;

	m_ulCurrentFileOffset = 0;
	m_NewHandle = 0;
	m_Flags = 0;

	if (dynamicAlloc)
	{
		m_blockSize = LARGE_BLOCK_SIZE;
		m_Flags = DYNAMIC_BUFFER;
	}


	m_pDataBuf = new unsigned char[2 * m_blockSize + CACHE_LINE];
	m_pData = AlignBuffer(m_pDataBuf);


	m_Index = 1;
	m_pHalfBuffer[0] = m_pData;
	m_pHalfBuffer[1] = m_pData + m_blockSize;
	m_ulNextFileOffset = 0;
	m_availableNext = 0;



}





































TFileReadStream::TFileReadStream(const TFileName& fileName, int blockSize)
	: TFileRead(fileName)
{

	m_bOpen = false;
	m_path[0] = 0;
	if (blockSize <= 0)
		blockSize = DEFAULT_BLOCK_SIZE;
	m_blockSize = blockSize;
	m_fileSize = 0;
	m_fileBeginBlock = m_fileBlockOffset = 0;
	m_dataLoaded = false;
	m_callback = 0;
	m_availableBytes = 0;
	m_pTimer = 0;

	m_ulCurrentFileOffset = 0;
	m_NewHandle = 0;


	m_pDataBuf = new unsigned char[2 * m_blockSize + CACHE_LINE];
	m_pData = AlignBuffer(m_pDataBuf);


	m_Flags = 0;
	m_Index = 1;
	m_pHalfBuffer[0] = m_pData;
	m_pHalfBuffer[1] = m_pData + m_blockSize;

	m_ulNextFileOffset = 0;
	m_availableNext = 0;



}



TFileReadStream::~TFileReadStream()
{

	if (m_bOpen)
	{
		Close();
	}



	delete[] m_pDataBuf;




}



bool TFileReadStream::Open()
{
	m_availableBytes = 0;
	m_dataLoaded = false;



	if (!PakFileFind(name.GetFullFilePath(), m_pakEntryInfo))
		return false;

	TFileName pakFilename = MakePakFilename(m_pakEntryInfo);


	if (StdFileIO::Open(pakFilename, m_fileSize, m_NewHandle) != StdFileIO::SUCCESS)
		return false;

	m_fileSize = m_pakEntryInfo.size;




	if (!m_dataLoaded)
	{
		m_ulCurrentFileOffset = 0;

		m_fileBeginBlock = m_fileBlockOffset = 0;
	}

	m_bOpen = true;
	return true;

}



bool TFileReadStream::Open(const TFileName& tfnFileName, unsigned int)
{
	m_availableBytes = 0;
	m_dataLoaded = false;



	if (!PakFileFind(tfnFileName.GetFullFilePath(), m_pakEntryInfo))
		return false;

	TFileName pakFilename = MakePakFilename(m_pakEntryInfo);


	if (StdFileIO::Open(pakFilename, m_fileSize, m_NewHandle) != StdFileIO::SUCCESS)
		return false;

	m_fileSize = m_pakEntryInfo.size;







	if (!m_dataLoaded)
	{
		m_ulCurrentFileOffset = 0;

		m_fileBeginBlock = m_fileBlockOffset = 0;
	}

	m_bOpen = true;
	return true;

}



bool TFileReadStream::Close()
{

	if (m_Flags & READ_PENDING)
	{

		if (StdFileIO::IsBusy(m_NewHandle))
		{

			while (StdFileIO::IsBusy(m_NewHandle)) {}
		}

		m_Flags &= ~READ_PENDING;
	}


	bool returnValue = StdFileIO::Close(m_NewHandle) == StdFileIO::SUCCESS;
	m_NewHandle = 0;

	m_bOpen = false;

	return returnValue;
}



unsigned int TFileReadStream::Pos()
{
	return m_fileBeginBlock + m_fileBlockOffset;
}



unsigned int TFileReadStream::Eof()
{
	return m_fileSize == m_fileBeginBlock + m_fileBlockOffset;
}



unsigned int TFileReadStream::SeekStart(int offset)
{
	if (m_fileSize < offset)
		offset = m_fileSize;

	unsigned int newOffset = offset - m_fileBeginBlock;


	int forward = newOffset - m_fileBlockOffset;
	m_fileBlockOffset = newOffset;
	if (m_fileBlockOffset >= m_blockSize)
		m_availableBytes = 0;
	else if (m_dataLoaded)
	{

		m_availableBytes -= forward;
	}

	return 0;
}




unsigned int TFileReadStream::SeekCur(int offset)
{
	m_fileBlockOffset += offset;

	if (m_fileBlockOffset + m_fileBeginBlock > m_fileSize)
		m_fileBlockOffset = m_fileSize - m_fileBeginBlock;

	if (m_fileBlockOffset >= m_blockSize)
		m_availableBytes = 0;
	else if (m_dataLoaded)
		m_availableBytes -= offset;

	return Pos();
}








unsigned int TFileReadStream::SeekEnd(int) { return m_fileSize; }






unsigned int TFileReadStream::Length() { return m_fileSize; }






bool TFileReadStream::Read(void* pDst, unsigned int pMaxLen) // NONMATCHING: read loop pointer and length allocation differ
{
	if (!pDst)
	{

		return !pMaxLen;
	}











	if (pMaxLen < m_availableBytes)
	{
		MemCpy(pDst, m_pData + m_fileBlockOffset, pMaxLen);
		m_fileBlockOffset += pMaxLen;
		m_availableBytes -= pMaxLen;
		return true;
	}
	unsigned char* pWrite = static_cast<unsigned char*>(pDst);

	m_Flags |= READ_AHEAD;

	if (m_fileBlockOffset >= m_blockSize)
		LoadBlock();

	if (!m_dataLoaded)
		LoadBlock();



	unsigned int bytes = pMaxLen;
	while (bytes > 0)
	{
		if (Eof())
		{
			return false;
		}

		unsigned int readBytes = bytes;
		if (m_fileBlockOffset + bytes > m_blockSize)
			readBytes = m_blockSize - m_fileBlockOffset;

		MemCpy(pWrite, m_pData + m_fileBlockOffset, readBytes);
		m_availableBytes -= readBytes;
		bytes -= readBytes;
		pWrite += readBytes;
		m_fileBlockOffset += readBytes;

		if (m_fileBlockOffset == m_blockSize)
			LoadBlock();
	}


	gPS2CurrHeadPos = ps2PakFileLSN[m_pakEntryInfo.pakFileNum] + (Pos() >> SECTOR_SHIFT);


	return true;
}



bool TFileReadStream::LoadBlock()
{
	if (Eof())
		return false;

	if (m_callback)
		m_callback(m_fileBeginBlock, m_fileSize, this);



	int nSkipBlock = 0;
	if (m_dataLoaded)
	{
		while (m_fileBlockOffset - m_blockSize >= m_blockSize)
		{
			nSkipBlock++;
			m_fileBlockOffset -= m_blockSize;
			m_fileBeginBlock += m_blockSize;
		}
	}
	else
	{
		nSkipBlock = m_fileBlockOffset / m_blockSize;
		m_fileBlockOffset -= nSkipBlock * m_blockSize;
		m_fileBeginBlock += nSkipBlock * m_blockSize;
	}

	if (nSkipBlock)
	{

		m_ulCurrentFileOffset += nSkipBlock * m_blockSize;
	}


	if (m_dataLoaded)
	{
		m_fileBlockOffset -= m_blockSize;

		m_fileBeginBlock += m_blockSize;
	}

	unsigned int readBytes = m_blockSize;

	if (m_fileBeginBlock + readBytes > m_fileSize)
		readBytes = m_fileSize - m_fileBeginBlock;


	bool needSyncRead = true;

	if (m_Flags & READ_PENDING)
	{

		if (StdFileIO::IsBusy(m_NewHandle))
		{

			while (StdFileIO::IsBusy(m_NewHandle)) {}
		}


		m_Flags &= ~READ_PENDING;


		if (m_ulCurrentFileOffset == m_ulNextFileOffset && m_availableNext >= readBytes)
		{

			m_pData = m_pHalfBuffer[m_Index];
			m_Index ^= 1;


			m_ulCurrentFileOffset += m_availableNext;
			needSyncRead = false;
		}
	}








	if (needSyncRead)
	{

		if (m_Flags & DYNAMIC_BUFFER)
		{
			unsigned int largestUnusedBlockSize = g_Heap.GetUnusedSize();
			if (largestUnusedBlockSize < HEAP_THRESHOLD)
			{

				m_blockSize = DEFAULT_BLOCK_SIZE;


				delete[] m_pDataBuf;
				m_pDataBuf = new unsigned char[2 * m_blockSize + CACHE_LINE];
				m_pData = AlignBuffer(m_pDataBuf);


				m_Index = 1;
				m_pHalfBuffer[0] = m_pData;
				m_pHalfBuffer[1] = m_pData + m_blockSize;


				if (m_fileBlockOffset >= m_blockSize)
				{
					int nSkip = 0;
					if (m_dataLoaded)
					{
						while (m_fileBlockOffset - m_blockSize >= m_blockSize)
						{
							nSkip++;
							m_fileBlockOffset -= m_blockSize;
							m_fileBeginBlock += m_blockSize;
						}
					}
					else
					{
						nSkip = m_fileBlockOffset / m_blockSize;
						m_fileBlockOffset -= nSkip * m_blockSize;
						m_fileBeginBlock += nSkip * m_blockSize;
					}

					if (nSkip)
					{

						m_ulCurrentFileOffset += nSkip * m_blockSize;
					}


					if (m_dataLoaded)
					{
						m_fileBlockOffset -= m_blockSize;

						m_fileBeginBlock += m_blockSize;
					}

				}
				readBytes = m_blockSize;

				if (m_fileBeginBlock + readBytes > m_fileSize)
					readBytes = m_fileSize - m_fileBeginBlock;


				m_Flags &= ~DYNAMIC_BUFFER;
			}
		}






















		StdFileIO::ReadSync(m_NewHandle, m_ulCurrentFileOffset + m_pakEntryInfo.offset, readBytes, m_pData);




		m_ulCurrentFileOffset += readBytes;
	}




	m_Flags &= ~READ_PENDING;
	if (m_Flags & READ_AHEAD)
	{

		if (!(m_Flags & DYNAMIC_BUFFER) || g_Heap.GetUnusedSize() >= HEAP_THRESHOLD)
		{

			m_availableNext = m_blockSize;
			if (m_ulCurrentFileOffset + m_availableNext > m_fileSize)
				m_availableNext = m_fileSize - m_ulCurrentFileOffset;
			if (m_availableNext > 0)
			{



				StdFileIO::ReadAsync(m_NewHandle, m_ulCurrentFileOffset + m_pakEntryInfo.offset,
					m_availableNext, m_pHalfBuffer[m_Index]);


				m_ulNextFileOffset = m_ulCurrentFileOffset;
				m_Flags |= READ_PENDING;
			}
		}
	}



























	m_availableBytes = readBytes - m_fileBlockOffset;

	m_dataLoaded = true;
	return true;
}














void TFileReadStream::SetMultiStreamFileIOSystem(bool useMultiStreamFileIO) { s_UseMultiStreamFileIO = useMultiStreamFileIO; }
