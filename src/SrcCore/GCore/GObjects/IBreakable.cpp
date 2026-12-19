#include "IBreakable.h"
#include "InstanceManager.h"
#include "GO.h"
#include "GMMesh.h"
#include "IPickup.h"
#include "ICharacter.h"
#include "IScriptProjectile.h"
#include "ObjectLightingState.h"
#include "GameAPIScene.h"
#include "StdMathBound.h"
#include "Manager_Object.h"
#include "EGInterface.h"













IMPLEMENT_INSTANCE(IBreakable, "IStatic")
IBreakable::IBreakable()
	: m_pDestroyedMesh(0), m_destroyedStatic(0), m_customLighting(0), m_triggerWhenHit(0), m_damageThreshold(0.0f), m_damageFlags(0), m_useDestroyedMesh(true), m_dead(false), m_blockCharacters(true), m_explosionOnlyDamageAttacker(false)
{



	managerFlags |= 0x200;
	mesh.m_file.SetPath("");
}



bool IBreakable::Init() // NONMATCHING: retail reads box.m_vMax.x from the frame; ours keeps &box.m_vMax in s0 (shared with the box reset) and reloads -1e38
{
	if (!m_blockCharacters)
		m_physicsFlags = 64;

	if (!IStatic::Init())
		return false;

	m_customLighting = new TDynamicObjectLightingState(this);

	if (StrLen(m_destroyedMeshSpec.m_file.GetFilePath()))
	{
		m_pDestroyedMesh = new TGMAnimMesh;
		if (!m_pDestroyedMesh->Load(m_destroyedMeshSpec, false))
		{

			return false;
		}
	}




	TBoundBox box;
	m_pMesh->GetLocalBounds(m_pMesh->m_baseMesh, box);
	m_offsetToCenter = (box.m_vMax + box.m_vMin) * 0.5f;

	return true;
}



void IBreakable::Render(const TGRenderParams& params)
{
	if (m_pMesh == m_pDestroyedMesh)
	{
		m_pMesh->Update_Base(Mtx_GetWorld(), 0.0f, m_objectScale);
		if (TLightingDesc* lighting = m_customLighting->UpdateLightState(m_pMesh->m_boundSphere, params.elapsedSinceLastRender))
			m_pMesh->Light_FromDesc(lighting, params.elapsedSinceLastRender, false);
		TRGBA ambient = GetAmbient();
		Render_GetCustomAmbient(ambient, params);
		if (ambient.a > 0.0f)
			m_pMesh->Render_Base(params.flags, ambient, m_alphaFadeWhenCharIsNear, 1.0f);
	}
	else
	{
		IStatic::Render(params);
	}
}



void IBreakable::Prop_Serialize()
{
	IStatic::Prop_Serialize();
	__s_IBreakableScriptDef.Prop_AddFlt("Damage Threshold", m_damageThreshold, 0, 0.0f, 1.0e38f);
	__s_IBreakableScriptDef.Prop_AddMesh("Destroyed Mesh", "", m_destroyedMeshSpec, 0);
	__s_IBreakableScriptDef.Prop_AddInst("Destroyed Static", m_destroyedStatic, 0);
	__s_IBreakableScriptDef.Prop_AddBool("Block Characters?", m_blockCharacters, 0);
	__s_IBreakableScriptDef.Prop_AddInst("Trigger When Take Damage", m_triggerWhenHit, 0);
	__s_IBreakableScriptDef._fl_Prop_AddFlg_Begin("Damage Options", m_damageFlags, 0, __FILE__, __LINE__);
	__s_IBreakableScriptDef.Prop_AddFlgBit("Damaged Only By Player?", m_damageFlags, 0, BREAKABLE_ONLY_BY_PLAYER);
	__s_IBreakableScriptDef.Prop_AddFlgBit("Damaged Only By Melee Attacks?", m_damageFlags, 0, BREAKABLE_ONLY_BY_MELEE);
	__s_IBreakableScriptDef.Prop_AddFlgBit("Damaged Only By Projectile Attacks?", m_damageFlags, 0, BREAKABLE_ONLY_BY_PROJECTILES);
	__s_IBreakableScriptDef.Prop_AddFlgBit("Damaged Only By Large Projectile Attacks?", m_damageFlags, 0, BREAKABLE_ONLY_BY_LARGE_PROJECTILES);
	__s_IBreakableScriptDef.Prop_AddFlgBit("Damaged Only By Characters?", m_damageFlags, 0, BREAKABLE_ONLY_BY_CHARACTERS);
	__s_IBreakableScriptDef.Prop_AddFlg_End();



	__s_IBreakableScriptDef.Prop_AddBool("Explosion only damages attacker", m_explosionOnlyDamageAttacker, 0);
}



void IBreakable::Event_Die(TEventParams_Die& params)
{
	if (m_dead)
	{
		params.m_allowDeath = false;
		return;
	}

	if (m_pDestroyedMesh && m_useDestroyedMesh)
		m_keepCollisionAfterDeath = true;

	IStatic::Event_Die(params);

	IStandard->base.pIF->pRes->BeginStreamSegment(m_assignedToSegment);































	IStandard->base.pIF->pRes->EndStreamSegment();


	m_pRenderData->m_pBoundSphere = 0;

	TGMMesh::DeferredDelete(m_pMesh);

	m_pMesh = 0;
	m_dead = true;

	if (m_useDestroyedMesh)
	{
		if (m_destroyedStatic)
		{
			m_destroyedStatic->UnGhost();
			// The destroyed static takes the breakable's place.
		}
		else if (m_pDestroyedMesh)
		{
			m_pMesh = m_pDestroyedMesh;
			params.m_allowDeath = false;
			m_pRenderData->m_pBoundSphere = &m_pMesh->m_boundSphere;
			m_pMesh->Update_Base(Mtx_GetWorld(), 0.0f, m_objectScale);
		}
		else
		{
			params.m_allowDeath = true;
		}
	}
	else
	{
		params.m_allowDeath = true;
	}
}



void IBreakable::Event_TakeDamage(TEventParams_TakeDamage& params)
{
	bool ignore = false;
	IPickup* pPickup = rtti_cast<IPickup>(params.m_pAttacker);
	if (m_damageFlags & BREAKABLE_ONLY_BY_PLAYER)
	{
		IObject* p = TGO::GetPlayer();
		if (pPickup && pPickup->Owner() != p)
			ignore = true;
		else if (!pPickup && params.m_pAttacker != p)
			ignore = true;
	}

	if (m_damageFlags & BREAKABLE_ONLY_BY_CHARACTERS)
	{
		if (pPickup && !pPickup->Owner())
			ignore = true;
		else if (!rtti_cast<ICharacter>(params.m_pAttacker))
			ignore = true;
	}

	IScriptProjectile* pProjectile = rtti_cast<IScriptProjectile>(params.m_pAttacker);
	if ((m_damageFlags & BREAKABLE_ONLY_BY_MELEE) && pProjectile)
		ignore = true;
	else if ((m_damageFlags & BREAKABLE_ONLY_BY_PROJECTILES) && !pProjectile && (!pPickup || pPickup->m_moveMode != 1))
		ignore = true;

	if ((m_damageFlags & BREAKABLE_ONLY_BY_LARGE_PROJECTILES) && (!pProjectile || !pProjectile->m_data.largeProjectile))
		ignore = true;

	if (!EnablerEnabled())
		ignore = true;

	if (params.m_healthBefore->current - params.m_healthAfter->current < m_damageThreshold)
		ignore = true;
	else
	{
		if (params.m_healthAfter->current > 0.0f)
		{
			TVector pos = Mtx_GetPosition();
			m_breakController.PlayDamageSound(&pos);
		}
	}

	if (ignore)
	{
		*params.m_healthAfter = *params.m_healthBefore;
		params.m_bDestroyObject = false;
	}
	else
	{
		if (params.m_healthAfter->current < params.m_healthBefore->current)
			SendTrigger(m_triggerWhenHit, false);
	}
}
















void IBreakable::GetAsTarget(TGTargetProspect prospect, const IObject* triggerer, const TGTargeterTransform& transform) const
{
	IStatic::GetAsTarget(prospect, triggerer, transform);
	prospect.type = 1024;
}





void IBreakable::GetTargetInfo(TTargetAttackInfo& output, TTargetAttackType, const TMatrix4&) const
{
	output.m_offset = m_offsetToCenter;
}
