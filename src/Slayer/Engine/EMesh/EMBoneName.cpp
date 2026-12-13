// EMBoneName.cpp -- the bone-name table, sorted by name with per-name indices.

#include "StdDynArray.h"
#include "StdString.h"
#include "StdIDString.h"
#include "StdTextReader.h"
#include "StdFileName.h"
#include "GameAPIScene.h"

#include <algorithm>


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
	static int GetMaxBone();
	static unsigned short GetIndex(const TIDString& name);
	static unsigned char IsNameInList(const TIDString& name);
	static TIDString& GetName(unsigned short index);
	static void Term();
	static void Init(TTextReader* pText);
	static void Init(TEResInterface* pRes);
};

TMBoneName* TMBoneName::s_pSingleton;

TTextReaderParams L_Params()
{
	TTextReaderParams params("", "'\"", " \t", "#");
	params.bReturnSeparators = false;
	return params;
}

void TMBoneName::Init(TEResInterface* pRes)
{
	TString name("%s\\%s.txt", "GameInfo", "BoneName");

	TFileName filename(name);

	TTextReader* pText = pRes->TextFileLock(filename, 16, L_Params(), 0);


	if (!pText)
		return;

	Init(pText);

	pRes->Unlock(pText);
}

void TMBoneName::Init(TTextReader* pText) // NONMATCHING: needs int TTextReader::TTextLine::indexFirstString in StdTextReader.h
{
	TMBoneName* pDst = new TMBoneName;
	s_pSingleton = pDst;


	unsigned int n = 0;
	for (int i = 0; i < (int)pText->nLines; i++)
		if (pText->dLine[i].indexFirstString >= 0 && pText->dLine[i].indexStringCount != 0)
			n++;
	pDst->m_BoneNames.Reserve(n);
	pDst->m_BoneIndex.SetLength(n, 0);



	unsigned short boneIndex = 0;
	for (int i = 0; i < (int)pText->nLines; i++)
	{
		if (pText->dLine[i].indexFirstString >= 0 && pText->dLine[i].indexStringCount != 0)
		{
			TIDString strLine(pText->GetString(pText->dLine[i].indexFirstString));

			// The table keeps one entry per bone name, sorted by name. Equal
			// names are numbered in file order below; m_BoneIndex then maps a
			// bone's file index back to its entry.
			//
			// (The original left this span of lines free; the entry is added
			// on line 98.)
			//
			//
			//
			//
			//
			//
			//

			TEntry temp(strLine, boneIndex);
			pDst->m_BoneNames.Add(temp);
			boneIndex++;
		}
	}
	std::sort(pDst->m_BoneNames.Begin(), pDst->m_BoneNames.End());




	int nItem = pDst->m_BoneNames.Length();
	for (int iScan = 0; iScan < nItem; )
	{
		int iNext = iScan + 1;
		while (iNext < nItem && pDst->m_BoneNames[iNext].key == pDst->m_BoneNames[iScan].key)
			iNext++;
		for (int i = iScan; i < iNext - 1; i++)
			for (int j = i + 1; j < iNext; j++)
				if (pDst->m_BoneNames[j].boneIndex < pDst->m_BoneNames[i].boneIndex)
				{
					TEntry temp = pDst->m_BoneNames[i];
					pDst->m_BoneNames[i] = pDst->m_BoneNames[j];
					pDst->m_BoneNames[j] = temp;
				}
		for (int i = iScan; i < iNext; i++)
			pDst->m_BoneIndex[pDst->m_BoneNames[i].boneIndex] = (unsigned short)i;
		iScan = iNext;
	}











}

static bool FindBoneName(const TIDString& name) // invented: inlined lookup helper, name not recorded
{
	TMBoneName::TEntry key(name);
	TMBoneName::TEntry* end = TMBoneName::s_pSingleton->m_BoneNames.End();
	TMBoneName::TEntry* e = std::lower_bound(TMBoneName::s_pSingleton->m_BoneNames.Begin(), end, key);
	return e != end && !(key < *e);
}
void TMBoneName::Term()
{
	delete s_pSingleton;
	s_pSingleton = 0;
}


TIDString& TMBoneName::GetName(unsigned short index)
{



	return s_pSingleton->m_BoneNames[s_pSingleton->m_BoneIndex[index]].key;
}

unsigned char TMBoneName::IsNameInList(const TIDString& name)
{


	return FindBoneName(name);
}

unsigned short TMBoneName::GetIndex(const TIDString& name)
{
	TMBoneName& bn = *s_pSingleton;

	TEntry* e = std::lower_bound(bn.m_BoneNames.Begin(), bn.m_BoneNames.End(), TEntry(name));
	if (bn.m_BoneNames.End() == e || e->key != name)
		return 0xffff;


	int idx = e - bn.m_BoneNames.Begin();
	while (idx > 0 && bn.m_BoneNames[idx - 1].key == bn.m_BoneNames[idx].key)
		idx--;
	return bn.m_BoneNames[idx].boneIndex;

}


int TMBoneName::GetMaxBone()
{
	return s_pSingleton->m_BoneNames.Length();
}
