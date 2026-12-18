// EMBoneName.cpp -- the bone-name table, sorted by name with per-name indices.

#include "StdDynArray.h"
#include "StdString.h"
#include "StdIDString.h"
#include "StdTextReader.h"
#include "StdFileName.h"
#include "GameAPIScene.h"

#include <algorithm>


#include "EMBoneName.h"




















char* TMBoneName::s_pErrorAnim;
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

void TMBoneName::Init(TTextReader* pText)
{
	TMBoneName* pDst = new TMBoneName;
	s_pSingleton = pDst;


	unsigned int n = 0;
	for (int i = 0, end = pText->nLines; i != end; i++)
		if ((int)pText->dLine[i].indexFirstString >= 0 && pText->dLine[i].indexStringCount != 0)
			n++;
	pDst->m_BoneNames.Reserve(n);
	pDst->m_BoneIndex.SetLength(n, 0);



	unsigned short boneIndex = 0;
	for (int i = 0, end = pText->nLines; i != end; i++)
	{
		if ((int)pText->dLine[i].indexFirstString >= 0 && pText->dLine[i].indexStringCount != 0)
		{
			char* textLine = pText->GetString(pText->dLine[i].indexFirstString);
			TIDString strLine(textLine);















			pDst->m_BoneNames.Add(TEntry(strLine, boneIndex));
			boneIndex++;
		}
	}
	std::sort(pDst->m_BoneNames.Begin(), pDst->m_BoneNames.End());

	// Equal names are ordered by bone index, and m_BoneIndex maps each bone to the first entry of its name.


	int iScan = 0;
	int nItem = pDst->m_BoneNames.Length();
	while (iScan < nItem)
	{
		int iNext = iScan + 1;
		while (iNext < nItem && pDst->m_BoneNames[iScan].key == pDst->m_BoneNames[iNext].key)
			iNext++;

		for (int i = iScan; i < iNext - 1; i++)
		{
			for (int j = i + 1; j < iNext; j++)
			{
				if (pDst->m_BoneNames[i].boneIndex > pDst->m_BoneNames[j].boneIndex)
				{
					TEntry temp = pDst->m_BoneNames[i];
					pDst->m_BoneNames[i] = pDst->m_BoneNames[j];
					pDst->m_BoneNames[j] = temp;
				}
			}
		}
		for (int i = iScan; i < iNext; i++)
		{
			pDst->m_BoneIndex[pDst->m_BoneNames[i].boneIndex] = iScan;
		}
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
