#include "StdGlobalProfile.h"

inline TImpProfile::TTimer* TImpProfile::Find(const char* pName, bool create)
{
	for (int i = 0; i < dTimer.Length(); ++i)
		if (dTimer[i].pData == pName)
			return &dTimer[i];

	if (!create)
		IStandard->base.pAbort(TString("Couldn't find timer '%s'", pName).GetBufPtr());

	TTimer timer;
	timer.pData = pName;
	timer.enabled = true;
	timer.isTiming = false;
	timer.count = 0;
	timer.cycles = 0;
	timer.disableCount = 0;
	MemSet(timer._case, 0, sizeof(timer._case));
	return &dTimer[dTimer.Add(timer)];
}





















void TImpProfile::Enable(const char* pName)
{
	TTimer* pTimer = Find(pName, true);
	pTimer->enabled = true;
}

void TImpProfile::Disable(const char* pName)
{
	TTimer* pTimer = Find(pName, true);
	pTimer->enabled = false;
	++pTimer->disableCount;
}

void TImpProfile::Case(const char* pName, int x)
{

	TTimer* pTimer = Find(pName, true);
	if (pTimer->enabled)
	{
		++pTimer->_case[x];
	}
}

























void TImpProfile::Begin(const char*) { }































void TImpProfile::End(const char*, int) { }

void TImpProfile::Summary(const char* pName)
{
	TTimer* pTimer = Find(pName, false);

	if (pTimer->count)
	{
		IStandard->base.pLog(TString("\t%6d [%7d avg_cyc] [%4d disabled/enabled] : %s", pTimer->count, pTimer->cycles / pTimer->count, pTimer->disableCount, pTimer->pData).GetBufPtr());
		for (int i = 0; i < CASE_COUNT; ++i)
		{
			if (pTimer->_case[i])
				IStandard->base.pLog(TString("\t\t[case %d] %d count", i, pTimer->_case[i]).GetBufPtr());
		}
	}
}

void TImpProfile::Close()
{
	if (dTimer.Length() != 0)
	{
		IStandard->base.pLog(TString("==> Logging all timers").GetBufPtr());


		for (int i = 0; i < dTimer.Length() - 1; ++i)
			for (int j = i + 1; j < dTimer.Length(); ++j)
			{
				if (StrCmp(dTimer[i].pData, dTimer[j].pData) > 0)
				{
					TTimer tmp = dTimer[i];
					dTimer[i] = dTimer[j];
					dTimer[j] = tmp;
				}
			}

		for (int i = 0; i < dTimer.Length(); ++i)
			Summary(dTimer[i].pData);
	}
}
































TDebugProfile* TDebugProfile::Init()
{
	return new TImpProfile;
}
