#ifndef SEQUENCEUSAGETRACKER_H
#define SEQUENCEUSAGETRACKER_H

#include "StdHashString.h"

class ICharacter;
class TFileName;

class TSequenceUsageTracker
{
public:
	TSequenceUsageTracker();
	~TSequenceUsageTracker();
	void Mesh_Begin(const ICharacter* pCharacter);
	void Mesh_InsertSequence(const char* pName);
	void Mesh_RequireCombatAnims();
	void Mesh_End();
	void GetDataForScript(TArray<THashString<unsigned int, 53>*>& dData, const char* pScriptName, bool& requiresCombat);
	THashString<unsigned int, 53>* GetDataForMesh(const TFileName& filename);
	void GetAllScripts(TArray<const char*>& dScripts) const;

private:
	class TSequenceUsageForMesh
	{
	public:
		char m_filename[128];
		char m_scriptName[64];
		int m_count;
		bool m_requiresCombat;
		THashString<unsigned int, 53> m_hUsed;
	};

	TSequenceUsageForMesh* m_pCurrent;
	THashString<TSequenceUsageForMesh*, 17> m_hMesh;
};

#endif
