#include "BreakProperties.h"





















// UNWRITTEN: ChunkSystem::TBreakChunkTrait::~TBreakChunkTrait()
// {

// }

// UNWRITTEN: void ChunkSystem::TBreakChunkTrait::Prop_Serialize(TScriptDef* pScriptDef)
// {



// }

// UNWRITTEN: unsigned char ChunkSystem::TBreakChunkTrait::Init(IObject* pParent)
// {
//   unsigned char ret;
//   int i;









// }

// UNWRITTEN: void ChunkSystem::TBreakChunkTrait::Break(const TGDamage& damage)
// {
//   TChunkLightSet* lightSet;
//   int i;
//   TChunkMeshTemplate& meshTemplate;
//   int j;
//   int end;
//   TSpawningChunk chunk;











// }

// UNWRITTEN: void ChunkSystem::TBreakChunkTrait::CopyRelevantData(const TBreakChunkTrait& breakTrait)
// {
//   TChunkMeshTemplate extraTemplate;








// }











// UNWRITTEN: ChunkSystem::TBreakController::TBreakController()
// Needs enum initialization in TProperty.h (TControllerInterface).
// {

// }

ChunkSystem::TBreakController::~TBreakController()
{
	SetTrait((TBreakTrait::TType)-1); // the debug info records no TType enumerator for -1
}

// UNWRITTEN: void ChunkSystem::TBreakController::Prop_Serialize(TScriptDef* pScriptDef)
// {







// }

bool ChunkSystem::TBreakController::Init(IObject* pParent)
{
	m_damageSound.volume = 100.0f;
	m_bHasDamageSound = m_damageSound.Init(pParent->GetID());


	if (m_pData) return m_pData->Init(pParent);
	return false;

}

void ChunkSystem::TBreakController::PlayDamageSound(TVector* pPosition)
{
	if (m_bHasDamageSound)
	{
		if (!m_damageSound.IsPlaying())
		{
			m_damageSound.Play(1, 1, 100.0f, 1.0f, false, pPosition);
		}
	}
}

bool ChunkSystem::TBreakController::Break(const TGDamage& damage)
{
	TBreakTrait* trait = GetController();
	if (trait && !m_broken)
	{
		trait->Break(damage);
		m_broken = true;
		return true;
	}
	return false;
}

// UNWRITTEN: TGDamage ChunkSystem::TBreakController::CreateBreakDamage(IObject* parent, IObject* instigator) const
// {
//   TGDamage damage;






// }

// UNWRITTEN: void ChunkSystem::TBreakController::SetTrait(ChunkSystem::TBreakTrait::TType trait)
// {









// }

// UNWRITTEN: void ChunkSystem::TBreakController::CopyRelevantData(const TBreakController& controller)
// {








// }

// UNWRITTEN: void ChunkSystem::TBreakController::CopyRelevantData(TMeshProperties* pMeshProperties)
// {






// }
