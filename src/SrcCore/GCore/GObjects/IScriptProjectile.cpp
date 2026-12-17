#include "IScriptProjectile.h"
#include "ps2_vu0.h"
#include "StdDynArray.h"
#include "GO.h"
#include "ICharacter.h"
#include "IFXHandleManager.h"
#include "IFXGroup.h"
#include "Standard.h"

// Move value toward target by step (clamped); true when it moved.
// name reconstructed: the debug info records no symbol for this inline helper
static inline bool MoveTowards(float& value, float target, float step)
{
	bool moved = false;
	if (step != 0.0f && value != target)
	{
		if (value < target)
		{
			value += MAbs(step);
			if (value > target)
				value = target;
			moved = true;
		}
		else if (value > target)
		{
			value -= MAbs(step);
			if (value < target)
				value = target;
			moved = true;
		}
	}
	return moved;
}
#include "IMesh.h"
#include "GMMesh.h"
#include "EGlobalMeshRenderTypes.h"
#include "stdcollision.h"




































// unsigned char L_DynLightUpdate(TDynLightParams& params) // NONMATCHING: needs TDynLightParams in a shared header
// {
//   TProjectileLight* pLight;









// }


















// TProjectileLight* TProjectileLight::Spawn(IScriptProjectile* pProj, float lifetime, float range, TRGB color, float intensity, float fadeInTime, float fadeOutTime, float idleTime) // NONMATCHING: needs TGOLight::DynLight_Spawn in the light-system header
// TProjectileLight* TProjectileLight::Spawn(IScriptProjectile* pProj, float lifetime, float range, TRGB color, float intensity, float fadeInTime, float fadeOutTime, float idleTime) // NONMATCHING: needs TGOLight::DynLight_Spawn in the light header















// }




























// void TProjectileLight::Update(TDynLightParams& params) // NONMATCHING: needs TDynLightParams in a shared header
// void TProjectileLight::Update(TDynLightParams& params) // NONMATCHING: needs TDynLightParams in a shared header
//   float ratio;
//   unsigned char doUpdate;









































































// }


IMPLEMENT_OBJECT(IScriptProjectile, IEntity)





















// unsigned char TProjectileTemplateScript::PreCache() // NONMATCHING: needs TGMMesh::Precache in GMMesh.h and the TSound setters
// {
//   unsigned char bReturn;
//   TScriptProjectileCallBack* pCallBack;










































// }




































































































































































































































































































































// void TProjectileTemplateScript::XML_Serialize(TXMLPropertyFormatter& formatter) // NONMATCHING: needs XML_Attr<int>/<bool> in TXMLPropertyTextStream.h and XML_ElementList in TXMLPropertyFormatter.h
// {

























































































































































// }










































































































































// IObject* TProjectileTemplateScript::Spawn(IObject* pobjOrigin, const TProjectileInfo& origin, IObject* pobjTarget, const TProjectileInfo& target, int lFXType, IObject* pobjOwner, IProjectileFX* pExplosion) // NONMATCHING: needs TReactionTable::Cache in the reaction-table header
// {
//   IScriptProjectile* pProj;





// }
IScriptProjectile::IScriptProjectile() // NONMATCHING: needs TRGB::operator=(const TRGB&) in StdColor.h (retail calls it from the TRGB(1,1,1) assignments)
	: m_pAttackerSequence(0), m_data(), m_owner(0), m_victim(0), m_pReactionTable(0), m_length(0.0f), m_bImpacting(false), m_stickOffset(0.0f, 0.0f, 0.0f), m_stickID(0), m_bDeleteMe(false), m_pMesh(0), m_scaleTime(1.0f), m_originalPath(0.0f, 0.0f, 0.0f), m_pSourceAttachment(0), m_pushVector(0.0f, 0.0f, 0.0f), m_bProjectileIsControlled(false), m_pIdleLight(0), m_pImpactLight(0), m_pFXEvent(0), m_stripID(0), m_controlRandomNoiseSpacingTrack(0.0f), m_controlRandomNoiseDurationTrack(0.0f), m_controlRandomNoise(0.0f, 0.0f, 0.0f), m_pScriptProjectileCallBack(0), m_applyFixedDirectionVelocity(0.0f, 0.0f, 0.0f)
{
























	m_lastVelocity.Set(0.0f, 0.0f, 0.0f);

	m_ownerclassid = TTypeInfoPrim();
	m_bIsInWater = false;
	m_timerGroup = 8;

	managerFlags |= 0x8;
	managerFlags |= 0x40;
	managerFlags |= 0x1;

	managerFlags |= 0x100;

	Sleep_Allow(false);
}

// IScriptProjectile::~IScriptProjectile() // NONMATCHING: needs TReactionTable::Uncache in the reaction-table header
// {













// }








void IScriptProjectile::Event_Delete()
{
	if (m_pMesh)
	{
		if (!m_pMesh->m_disabled)
			TGO::Object_Destroy(m_pMesh, 0, TGDamage(), false);
		m_pMesh = 0;
	}

	if (m_pIdleLight)
	{
		m_pIdleLight->FadeOut();
	}

	if (m_pScriptProjectileCallBack)

		m_pScriptProjectileCallBack->Event_Delete();


	if (m_pFXEvent)

		IFXHandleManager::ReleaseHandle(m_pFXEvent, false);


	if (m_stripID)
	{
		if (IObject* pObj = TGO::GetObject(m_stripID))
		{
			pObj->UnTrigger();
			TGO::Object_Delete(pObj);
		}
	}

	IObject::Event_Delete();
}


void IScriptProjectile::Event_TakeDamage(TEventParams_TakeDamage& params)
{
	if (m_data.m_DontTakeDamage)
	{
		*params.m_healthAfter = *params.m_healthBefore;
		params.m_bDestroyObject = false;
	}



}


void IScriptProjectile::RampDamage(float& damage, IObject* pobjTarget) // NONMATCHING: register colour (finalRadius f21/dy f20 in retail, swapped here) and the delta.y access shared through a register (107/138 words, same size)
{
	if (m_data.type == 1)
		return;

	if (!pobjTarget)
		return;

	if (m_data.minRampDamagePercent >= 1.0f)
		return;

	float finalRadius = m_bImpacting ? m_data.impactFinalRadius : m_data.finalRadius;

	TVector v = pobjTarget->m_matrix.rl;

	ICharacter* pChar = rtti_cast<ICharacter>(pobjTarget);

	if (pChar && pChar->GetPrimaryBound())
		v.y += pChar->GetPrimaryBoundHeight() * 0.5f;

	TVector delta = v - m_matrix.rl;
	float dy = MAbs(delta.y);
	float rad;
	if (pChar->GetPrimaryBound()) // QUIRK: original calls through pChar without its null test here
		rad = pChar->GetPrimaryBoundRadius();
	else rad = 12.0f; delta.y = 0.0f; dy = MMin(dy, delta.Length() - rad); // RULE-EXCEPTION: R35, one recorded row covers the else, the zeroing and the clamp

	if (dy < 0.0f)
		dy = 0.0f;

	if (pChar && pChar->GetPrimaryBound() && dy < pChar->GetPrimaryBoundRadius())
		return;

	float percent = 1.0f - dy / finalRadius;

	if (percent > 0.95f)
		return;

	if (percent < 0.0f)
		return;

	float minDamage = damage * m_data.minRampDamagePercent;

	float deltaDamage = damage - minDamage;

	damage = minDamage + deltaDamage * percent;
}


unsigned char IScriptProjectile::DeleteIfCinematicStarts()
{
	return m_data.lifeTicks != 0.0f;

}

// unsigned char IScriptProjectile::Init() // NONMATCHING: needs TReactionTable::Cache/InitAfterLoad in the reaction-table header; ctor/dtor still UNWRITTEN (m_data default block not yet reconstructed)
// {












// }











// UNWRITTEN: void IScriptProjectile::TickProjectileControl(float deltaTime)
// {
//   TVector modifyVelocity;
//   float inputLevel;
//   TVector targetVelocity;
//   TVector deltaVelocity;
//   float maxDeltaAccel;
//   float maxDeltaDecel;
//   float length;
//   TVector parallel;
//   TVector perpindicular;
//   float perpindicularLength;
//   float dotP;
//   TVector delta;
//   float deltaLength;
//   float accel;
//   float newDotP;








































































































// }










































































// UNWRITTEN: void IScriptProjectile::Tick(const TGTickParams& params)
// {
//   float deltaTime;
//   float ticks;
//   TMatrix4 m;
//   IObject* pObject;
//   TMatrix4 m;
//   IObject* pVictim;
//   ICharacter* pCharVictim;
//   float percentAccel;
//   TVector deltaToTarget;
//   TVector useDelta;
//   TVector delta;
//   IObject* pObj;
//   TMatrix4 m;

































































































































































// }

void IScriptProjectile::HandleHover(float deltaTime) // NONMATCHING: inlined TCollision/arg scheduling differs (98/115 words)
{
	if (m_data.hoverHeight < 0.0f) return;
	
	
	
	TCollision coll; float dy, maxVelY, targetVel, deltaVel; TVector velocity;
	if (!TGO::TestCollision_LineTrace(coll, m_matrix.rl + TVector(0.0f, 50.0f, 0.0f), m_matrix.rl - TVector(0.0f, 10000, 0.0f), 0.0f, 5, 0, 0, 0, 0, true)) return;
	
	dy = coll.point.y + m_data.hoverHeight - m_matrix.rl.y;
	
	if (m_data.hoverAccelScale <= 0.0f)
	{
		
		m_data.hoverAccelScale = 1.0f;
	}
	
	maxVelY = dy / deltaTime;
	
	targetVel = dy * m_data.hoverAccelScale;
	
	deltaVel = targetVel - m_velocity.y;
	
	velocity = m_velocity;
	velocity.y += deltaTime * deltaVel * 50.0f;
	
	
	
	
	
	velocity.y = targetVel; if (maxVelY > 0.0f && velocity.y > maxVelY)
	{
		velocity.y = maxVelY;
	}
	
	
	if (maxVelY < 0.0f && velocity.y < maxVelY)
	{
		velocity.y = maxVelY;
	}
	
	SetVelocity(velocity);
	
}










void IScriptProjectile::HandleLife(float deltaTime) // NONMATCHING: temporary stack-slot order — retail puts the TVector temp at sp+32 and the TFXEvent temp at sp+48; here the TFXEvent takes sp+32 and the TVector sp+128 (58/66 words, lines ok)
{
	if (m_bImpacting)
	{
		if (m_data.impactLifeTicks >= 0.0f)
		{
			m_data.impactLifeTicks -= 60.0f * deltaTime;
			if (m_data.impactLifeTicks <= 0.0f)
				m_bDeleteMe = true;
		}
	}
	else if (m_data.lifeTicks >= 0.0f)
	{
		m_data.lifeTicks -= 60.0f * deltaTime;
		if (m_data.lifeTicks <= 0.0f)
		{
			if (m_data.impactAfterLife)
			{
				SetVelocity(TVector(0.0f, 0.0f, 0.0f));
				m_data.speed = 0.0f;
				InitImpact(TEventParams_ProjImpact());
				if (m_pFXEvent)
					m_pFXEvent->ProcEvent(TFXEvent((EParticleEventMsg)15));
			}
			else
				m_bDeleteMe = true;
		}
	}


}

void IScriptProjectile::InitImpact(const TEventParams_ProjImpact& params) // NONMATCHING: the Spawn colour temporary sits at sp+144 here against sp+160 in retail (frame 160 against 176), and the TString::IsEmpty expansion differs (62/169 words)
{
	if (m_bImpacting)
		return;

	if (m_stripID)
	{
		if (IObject* o = TGO::GetObject(m_stripID))
		{
			o->UnTrigger();
			TGO::Object_Delete(o);
		}
	}

	if (m_data.impactLight)
	{
		float fadeInTime = (float)m_data.impactLightFadeInTicks / TTickTime::m_tps;
		float fadeOutTime = (float)m_data.impactLightFadeOutTicks / TTickTime::m_tps;
		float idleTime = (float)m_data.impactLightIdleTicks / TTickTime::m_tps;
		m_pImpactLight = TProjectileLight::Spawn(this, 0.0f, m_data.impactLightRange, m_data.impactLightColor, m_data.impactLightIntensity, fadeInTime, fadeOutTime, idleTime);
	}


	if (m_data.impactByMngr)
	{
		TProjectileManager::s_pInstance->Event_Impact(params);
	}
	else if (!m_data.impactSound.IsEmpty())
	{
		m_impactSound.Play(1, 1, 100.0f, 1.0f, false, 0);
	}

	m_enableGravity = false;

	m_bImpacting = true;

	SetVelocity(TVector(0.0f, 0.0f, 0.0f));


	if (m_data.impactLifeTicks < 0.0f)
		m_data.impactLifeTicks = m_data.lifeTicks;


	if (m_data.impactRadius >= 0.0f)
		m_radius = m_data.impactRadius;


	if (m_data.impactLength >= 0.0f)
		m_length = m_data.impactLength;

	if (m_data.deleteMeshOnImpact && m_pMesh)
	{
		TGDamage damage;
		damage.pObject = m_pMesh;
		damage.damage = m_data.damage;
		damage.vImpactPoint = m_matrix.rl;
		damage.vImpactVelocity = -m_lastVelocity;
		if (TGO::Object_Damage(m_pMesh, damage))
			m_pMesh = 0;
	}

	if (m_data.bNoCollisionTillImpact)
	{

		TGO::Collision_EnableAll(this, false);
		TGO::Collision_EnableAll(this, true);
	}
}
























void IScriptProjectile::HandleGrowth(float deltaTime) // NONMATCHING: helper expansion differs in the false-exit merge and scheduling (116/163 words)
{
	unsigned char bChanged;
	bChanged = false;
	if (m_bImpacting)
	{

		if (MoveTowards(m_radius, m_data.impactFinalRadius, m_data.impactGrowRadiusTicks * deltaTime))
			bChanged = true;


		if (MoveTowards(m_length, m_data.impactFinalLength, m_data.impactGrowLengthTicks * deltaTime))
			bChanged = true;
	}
	else if (m_data.waitGrowTicks >= 0.0f)
	{

		if (MoveTowards(m_radius, m_data.finalRadius, m_data.growRadiusTicks * deltaTime))
			bChanged = true;


		if (MoveTowards(m_length, m_data.finalLength, m_data.growLengthTicks * deltaTime))
			bChanged = true;
	}

	if (bChanged)
		SetBounds(false);
}

bool IScriptProjectile::QueryReactionClassify(TArray<TString>& dList) const
{
	dList.Add(m_data.m_strName);

	return false;
}

bool IScriptProjectile::QueryAttackerClassify(TArray<TString>& dList) const
{
	dList.Add(m_data.m_strName);
	return false;
}

// UNWRITTEN: void IScriptProjectile::SetData(const TProjectileTemplateScript& data, const TProjectileInfo& origin, const TProjectileInfo& pobjTarget, IObject* pOwner, IObject* pVictim, int, float scale, IProjectileFX*, TGMAttachment* pSourceAttachment, IObject* pSecondaryOwner)
// {
//   TArray dOptions;
//   int n;
//   ICharacter* pCharAttacker;
//   TVector firePoint;
//   TMatrix4 mWorld;
//   TVector hitPoint;
//   float pan;
//   float tilt;
//   TVector panV;
//   float yVal;
//   TVector z;
//   TMatrix4 orientation;
//   TMatrix4 tmRotation;
//   TVector vDelta;
//   TMatrix4 originalPos;
//   TVector path;
//   float s;
//   float distance;
//   float time;
//   float vo;
//   TStripFXTemplate& stripData;
//   TFXStripTrailTemplate* props;
//   IStripFX* pTrail;
//   float fadeInTime;
//   float fadeOutTime;
//   float rDepth;
//   IPickup* pPickup;
//   IObject* pObjectOwner;
//   IPickup* pPickupOwner;
//   IObject* pVictim;















































































































































































































































































































































// }


TMatrix4 IScriptProjectile::MeshMatrix()
{
	if (m_data.type == 1)
	{
		TMatrix4 m;
		m = Mtx_GetWorld();
		m.rl += m.rz * m_length;
		return m;
	}

	return Mtx_GetWorld();
}


void IScriptProjectile::LoadMesh() // NONMATCHING: compiler inlines MeshMatrix here (484 against 252 bytes)
{
	if (m_data.meshName.IsEmpty()) return;
	TScriptDef* pDef;

	pDef = TInstanceManager::FindScriptDef(*m_data.meshName);



	TTypeInfoPrim meshType = pDef->GetTypeInfo(); m_pMesh = TGO::Object_Spawn(meshType, 0, MeshMatrix());

	if (!m_pMesh->IsTypeOf(IMesh::GetRTTI())) return;

	static_cast<IMesh*>(m_pMesh)->m_bIgnoreDistanceFade = 1;
	static_cast<IMesh*>(m_pMesh)->m_ambient.Set(1.0f, 1.0f, 1.0f, 1.0f);
	if (m_data.bAddBlendMode)
	{

		static_cast<IMesh*>(m_pMesh)->m_pMesh->m_IF->Material_SetAllToDescriptor(-1, R_MATERIAL_ADD_SINGLETEXTURE);
	}

}


void IScriptProjectile::AttachMesh(IObject* pMesh) // NONMATCHING: compiler inlines MeshMatrix here (256 against 68 bytes)
{


	m_pMesh = pMesh;
	m_pMesh->Mtx_SetWorld(MeshMatrix());
}

// UNWRITTEN: TVector IScriptProjectile::GetSourcePosition()
// {
//   IObject* pOwner;
//   TVector sourcePosition;
//   unsigned char GotPosition;
//   TMatrix4 mBone;
//   TVector offset;
//   IObject* pVictim;
//   ICharacter* pCharacterVictim;
//   TMatrix4 relMatrix;
//   ICharacter* pCharacterOwner;



































































// }















TVector IScriptProjectile::GetTargetPosition() // NONMATCHING: the hidden return pointer is kept in s2 here against sp+76 in retail, which shifts the cast's bool from s2 to s3 (stack layout matches; 12/136 words)
{
	IObject* pVictim = TGO::GetObject(m_victim);

	if (!pVictim)
	{
		if (TGO::GetObject(m_owner))
			return TGO::GetObject(m_owner)->Mtx_GetWorld().rz * 200.0f + GetSourcePosition() + m_origin.offset;

		return m_matrix.rl;
	}

	TVector offset;
	TMatrix4 rot;
	TVector targetPosition;
	rot = pVictim->Mtx_GetWorld();
	rot.rl.Set(0.0f, 0.0f, 0.0f);
	offset = rot * m_target.offset;

	targetPosition = pVictim->m_matrix.rl + offset;

	ICharacter* pCharacterTarget = rtti_cast<ICharacter>(pVictim);

	if (pCharacterTarget)
		targetPosition.y += pCharacterTarget->GetPrimaryBoundHeight() * 0.5f;

	if (m_target.boneName.m_CRC && pCharacterTarget)
	{
		if (GetBonePosition(pCharacterTarget, m_target.boneName, targetPosition))
		{




			targetPosition += offset;
		}
	}

	return targetPosition;
}









void IScriptProjectile::Orientate(const TVector& path, bool bFirst)
{
	if (m_data.bLockOrientation && !bFirst)
		return;


	if (path.LengthSquared() < 1.0f)
		return;


	TMatrix4 pos;
	pos.rl = m_matrix.rl;

	pos.rz = path.Normal();

	if (pos.rz.y > 0.9f)
		pos.ry = TVector(1.0f, 0.0f, 0.0f);
	else if (pos.rz.y < -0.9f)
		pos.ry = TVector(-1.0f, 0.0f, 0.0f);
	else
		pos.ry = TVector(0.0f, 1.0f, 0.0f);

	pos.rx = Cross(pos.ry, pos.rz);
	pos.ry = Cross(pos.rz, pos.rx);
	pos.rz = Cross(pos.rx, pos.ry);

	pos.rx.Normalize();
	pos.ry.Normalize();
	pos.rz.Normalize();

	Mtx_SetWorld(pos);
}

// UNWRITTEN: unsigned char IScriptProjectile::GetBonePosition(IObject* pObject, const TIDString& boneName, TVector& position)
// {
//   ICharacter* pCharacter;
//   ICharacterCapsules* pCapsules;
//   int i;
//   int nBones;
//   TGMMeshSpec* pSpec;
//   TGMMesh* pMesh;
//   TGMAnimMesh* pAnimMesh;
//   short BoneIndex;
//   TMatrix4& BoneMatrix;







































// }

// UNWRITTEN: void IScriptProjectile::Event_Touch(const TEventParams_Touch& params)
// {
//   float dist;
//   float innerRadius;
//   IBrushPersistent* pBrush;
//   TRegisterCapsule* pCapsule;
//   ICharacterCapsules* pCapsules;
//   TTextureMaterialType materialType;
//   IBrushPersistent* pBrushPersistent;
//   TMatrix4 nMat;





























































































// }
#define L_HANDLE_WATER() \
	if (!m_data.impactWater) return; \
	if (m_data.impactOnHit) { \
		if (!m_bIsInWater && m_data.m_bWaterBased) { \
			SetVelocity(TVector(0.0f, 0.0f, 0.0f)); \
			TEventParams_ProjImpact params(MATERIAL_WATER); InitImpact(params); } return; } \
	if (m_data.bounce) return; \
	if (m_bIsInWater) return; if (!m_data.m_bWaterBased) return; \
	m_bDeleteMe = true;
void IScriptProjectile::Event_PostPhysics(TEventParams_PostPhysics&) // NONMATCHING: four branch delay slots stay nop where retail fills them (456 against 440 bytes)
{
	if (!m_data.impactWater) return;
	
	float rDepth;
	rDepth = TGO::InWater(m_matrix.rl, 0, 0);
	if ((m_data.type == 1 && rDepth > m_length) || (m_data.type == 2 && rDepth > m_radius))
	{
		
		if (m_bIsInWater) return;
		
		m_bIsInWater = true;
		
		L_HANDLE_WATER()
		
	}
	else
	{
		if (!m_bIsInWater) return;
		
		m_bIsInWater = false;
		
		L_HANDLE_WATER()
		
		
		
		
	}
}


// UNWRITTEN: void IScriptProjectile::Event_Bump(const TEventParams_Bump& params, TEventOutput_Bump& output)
// {
//   float dist;
//   float innerRadius;
//   TRegisterCapsule* pCapsule;
//   IBrushPersistent* pBrush;
//   TTextureMaterialType materialType;
//   TMatrix4* HitMatrix;
//   ICharacterCapsules* pCapsules;












































































// }






void IScriptProjectile::Event_ChangeSector(const ISectorInfo*, const ISectorInfo*) { }

// UNWRITTEN: unsigned char IScriptProjectile::Ignores(IObject* pObject) // needs ICharacterCapsules in ICharacterCapsules.h
// {


























// }

// UNWRITTEN: void IScriptProjectile::HitTarget(const TMatrix4& collMat, const TVector& collNormal, IObject* pobjTarget, TRegisterCapsule* pCapsule, TTextureMaterialType materialType, int SubIndex)
// {
//   IBrushManager* pBrushManager;
//   float range;
//   ICharacterCapsules* pCapsules;
//   TVector SourcePosition;
//   TVector TargetPosition;
//   ICharacter* pCharTarget;
//   TVector delta;
//   TCollision info;
//   IObject* pHitObject;
//   unsigned int TestAgainst;
//   TArray dIgnoreObjects;
//   IObject* pOwner;
//   IObject* pSecondaryOwner;
//   unsigned char bHaveHit;
//   int i;
//   ICharacter* pChar;
//   IPickup* pWeap;
//   TEventParams_ProjImpact params;














































































































































































































// }

// UNWRITTEN: void IScriptProjectile::SetBounds(bool bFirst)
// {
//   TCollisionParams_Sphere params;
//   TCollisionParams_Cylinder params;
//   TCollisionParams_Capsules params;




























































































// }

// UNWRITTEN: void IScriptProjectile::HitWall(const TVector& hitPoint, const TVector& hitNormal, const TVector& hitVelocity, TTextureMaterialType materialType)
// {
//   unsigned char fxImpact;
//   unsigned char bImpact;
//   unsigned char bBounce;
//   float fAngleOfIncidence;
//   IPickup* pWeap;
//   TVector DistanceVector;
//   float Distance;
//   TEventParams_ProjImpact params;
//   TMatrix4 pos;
//   TVector hitNormalFixed;
//   TVector rand;
//   TVector cross;






























































































// }


















































ICharacter* IScriptProjectile::GetAttackOwningCharacter() const
{
	ICharacter* pCharacter = rtti_cast<ICharacter>(TGO::GetObject(m_owner));

	if (pCharacter)
		return pCharacter;

	return rtti_cast<ICharacter>(TGO::GetObject(m_secondaryOwner));
}





















// UNWRITTEN: void IScriptProjectile::ExecuteHitObject(IObject* pObject)
// {
//   TVector p1;
//   TVector p2;
//   TVector z;
//   TBoundBox aWorldBound;
//   float fWorldMaxSize;
//   TVector z;
//   TCollision coll;
//   int boundsIndex;
//   TVector collisionPoint;
//   IBrushPersistent* lpPersistent;
//   IScriptProjectile* pProjectile;
//   IBreakable* pBreakable;
//   TGDamage damage;
































































// }
// UNWRITTEN: void IScriptProjectile::ExecuteHitCharacter(ICharacter* pCharacter, TRegisterCapsule* pCapsule, const char* pUseLabel)
// {
//   TAttackCollision data;
//   IObject* pOwner;















































// }


void IScriptProjectile::Render(const TGRenderParams& params)
{
	if (!m_bDeleteMe)




		if (m_pScriptProjectileCallBack)
			m_pScriptProjectileCallBack->Render(params);
}
