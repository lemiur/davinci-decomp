#ifndef STDGLOBALPROFILE_H
#define STDGLOBALPROFILE_H

class TDebugProfile
{
public:
	virtual void Enable(const char* pName) = 0;
	virtual void Disable(const char* pName) = 0;
	virtual void Case(const char* pName, int x) = 0;
	virtual void Begin(const char*) = 0;
	virtual void End(const char*, int) = 0;
	virtual void Summary(const char* pName) = 0;
	virtual void Close() = 0;
	static TDebugProfile* Init();
};

#include "StdSimple.h"
#include "StdString.h"
#include "StdDynArray.h"
#include "stdMemory.h"

class TImpProfile : public TDebugProfile
{
public:
	enum { CASE_COUNT = 16 };
	struct TTimer
	{
		const char* pData;
		bool enabled;
		bool isTiming;
		unsigned int count;
		unsigned int cycles;
		int saveTime;
		int disableCount;
		int _case[CASE_COUNT];
	};

	TTimer dummy;
	TArray<TTimer> dTimer;
	TTimer* pActive;

	TImpProfile() : pActive(&dummy) { dummy.pData = 0; }
	inline TTimer* Find(const char* pName, bool create);
	virtual void Enable(const char* pName);
	virtual void Disable(const char* pName);
	virtual void Case(const char* pName, int x);
	virtual void Begin(const char*);
	virtual void End(const char*, int);
	virtual void Summary(const char* pName);
	virtual void Close();
};


#endif
