#ifndef STDGLOBALIDSTRINGTABLE_H
#define STDGLOBALIDSTRINGTABLE_H

#include "StdGlobalLocalizedText.hpp"
#include "StdIDString.h"
#include "StdDynArray.h"

class TStringTable
{
public:
	virtual int LoadLanguageTable(const char* pszFile, int tableID) = 0;
	virtual localization::TText GetLocalText(const TIDString& key, int tableID) const = 0;
	virtual int LoadNameTable(const char* pszFile, int tableID) = 0;
	virtual const char* GetName(const TIDString& key, int tableID) const = 0;
	virtual void GetNameIDList(TArray<TIDString>& dst, int tableID) const = 0;

	static void Init();
};

// Declarations until the shared algorithm header is available.
namespace std
{
	template<class Iterator> void sort(Iterator first, Iterator last);
	template<class Iterator, class T> Iterator lower_bound(Iterator first, Iterator last, const T& value);
}

#endif
