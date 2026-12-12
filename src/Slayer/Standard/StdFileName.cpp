#include "StdFileName.h"
#include "StdString.h"
#include "StdArchive.h"
#include "stdMemory.h"
unsigned int StrLen(const char*);
void StrCpy(char*, const char*);
void StrNCpy(char*, const char*, unsigned int);
void StrCat(char*, const char*);
char* StrChr(const char*, int);
char* StrRChr(const char*, int);
static char fullPathName[288];
enum CompareFields { COMPARE_EXT = 1, COMPARE_FILE = 2, COMPARE_PATH = 4 };
static inline void LowerCase(char* text, CaseType useCase)
{
	if (useCase == CASE_KEEP)
		return;
	char c;
	while ((c = *text) != 0)
	{
		if (c >= 'A' && c <= 'Z')
			*text += 'a' - 'A';
		++text;
	}
}
static inline void CorrectPath(char* path, CaseType useCase)
{
	char c;
	if (useCase == CASE_KEEP)
	{
		while ((c = *path) != 0)
		{
			if (c == '/')
				*path = '\\';
			++path;
		}
	}
	else
	{
		while ((c = *path) != 0)
		{
			if (c == '/')
				*path = '\\';
			if (*path >= 'A' && *path <= 'Z')
				*path += 'a' - 'A';
			++path;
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
	StrCpy(temp, root.pData);

	if (ignoreCase)
		CorrectPath(temp, CASE_LOWER);
	else
		CorrectPath(temp, CASE_KEEP);

	IStandard->base.SetRoot(temp);


}


























char* TFileName::GetRoot() { return IStandard->base.GetRoot(); }









































































void TFileName::Set(const char* path) // NONMATCHING: SetPath inlining and separator conversion differ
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

void TFileName::SetPath(const char* path) // NONMATCHING: path normalization loop and AddString call differ
{

	char pathComponent[160];

	StrNCpy(pathComponent, path, sizeof(pathComponent) - 1);

	CorrectPath(pathComponent, useCase);


	int len = StrLen(pathComponent);
	if (len && pathComponent[len - 1] != CorrectSeparator())
	{
		pathComponent[len] = CorrectSeparator();
		pathComponent[len + 1] = 0;
	}


	char* drvTmp = StrChr(path, ':');
	if (drvTmp)
		bAbsolutePath = true;


	pathIndex = IStandard->base.GetPathList()->AddString(pathComponent);
}


void TFileName::SetFile(const char* file) // NONMATCHING: ChildPath is not inlined into the path split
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
















void TFileName::Set(const TString& path) // NONMATCHING: Set and path helpers inline differently
{
	Set(path.pData);
}

void TFileName::SetPath(const TString& path) // NONMATCHING: inlined SetPath normalization differs
{
	SetPath(path.pData);
}

void TFileName::SetFile(const TString& file) // NONMATCHING: SetFile and ChildPath inline differently
{
	SetFile(file.pData);
}






void TFileName::SetExt(const TString& ext)
{
	SetExt(ext.pData);
}



void TFileName::Set(const TFileName& filename) // NONMATCHING: extension copy sequence differs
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






void TFileName::_GetFullFilePath_OptionalErrors(char* fullPathName, bool bLogErrors) const // NONMATCHING: needs canonical TIF_Standard error handling in StdMem_System.h
{
	if (bAbsolutePath)
	{

		StrCpy(fullPathName, GetPath());
		StrCat(fullPathName, fileComponent);
		StrCat(fullPathName, extComponent);
		return;
	}






	StrCpy(fullPathName, GetRoot());
	const char* tmp = GetPath();

	int rootLength = StrLen(fullPathName);
	if (rootLength)
	{









		if (fullPathName[rootLength - 1] == CorrectSeparator() && *tmp == CorrectSeparator())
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



char* TFileName::GetFilePath(AppendFileType appendExt) const // NONMATCHING: path buffer assembly and extension branch differ
{

	if (!bAbsolutePath) // QUIRK: absolute paths leave the shared buffer unchanged.
	{
		StrCpy(fullPathName, GetPath());
		StrCat(fullPathName, fileComponent);

		if (appendExt == APPEND_EXT)
			StrCat(fullPathName, extComponent);
	}
	return fullPathName;
}


const char* TFileName::GetFile(AppendFileType appendExt) const
{
	if (appendExt == FILE_ONLY)
		return fileComponent;

	StrCpy(fullPathName, fileComponent);
	StrCat(fullPathName, extComponent);
	return fullPathName;
}

char* TFileName::GetPath() const
{
	return IStandard->base.GetPathList()->GetString(pathIndex);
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
	return ChildPath(child.pData);
}






















void TFileName::FileAppend(const char* appendText)
{
	StrCat(fileComponent, appendText);
}






























bool TFileName::ComparePath(const TFileName& test) const
{
	return pathIndex == test.pathIndex;
}

bool TFileName::ComparePathFile(const TFileName& test) const // NONMATCHING: GetPath call and string comparison differ
{
	return ComparePath(test) && !StrCmp(fileComponent, test.fileComponent) && !StrCmp(GetExt(false), test.GetExt(false));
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





























































































TArchive& operator<<(TArchive& archive, TFileName& fileName) // NONMATCHING: archive path serialization and inlined setters differ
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

		char* tmp = fileName.GetFilePath();
		int len = StrLen(tmp);

		archive << len;
		if (len)
			archive.Serialize(tmp, len);
	}

	archive.LabelEnd();

	return archive;
}
