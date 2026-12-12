#ifndef SHELLINCLUDE_H
#define SHELLINCLUDE_H

#include "TModulatorTable.h" // StrCpy, StrLen

class TRectangle;
class TFileName;
template<class T> class TArray;

class TGameManager
{
public:



































	// TGameManager::~TGameManager
	virtual ~TGameManager() {}
	virtual bool Load(bool firstTime, bool firstTimeLoad) = 0;
	virtual bool Unload(bool done) = 0;
	virtual bool Activate(bool pActive) = 0;
	virtual bool Pause(bool pEnterMode) = 0;
	virtual bool Frame() = 0;
	virtual bool ReportBug(const char* pMessage) = 0;
	// TGameManager::RemoteKey
	virtual void RemoteKey(char) {}
	virtual bool Fullscreen() = 0;
	virtual float GetElapsed() = 0;
	virtual TString GetParameterList() = 0;
	virtual TArray<TString>& GetCurrentParameterList() = 0;
	virtual bool MapSet(const TFileName& name) = 0;

	bool m_batchWarnings;
	int m_argc;
	char** m_argv;
};

extern TGameManager* gGameManager;

class TParameterList
{
public:
	char buffer[4096];
	char* dParam[192];
	int nParam;
	int offset;


	// Set
	void Set(const TString& params)
	{
		Set(params.pData);
	}

	// Set
	void Set(const char* params)
	{
		// TCrashDataContext saved;
		// if (IStandard->base.pIF)
		// {
		// 	saved = IStandard->base.pIF->PushCrashDataContext(TCrashDataContext(TCrashArea(5), 0, "TParamaterList::Set()"));
		// 	IStandard->base.pIF->SetCrashInfo(TCrashArea(5), "TParamaterList::Set()", StrLen(params));
		// }
		offset = 0;
		nParam = 0;
		const char* p = params;
		while (p && *p)
		{
			char param[256];
			char* dst = param;
			while (*p && *p != ' ')
				*dst++ = *p++;
			*dst = 0;
			AddParam(param);
			if (*p)
				++p;
		}
		// if (IStandard->base.pIF)
		// 	IStandard->base.pIF->PopCrashDataContext(saved);
	}
	// Set
	void Set(int argc, char** argv)
	{
		// static char crashInfo[256];
		// sprintf(crashInfo, "TParameterList::Set (argc=%d)", argc);
		// TCrashDataContext saved;
		// if (IStandard->base.pIF)
		// 	saved = IStandard->base.pIF->PushCrashDataContext(TCrashDataContext(TCrashArea(5), 0, crashInfo));
		nParam = offset = 0;
		for (int i = 0; i < argc; ++i)
		{
			if (offset >= 3500)
			{
				buffer[1800] = 0;
				// Abort(TString("Parameter list getting too long!  Values so far: %s", buffer));
			}
			char* dst = buffer + offset;
			StrCpy(dst, argv[i]);
			dParam[nParam++] = dst;
			offset += StrLen(dst) + 1;
		}
		// if (IStandard->base.pIF)
		// 	IStandard->base.pIF->PopCrashDataContext(saved);
	}








	// TParameterList::AddParam -- Append a null-terminated argument and record its address.
	void AddParam(const char* pParam) // NONMATCHING: dParam base load follows the nParam increment instead of preceding it
	{

		char* pDst = buffer + offset;
		offset += StrLen(pParam) + 1;

		dParam[nParam++] = pDst;
		StrCpy(pDst, pParam);
	}
};

#endif
