#ifndef IBREAKABLE_H
#define IBREAKABLE_H
#include "IStatic.h"
#include "GCharTargetFinder.h"

// The damage options, as flag bits of IBreakable::m_damageFlags. The names are the editor's.
enum
{
	BREAKABLE_ONLY_BY_PLAYER = 0x1,
	BREAKABLE_ONLY_BY_MELEE = 0x2,
	BREAKABLE_ONLY_BY_PROJECTILES = 0x4,
	BREAKABLE_ONLY_BY_LARGE_PROJECTILES = 0x8,
	BREAKABLE_ONLY_BY_CHARACTERS = 0x10
};

// IBreakable -- A static mesh that damage breaks: it dies once a hit is big enough, then shows its destroyed mesh or static.
class IBreakable : public IStatic
{
public:
	ENTITY_RTTI(IBreakable, IStatic)

	IBreakable();
	virtual void Prop_Serialize();
	virtual TScriptDef* GetScriptDef();
	virtual unsigned int GetScriptSize();
	virtual const char* GetScriptName() const;
	virtual bool Init();
	virtual bool SlayEd_CanBeManaged() { return false; }
	virtual void Render(const TGRenderParams& params);
	virtual void Event_TakeDamage(TEventParams_TakeDamage& params);
	virtual void Event_Die(TEventParams_Die& params);
	virtual void GetTargetInfo(TTargetAttackInfo& output, TTargetAttackType, const TMatrix4&) const;
	// Takes the prospect by value: a new virtual, not IMesh's override, and the type it sets is lost.
	virtual void GetAsTarget(TGTargetProspect prospect, const IObject* triggerer, const TGTargeterTransform& transform) const;

	TVector m_offsetToCenter; // +0x3f0
	TGMAnimMesh* m_pDestroyedMesh; // +0x400
	IObject* m_destroyedStatic; // +0x404
	TObjectLightingState* m_customLighting; // +0x408
	IObject* m_triggerWhenHit; // +0x40c
	TGMMeshSpec m_destroyedMeshSpec; // +0x410
	float m_damageThreshold; // +0x470
	unsigned int m_damageFlags; // +0x474
	bool m_useDestroyedMesh; // +0x478
	bool m_dead; // +0x479
	bool m_blockCharacters; // +0x47a
	bool m_explosionOnlyDamageAttacker; // +0x47b
};

#endif // IBREAKABLE_H
