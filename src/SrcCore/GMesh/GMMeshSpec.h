#ifndef GMMESHSPEC_H
#define GMMESHSPEC_H
#include "StdFileName.h"
#include "StdIDString.h"

class TGMMeshSpec
{
public:
	TFileName m_file;
	char* m_pOverridePath;
	TIDString m_baseMeshName;
	bool m_useMapDir;
	signed char m_meshIndex;

	TGMMeshSpec();
	void GetResourceLockName(TFileName& name) const;













	TGMMeshSpec(const TGMMeshSpec& copy)
	{
		m_file.Set(copy.m_file); m_pOverridePath = copy.m_pOverridePath; m_baseMeshName = copy.m_baseMeshName; m_useMapDir = copy.m_useMapDir; // QUIRK: 00343080 copies through m_useMapDir without m_meshIndex.
	}
};
#endif
