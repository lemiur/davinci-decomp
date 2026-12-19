#ifndef STDFILENAME_H
#define STDFILENAME_H
#include "StdSimple.h"
class TString;

enum CaseType { DONT_MODIFYCASE, LOWERCASE };
enum AppendFileType { KEEP_EXT, REMOVE_EXT };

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
	const char* GetPath() const;
	const char* GetFile(AppendFileType appendExt = REMOVE_EXT) const;
	char* GetFilePath(AppendFileType appendExt = KEEP_EXT) const;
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
	static const char* GetRoot();
	static void InitRoot(const TString& root, bool ignoreCase);
	TFileName(const char* path, CaseType eLowerCase = LOWERCASE);
	TFileName(const TString& path, CaseType eLowerCase = LOWERCASE);









	void Clear()
	{
		bAbsolutePath = false;
		pathIndex = -1;
		fileComponent[0] = 0;
		extComponent[0] = 0;
	}






	TFileName(const TFileName& filename) : useCase(LOWERCASE)
	{
		Set(filename);
	}





	TFileName(CaseType eLowerCase = LOWERCASE)
		: useCase(eLowerCase)
	{
		Clear();
	}









	~TFileName()
	{
	}
};


#endif
