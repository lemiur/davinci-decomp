#include "SequenceUsageTracker.h"
#include "StdFileName.h"
#include "StdString.h"

#include "ICharacter.h"
// The hash specializations also supply the out-of-line copies used by Insert.
template class THashAllocator<unsigned int>;
template class THashAllocator<TSequenceUsageTracker::TSequenceUsageForMesh*>;
template class THashString<TSequenceUsageTracker::TSequenceUsageForMesh*, 17>;












TSequenceUsageTracker::TSequenceUsageTracker()
	: m_hMesh(false)
{
	m_pCurrent = 0;
}
TSequenceUsageTracker::~TSequenceUsageTracker()
{
	TArray<TSequenceUsageForMesh*> dData;
	m_hMesh.AccumulateData(dData);
	ClearAndDelete(dData);
}
void TSequenceUsageTracker::Mesh_Begin(const ICharacter* pCharacter) // NONMATCHING: inner hash construction and insertion helpers stay out of line
{
	char scriptName[64];
	StrCpy(scriptName, pCharacter->pBaseInformation->m_ScriptName);
	TOpCharArray::ToLower(scriptName);

	char filename[128];
	StrCpy(filename, "Chars\\");
	StrCat(filename, pCharacter->pBaseInformation->Get_MeshName(pCharacter->m_MeshIdentifier, false));

	m_pCurrent = m_hMesh.Find(filename);
	if (!m_pCurrent)
	{
		m_pCurrent = new TSequenceUsageForMesh;
		m_pCurrent->m_count = 0;
		StrCpy(m_pCurrent->m_scriptName, scriptName);
		StrCpy(m_pCurrent->m_filename, filename);
		m_pCurrent->m_requiresCombat = false;
		m_hMesh.Insert(m_pCurrent->m_filename, m_pCurrent);
	}


}
void TSequenceUsageTracker::Mesh_InsertSequence(const char* pName) // NONMATCHING: hash lookup helpers stay out of line
{
	unsigned int* pData;

	if (!m_pCurrent->m_hUsed.Find(pData, pName))
	{
		m_pCurrent->m_hUsed.Insert(pName, 1);
		++m_pCurrent->m_count;
	}
}
void TSequenceUsageTracker::Mesh_RequireCombatAnims()
{
	m_pCurrent->m_requiresCombat = true;
}



void TSequenceUsageTracker::Mesh_End() { m_pCurrent = 0; }

void TSequenceUsageTracker::GetDataForScript(TArray<THashString<unsigned int, 53>*>& dData, const char* pScriptName, bool& requiresCombat)
{
	requiresCombat = false;

	TArray<TSequenceUsageForMesh*> dAll;
	m_hMesh.AccumulateData(dAll);

	TString compare(pScriptName);
	compare.ToLower();
	for (int i = 0; i < dAll.Length(); ++i)
	{
		if (compare == dAll[i]->m_scriptName)
		{
			if (dAll[i]->m_requiresCombat)
				requiresCombat = true;

			dData.Add(&dAll[i]->m_hUsed);
		}
	}
}
THashString<unsigned int, 53>* TSequenceUsageTracker::GetDataForMesh(const TFileName& filename)
{
	TSequenceUsageForMesh* pMesh = m_hMesh.Find(filename.GetFilePath());
	if (!pMesh)
		return 0;

	return &pMesh->m_hUsed;
}
void TSequenceUsageTracker::GetAllScripts(TArray<const char*>& dScripts) const
{
	dScripts.Clear();

	TArray<TSequenceUsageForMesh*> dTemp;
	m_hMesh.AccumulateData(dTemp);
	for (int i = 0; i < dTemp.Length(); ++i)
	{
		bool alreadyIn = false;
		for (int j = 0; j < dScripts.Length(); ++j)
		{
			if (!StrICmp(dScripts[j], dTemp[i]->m_scriptName))
			{
				alreadyIn = true;
				break;
			}
		}
		if (!alreadyIn)
			dScripts.Add(dTemp[i]->m_scriptName);
	}
}
