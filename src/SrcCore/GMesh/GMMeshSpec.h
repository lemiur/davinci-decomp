#ifndef GMMESHSPEC_H
#define GMMESHSPEC_H
#include "StdFileName.h"
#include "StdIDString.h"
#include "StdArchive.h"
class TGMMeshSpec
{
public:
	TFileName m_file;
	char* m_pOverridePath;
	TIDString m_baseMeshName;
	bool m_useMapDir;
	signed char m_meshIndex;

	TGMMeshSpec() { m_useMapDir = false; m_pOverridePath = 0; m_meshIndex = 0; }
	void GetResourceLockName(TFileName& name) const;













	TGMMeshSpec(const TGMMeshSpec& copy)
	{
		m_file.Set(copy.m_file); m_pOverridePath = copy.m_pOverridePath; m_baseMeshName = copy.m_baseMeshName; m_useMapDir = copy.m_useMapDir; // QUIRK: 00343080 copies through m_useMapDir without m_meshIndex.
	}
};

// Writes the file name without its extension, then the path; the path is read from archive version 0x42015 on.
inline TArchive& operator<<(TArchive& aArchive, TGMMeshSpec& aMeshSpec)
{
	if (aArchive.IsReading())
	{
		TString fileName;
		aArchive << fileName;
		aMeshSpec.m_file.SetFile(fileName);

		if (aArchive.version >= 0x42015)
		{
			TString path;
			aArchive << path;
			aMeshSpec.m_file.SetPath(path);
		}
	}
	else
	{
		TString fileName(aMeshSpec.m_file.GetFile());
		aArchive << fileName;
		TString path(aMeshSpec.m_file.GetPath());
		aArchive << path;
	}

	return aArchive;
}
#endif
