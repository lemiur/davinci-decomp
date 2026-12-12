#ifndef STDMAPSEQUENCER_H
#define STDMAPSEQUENCER_H

#include "StdDynArray.h"
#include "StdIDString.h"
#include "StdString.h"

class TTextReader;
class TMapSequencer
{
public:
	struct TEntry
	{
		TString mapName;
		TString mapParams;
		TIDString description;
		TString objective;
		int spawnIndex;
		int meshIndex;
		bool standard;
		bool special;
		bool shell;
	};

	TArray<TEntry> dEntry;
	TMapSequencer(TTextReader* pData);
	~TMapSequencer();
	int GetIndexOfCurrentMap();
	bool SetCurrentMap(const TString& name, int spawnIndex);
	bool InShellMode();
	int IndexNext(bool debugNextmap);
	void GetShellMapName(TString& mapToFind);

protected:
	const char* Next();
	void UnNext();
	int curMapIdx;
	int scanIdx;
	bool done;
	bool hasMapName;
	TTextReader* pReader;
};

#endif
