#include "StdMapSequencer.h"
#include "StdTextReader.h"
static inline bool EqualsI(const char* a, const char* b) { return !StrICmp(a, b); }
static inline bool IsNewItem(const char* pBuffer)
{
	return !StrICmp(pBuffer, "Exec") || !StrICmp(pBuffer, "Special") || !StrICmp(pBuffer, "Shell");
}

inline const char* TMapSequencer::Next()
{
	const char* pBuffer = pReader->GetString(scanIdx++);
	const unsigned int nStrings = pReader->nStrings;
	done = scanIdx == nStrings;
	return pBuffer;
}
inline void TMapSequencer::UnNext()
{
	--scanIdx;
}






TMapSequencer::TMapSequencer(TTextReader* pData) // NONMATCHING: missing line 80 for the temporary entry destructor at +0x418
{
	curMapIdx = -1;
	scanIdx = 0;
	done = false;
	pReader = pData;
	hasMapName = false;


	TArray<TEntry> reserveList;
	reserveList.Reserve(100);

	do
	{
		const char* pBuffer = Next();
		if (IsNewItem(pBuffer))
		{


			TEntry entry;
			entry.special = entry.shell = entry.standard = false;

			if (!StrICmp(pBuffer, "Special"))
				entry.special = true;
			else if (!StrICmp(pBuffer, "Shell"))
				entry.shell = true;
			else
				entry.standard = true;

			pBuffer = Next();
			entry.spawnIndex = TString(pBuffer).ToInt();

			pBuffer = Next();
			entry.meshIndex = TString(pBuffer).ToInt();

			if (done)
				break;

			entry.description = TIDString(Next());

			entry.objective = TString("%s", Next());

			entry.mapName = TString("%s", Next());

			if (!done)
			{
				pBuffer = Next();
				if (IsNewItem(pBuffer))
					UnNext();
				else
					entry.mapParams = TString("%s", pBuffer);
			}
			reserveList.Add(entry);

		}

	} while (!done);



	dEntry.Reserve(reserveList.Length());
	dEntry.Add(reserveList);
	reserveList.Reset();
}
TMapSequencer::~TMapSequencer()
{
}



int TMapSequencer::GetIndexOfCurrentMap() { return curMapIdx; }
































bool TMapSequencer::SetCurrentMap(const TString& name, int spawnIndex)
{
	curMapIdx = -1;
	hasMapName = name.Length() != 0;

	for (int i = 0; i < dEntry.Length(); ++i)
	{
		TEntry& entry = dEntry[i];
		if (spawnIndex != -1 && entry.spawnIndex != spawnIndex)
			continue;

		if (EqualsI(*entry.mapName, *name))
		{
			curMapIdx = i;
			return true;
		}
	}
	return false;
}







bool TMapSequencer::InShellMode()
{
	if (!dEntry.Length())
		return true;
	if (curMapIdx != -1 && dEntry[curMapIdx].shell)
		return true;
	if (!hasMapName)
		return true;
	return false;
}
int TMapSequencer::IndexNext(bool debugNextmap)
{
	for (int iScan = curMapIdx + 1; iScan < dEntry.Length(); ++iScan)
	{
		if (dEntry[iScan].standard || (dEntry[iScan].special && debugNextmap))
			return iScan;
	}
	return -1;
}














void TMapSequencer::GetShellMapName(TString& mapToFind)
{
	for (int i = 0; i < dEntry.Length(); ++i)
		if (dEntry[i].shell)
		{
			mapToFind.Set(*dEntry[i].mapName);
			return;
		}

	mapToFind.Set(*TString(""));
}
