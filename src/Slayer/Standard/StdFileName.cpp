#include "StdFileName.h"
#include "StdString.h"
#include "StdArchive.h"
#include "stdMemory.h"
#include "StdCrcPathList.h"
// flags: -inline deferred,auto,level=8,bottomup
// Set(TString) delegates to Set(const char*) without expanding the path split.



static char fullPathName[288];
enum CompareFields { COMPARE_EXT = 1, COMPARE_FILE = 2, COMPARE_PATH = 4 };
static inline void LowerCase(char* text, CaseType useCase)
{
	if (useCase == DONT_MODIFYCASE)
		return;
	char c;
	while ((c = *text) != 0)
	{
		if (c >= 'A' && c <= 'Z')
			*text += 'a' - 'A';
		++text;
	}
}
static inline void CorrectSeparators(char* path)
{
	char c;
	while ((c = *path) != 0)
	{
		if (c == '/')
			*path = '\\';
		++path;
	}
}
static inline void CorrectPath(char* path, CaseType useCase)
{
	char c;
	if (useCase == DONT_MODIFYCASE) CorrectSeparators(path);
	else
	{
		for (char* scan = path; (c = *scan) != 0; ++scan)
		{
			if (c == '/') *scan = '\\';
			char letter = *scan;
			if (letter >= 'A' && letter <= 'Z') *scan = letter + ('a' - 'A');
		}
	}
}
static void AppendSeparator(char* path)
{
	int len = StrLen(path);
	if (len && path[len - 1] != '\\')
	{
		path[len] = '\\';
		path[len + 1] = 0;
	}
}
static void CopyExtension(char* dst, const char* src)
{
	StrNCpy(dst, src, 11);
	dst[11] = 0;
}
static inline char* GetFromPathList(short index)
{
	return IStandard->base.GetPathList()->GetString(index);
}















































TFileName::TFileName(const TString& path, CaseType eLowerCase)
	: useCase(eLowerCase)
{




	Set(path);
}
TFileName::TFileName(const char* path, CaseType eLowerCase)
	: useCase(eLowerCase)
{




	Set(path);
}





void TFileName::InitRoot(const TString& root, bool ignoreCase)
{



	char temp[256];
	StrCpy(temp, *root);

	if (ignoreCase)
		CorrectPath(temp, LOWERCASE);
	else
		CorrectPath(temp, DONT_MODIFYCASE);

	IStandard->base.SetRoot(temp);


}


























const char* TFileName::GetRoot() { return IStandard->base.GetRoot(); }









































































void TFileName::Set(const char* path)
{
	char workpath[288];
	StrCpy(workpath, path);

	CorrectPath(workpath, useCase);

	Clear();


	char* rightmostSeparator = StrRChr(workpath, CorrectSeparator());
	if (rightmostSeparator)
	{

		*rightmostSeparator = 0;



		SetFile(rightmostSeparator + 1);



		SetPath(workpath);
	}
	else
	{
		SetFile(workpath);
	}
}

void TFileName::SetPath(const char* path)
{

	char pathComponent[160];

	StrNCpy(pathComponent, path, sizeof(pathComponent) - 1);

	CorrectPath(pathComponent, useCase);


	int len = StrLen(pathComponent);
	if (len && pathComponent[len - 1] != '\\')
	{
		pathComponent[len] = '\\';
		pathComponent[len + 1] = 0;
	}


	char* drvTmp = StrChr(path, ':');
	if (drvTmp)
		bAbsolutePath = true;


	pathIndex = IStandard->base.GetPathList()->AddString(pathComponent);
}


void TFileName::SetFile(const char* file)
{



	char workpath[288];
	StrCpy(workpath, file);

	CorrectPath(workpath, useCase);



	StrChr(workpath, ':'); // QUIRK: drive check result unused.


	char* tmp = StrRChr(workpath, CorrectSeparator());
	if (tmp)
	{
		*tmp = 0;
		ChildPath(workpath);
		StrCpy(workpath, tmp + 1);
	}


	tmp = StrRChr(workpath, '.');
	if (tmp)
	{

		StrNCpy(extComponent, tmp, sizeof(extComponent));
		extComponent[sizeof(extComponent) - 1] = 0;

		*tmp = 0;
	}


	StrCpy(fileComponent, workpath);
}

void TFileName::SetFileOnly(const char* file)
{
	StrCpy(fileComponent, file);
	LowerCase(fileComponent, useCase);
}

void TFileName::SetExt(const char* ext)
{


	if (ext[0] == 0)
	{
		extComponent[0] = 0;
		return;
	}

	if (ext[0] == '.')
	{

		StrNCpy(extComponent, ext, sizeof(extComponent));
		extComponent[sizeof(extComponent) - 1] = 0;
	}
	else
	{

		extComponent[0] = '.';
		StrNCpy(extComponent + 1, ext, sizeof(extComponent) - 1);
		extComponent[sizeof(extComponent) - 1] = 0;
	}

	LowerCase(extComponent, useCase);
}
















void TFileName::Set(const TString& path)
{
	Set(*path);
}

void TFileName::SetPath(const TString& path)
{
	SetPath(*path);
}

void TFileName::SetFile(const TString& file)
{
	SetFile(*file);
}






void TFileName::SetExt(const TString& ext)
{
	SetExt(*ext);
}



void TFileName::Set(const TFileName& filename)
{
	SetPath(filename);
	SetFileOnly(filename);
	CopyExtension(extComponent, filename.extComponent);
}

void TFileName::SetPath(const TFileName& newPath)
{
	pathIndex = newPath.pathIndex;
	bAbsolutePath = newPath.bAbsolutePath;
}

void TFileName::SetFile(const TFileName& newFile)
{
	StrCpy(fileComponent, newFile.fileComponent);
	StrCpy(extComponent, newFile.extComponent);
}

void TFileName::SetFileOnly(const TFileName& newFile)
{
	StrCpy(fileComponent, newFile.fileComponent);
}

















char* TFileName::GetFullFilePath() const
{
	_GetFullFilePath_OptionalErrors(fullPathName, true);
	return fullPathName;
}






void TFileName::_GetFullFilePath_OptionalErrors(char* fullPathName, bool bLogErrors) const // NONMATCHING: empty root branch and separator check differ
{
	if (bAbsolutePath)
	{

		StrCpy(fullPathName, GetFromPathList(pathIndex));
		StrCat(fullPathName, fileComponent);
		StrCat(fullPathName, extComponent);
		return;
	}






	StrCpy(fullPathName, GetRoot());
	const char* tmp = GetFromPathList(pathIndex);

	int rootLength = StrLen(fullPathName);
	if (rootLength)
	{









		if (fullPathName[rootLength - 1] == '\\' && *tmp == '\\')
			fullPathName[rootLength - 1] = 0;
	}

















	StrCat(fullPathName, tmp);
	StrCat(fullPathName, fileComponent);
	StrCat(fullPathName, extComponent);

}


























































char TFileName::WrongSeparator() { return '/'; }




char TFileName::CorrectSeparator() { return '\\'; }


char* TFileName::ErrorPath() const
{
	_GetFullFilePath_OptionalErrors(fullPathName, false);
	return fullPathName;
}



char* TFileName::GetFilePath(AppendFileType appendExt) const
{

	if (!bAbsolutePath) // QUIRK: absolute paths leave the shared buffer unchanged.
	{
		StrCpy(fullPathName, GetFromPathList(pathIndex));
		StrCat(fullPathName, fileComponent);

		if (appendExt == KEEP_EXT)
			StrCat(fullPathName, extComponent);
	}
	return fullPathName;
}


const char* TFileName::GetFile(AppendFileType appendExt) const
{
	if (appendExt == REMOVE_EXT)
		return fileComponent;

	StrCpy(fullPathName, fileComponent);
	StrCat(fullPathName, extComponent);
	return fullPathName;
}

const char* TFileName::GetPath() const
{
	return GetFromPathList(pathIndex);
}

const char* TFileName::GetExt(bool addExtSeparator) const
{
	if (addExtSeparator == true || !extComponent[0])
		return extComponent;

	return extComponent + 1;
}




















int TFileName::GetExtLen(bool addExtSeparator) const
{
	int len = StrLen(extComponent);


	if (!addExtSeparator && len) --len;

	return len;
}

int TFileName::GetFileLen() const
{
	return StrLen(fileComponent);
}

int TFileName::GetPathLen() const
{
	return StrLen(GetPath());
}












bool TFileName::ParentPath()
{


	char pathComponent[160];
	StrCpy(pathComponent, GetPath());

	if (!*pathComponent) return false;

	int len = StrLen(pathComponent);
	if (len && pathComponent[len - 1] == CorrectSeparator()) pathComponent[len - 1] = 0;

	char* tmp = StrRChr(pathComponent, CorrectSeparator());
	if (tmp) tmp[1] = 0;
	else pathComponent[0] = 0;


	pathIndex = IStandard->base.GetPathList()->AddString(pathComponent);

	return true;
}

bool TFileName::ChildPath(const char* child)
{


	char pathComponent[160];
	if (*child == CorrectSeparator()) ++child;


	StrCpy(pathComponent, GetPath());

	AppendSeparator(pathComponent);

	StrCat(pathComponent, child);

	LowerCase(pathComponent, useCase);

	AppendSeparator(pathComponent);

	pathIndex = IStandard->base.GetPathList()->AddString(pathComponent);

	return true;
}

bool TFileName::ChildPath(const TString& child)
{
	return ChildPath(*child);
}






















void TFileName::FileAppend(const char* appendText)
{
	StrCat(fileComponent, appendText);
}






























bool TFileName::ComparePath(const TFileName& test) const
{
	return pathIndex == test.pathIndex;
}

bool TFileName::ComparePathFile(const TFileName& test) const
{
	return Compare(test, COMPARE_PATH | COMPARE_FILE | COMPARE_EXT);
}

bool TFileName::Compare(const TFileName& test, int with) const
{
	if ((with & COMPARE_PATH) && !ComparePath(test))
		return false;
	if ((with & COMPARE_FILE) && StrCmp(fileComponent, test.fileComponent))
		return false;
	if ((with & COMPARE_EXT) && StrCmp(GetExt(false), test.GetExt(false)))
		return false;
	return true;
}


















































































static inline char* GetArchiveFilePath(const TFileName& fileName)
{
	StrCpy(fullPathName, fileName.GetPath());
	StrCat(fullPathName, fileName.fileComponent);
	StrCat(fullPathName, fileName.extComponent);
	return fullPathName;
}




TArchive& operator<<(TArchive& archive, TFileName& fileName)
{
	archive.LabelBegin("TFileName");

	if (archive.IsReading())
	{
		char buffer[1024];
		int len;
		archive << len;
		if (!len)
		{
			fileName.Clear();
		}
		else
		{


			archive.Serialize(buffer, len);
			buffer[len] = 0;

			fileName.Clear();
			fileName.Set(buffer);
		}
	}
	else
	{

		char* tmp = GetArchiveFilePath(fileName);
		int len = StrLen(tmp);

		archive << len;
		if (len)
			archive.Serialize(tmp, len);
	}

	archive.LabelEnd();

	return archive;
}
