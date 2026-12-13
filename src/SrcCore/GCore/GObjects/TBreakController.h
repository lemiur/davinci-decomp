#ifndef TBREAKCONTROLLER_H
#define TBREAKCONTROLLER_H
#include "BreakProperties.h"
#include "IObject.h"
class TScriptDef;

// The damage-driven break controller (0x14 bytes): the global TBreakController,
// distinct from ChunkSystem::TBreakController (0x78) in BreakProperties.h.  Both
// are recorded under the same unqualified name; only this one belongs to IMesh's
// m_aBreakController.
class TBreakController : public TControllerInterface<ChunkSystem::TBreakTrait::TType, ChunkSystem::TBreakTrait>
{
public:
	float m_fTriggerDamage; // +0x8
	IObject* m_pBreakDirectionSource; // +0xc
	int m_nDamageThreshold; // +0x10
	bool CanBreak() const;
	void Prop_Serialize(TScriptDef* pScriptDef);
	void SetTrait(unsigned int nType);
	~TBreakController();
	TBreakController();
};

#endif