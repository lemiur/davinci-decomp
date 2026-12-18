#ifndef EMBONENAME_H
#define EMBONENAME_H

// TMBoneName: the bone-name table (EMBoneName.cpp); SceneMeshModel.cpp sets s_pErrorAnim while binding.
#include "StdDynArray.h"
#include "StdIDString.h"

class TTextReader;
class TEResInterface;

class TMBoneName
{
public:
	struct TEntry
	{
		TIDString key;
		unsigned short boneIndex;
		TEntry(const TIDString& _key, unsigned short _boneIndex = 0) : key(_key), boneIndex(_boneIndex) {}
		bool operator<(const TEntry& other) const { return key.m_CRC < other.key.m_CRC; }
	};
	TArray<TEntry> m_BoneNames;
	TArray<unsigned short> m_BoneIndex;
	static TMBoneName* s_pSingleton;
	static char* s_pErrorAnim; // the animation being bound, for error messages
	static int GetMaxBone();
	static unsigned short GetIndex(const TIDString& name);
	static unsigned char IsNameInList(const TIDString& name);
	static TIDString& GetName(unsigned short index);
	static void Term();
	static void Init(TTextReader* pText);
	static void Init(TEResInterface* pRes);
};

#endif
