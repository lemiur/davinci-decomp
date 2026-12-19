// Line table: IBrushPersistent.h, TProperty.h, ps2_vu0.h, GOTypes.h, InstanceManager.h
#include "IBrushPersistent.h"
#include "InstanceManager.h"
#include "PathNode.h"
#include "GO.h"
#include "IPortal.h"
#include "Manager_Object.h"
#include "GMMesh.h"
#include "GameAPIScene.h"
#include "ICharacterCapsules.h"
#include "ICharacter.h"



















































































































IMPLEMENT_INSTANCE(IBrushPersistent, "IBrush")













IBrushPersistent::IBrushPersistent()
	: m_pMesh(0), m_bHitPlayerWhenNavigating(false), m_unitsPerGrid(32), m_forcePhysicsClass(0), m_blockChunks(true)
{





	m_damagerReactionName.Set("SurfaceDamager");
	m_timerGroup = 5;
	managerFlags |= 0x81;
	persistentBrushHandle = -1;
	boundSphereRadius = 0.0f;
	invisible = false;
	m_forceVisibleInEditor = false;
	m_collideMode = 1;
	m_bBlockProjectiles = true;
	m_animating = false;
	m_isSoundPlaying = false;
	m_bDestroyOnEncroach = false;
	m_bIgnoreCollisionWhenEncroaching = false;
	m_sceneRender = BRUSHSCENE_AUTOMATIC;
	m_disableSceneRender = false;
	m_sort = BRUSHSORT_AUTOMATIC;
	m_collided = false;
	m_pTriggerOnEncroachPlayer = 0;

	m_oneWayCollision = false;
	m_oneWayCollisionAngle = 0.0f;
	m_oneWayCollisionDirection.Set(0.0f, 0.0f, 0.0f);




	m_bIgnoreLightCollision = false;

	m_bBreakWhenAttackCharacters = false;
	m_bAttackCharacters = false;

	m_delayDamage = 0.0f;
	m_delayDamageTime = 0.33f;
	m_bModifiesPathNetwork = false;

	m_triggerWhenGrabbed = false;
	m_triggerWhenWallHugged = false;

	m_blockCamera = true;

	m_blockPathNodes = true;

	m_bBlockPlayer = true;
	m_bBlockNPC = true;
	m_bBlockFloaters = true;



	m_bBlockAIVision = true;




	m_castStencilShadows = false;

	m_enableGravity = false;

	m_fadeWhenOccludingPlayer = false;
	m_fadeWhenOccludingPlayer_Passthrough = 0;

	m_movementThisTick = false;
	m_fPreviousCinematicTime = 0.0f;
	m_fCurrentCinematicDelta = 0.0f;

	m_lighting.shadowSceneFromStatic = true;
	m_lighting.receiveSceneShadows = true;

	m_renderClassify = 7;

	m_zBias = 1;

	m_collisionAction = 1;

	managerSortOrder = 0;

	pCollision = 0;

	m_portalToBlock = 0;
	m_portalIsBlocked = true;


	lightingGroup = 0;
	bLightingGroupValid = false;
	bDirty = false;

	m_damageOverride = 0.0f;

	if (aCsgMode.m_nTrait != 2) // a persistent brush is always local
	{
		aCsgMode.SetTrait(2);
	}
}
IBrushPersistent::~IBrushPersistent()
{






	delete m_pMesh;
	m_pMesh = 0;
}


















bool IBrushPersistent::Init()
{




	if (persistentBrushHandle == -1)
		IStandard->base.pAbort(*TString("There is a brush in this map without built data - please re-export the map again with a 'full build'"));

	if (m_bBreakWhenAttackCharacters)
		m_bAttackCharacters = true;

	if (m_bAttackCharacters || m_portalToBlock)
		Sleep_Allow(false);

	if (m_disableSceneRender)
		SetManagerFlags(managerFlags & ~1);

	if (m_castStencilShadows && m_fadeWhenOccludingPlayer)
		m_fadeWhenOccludingPlayer = false;

	IBrush::Init();

	if (m_aBreakController.CanBreak()) { m_breakController.CopyRelevantData(m_aBreakController); m_aBreakController.SetTrait(0); }



	if (m_portalToBlock)
		TGO::SetPortalBlockState(this, m_portalToBlock->GetID(), true);



	if (m_soundData.name.Length())
		m_soundData.Init(GetID());
	m_aMoverSounds.Init(GetID(), 0.4f);

	if (m_characterHitSound.name.Length())
		m_characterHitSound.Init(GetID());





	pCollision = TGOMover::GetCollisionData(persistentBrushHandle);

	if (pCollision)
	{
		pCollision->TransformChanged();

		TCollisionParams_BSP collision;
		collision.m_pCollision = pCollision;
		collision.m_radius = boundSphereRadius;
		collision.m_myClass = GenerateCollisionClass();

		if (collision.m_myClass)
		{
			collision.m_testAgainstClass = GetCollisionPhysClasses();

			if (m_bHitPlayerWhenNavigating)
				collision.m_testAgainstClass |= 0x40;

			TGO::Collision_SetParams(this, 2, 0);
			TGO::Collision_Create(this, collision);

			SetManagerFlags(managerFlags | 0x40);
		}
	}

	m_oneWayCollisionDirection.Set(-MSin(0.0174532924f * m_oneWayCollisionAngle), 0.0f, MCos(0.0174532924f * m_oneWayCollisionAngle)); // degrees to radians





	m_breakController.Init(this);





















	return true;
}

unsigned int IBrushPersistent::GenerateCollisionClass()
{
	unsigned int value = 0;
	if (m_collideMode)
		value |= 0x4;


	if (m_bBlockNPC)
	{
		value |= 0x40000;


		if (m_bBlockFloaters)
			value |= 0x80000;
	}

	if (m_bBlockPlayer)
		value |= 0x20000;

	if (m_blockCamera)
		value |= 0x100;

	if (m_bBlockProjectiles)
		value |= 0x4000;
	else
		value |= 0x10000000;





	if (m_bBlockAIVision)
		value |= 0x1000;






	if (m_forcePhysicsClass)
		value = m_forcePhysicsClass;
	return value;
}

bool IBrushPersistent::ModifiesPath(const unsigned char&, const TVector& v1, const TVector& v2)
{
	TCollision coll;


	return TGO::TestCollision_LineTrace(this, coll, v1 + TVector(0.0f, 18.0f, 0.0f), v2 + TVector(0.0f, 18.0f, 0.0f), 0.0f, 0xffffffff, true, 0);
}














void IBrushPersistent::ModifyPath(TPathNodeConnection& connection)
{
	connection.flags &= 0x1800;
}

bool IBrushPersistent::Moveable() const
{
	return m_pParent || m_pCinematics;
}

bool IBrushPersistent::ExportCollision() const
{
	return m_collideMode != 0;
}

bool IBrushPersistent::Cine_IsEventTypeSupported(int nType)
{


	return IObject::Cine_IsEventTypeSupported(nType) || nType == 1007; // the alpha track
}

void IBrushPersistent::UnblockPortals()
{
	if (!m_portalIsBlocked || !m_portalToBlock)
		return;



	TGO::SetPortalBlockState(this, m_portalToBlock->GetID(), false);



	m_portalIsBlocked = false;
}




bool IBrushPersistent::QueryMeshStatus(int&, bool&) { return false; }



















































bool IBrushPersistent::Reaction_IsBreakable() const
{
	return m_aBreakController.CanBreak() || m_breakController.Breakable();
}


void IBrushPersistent::Event_Die(TEventParams_Die& params)
{
	UnblockPortals();









	if (m_breakController.Break(*params.m_pDamage))
	{
		invisible = true;
		TGO::Collision_EnableAll(this, false);

		IBrush::Event_Die(params);
	}
}
void IBrushPersistent::Mtx_SetRelative(const TMatrix4& relative, bool applyDeltaToChildren)
{



	if (relative != m4Identity)
	{
		bDirty = true;


		m_partialTime = 0.0f;
		m_collided = false;

		UnblockPortals();

		TMatrix4 matrix_previous = Mtx_GetWorld();
		TMatrix4 matrix_current = matrix_previous * relative;

		TRotation transform_rotation;
		TVector transform_position;
		TGO::Transform_GetDelta(matrix_previous, matrix_current, transform_position, transform_rotation);


		TGO::MoveRelative(this, m_fCurrentCinematicDelta, transform_position, transform_rotation.angle ? &transform_rotation : 0, m_collideMode == 1);


		if (m_collided)
		{
			// the move hit something: go back to where the brush was



			TGO::MoveTo(this, 0.0f, matrix_previous, false);
		}
	}





	if (TGO::RunningEditor())
	{
		IBrush::Mtx_SetRelative(relative, applyDeltaToChildren);
	}
}




void IBrushPersistent::Event_Touch(const TEventParams_Touch&) { }

void IBrushPersistent::Event_Bump(const TEventParams_Bump& params, TEventOutput_Bump& output)
{

	if (m_bAttackCharacters)
	{
		// hurt the characters the brush runs into, at most once per delay

		if (params.m_pTouched && params.m_pTouched->IsTypeOf(ICharacter::GetRTTI()))
		{
			if (m_delayDamage <= 0.0f)
			{

				ICharacter* pChar = static_cast<ICharacter*>(params.m_pTouched);
				TGO::EnvironmentalAttack(pChar, this, *m_damagerReactionName, pChar->Mtx_GetPosition() + params.m_normal, 0, m_damageOverride, true);
				m_delayDamage = m_delayDamageTime;

				if (m_bBreakWhenAttackCharacters)
				{
					m_aBreakController.m_fTriggerDamage = 9999999;
					m_breakController.m_triggerDamage = 1e38f;
					Trigger();
				}
			}
		}
	}

	if (m_bHitPlayerWhenNavigating)
	{
		if (params.m_pTouched && params.m_pTouched->IsTypeOf(ICharacterCapsules::GetRTTI()))
		{
			ICharacter* pOwner = static_cast<ICharacterCapsules*>(params.m_pTouched)->m_pOwner;
			if (pOwner && pOwner->m_pPhysicsControl && pOwner->IsCategory(10))
			{
				if (m_delayDamage <= 0.0f)
				{
					TGO::EnvironmentalAttack(pOwner, this, *m_damagerReactionName, pOwner->Mtx_GetPosition(), 0, m_damageOverride, true);
					m_delayDamage = m_delayDamageTime;
				}
			}
		}
	}

	if (params.m_pTouched)
		if (ICharacter* pChar = rtti_cast<ICharacter>(params.m_pTouched))
			if (pChar->IsCategory(2))
				if (m_lastHitSoundTime < 0.0f)
				{
					m_lastHitSoundTime = 0.5f;
					m_characterHitSound.Play(1, 1, 100.0f, 1.0f, false, 0);
				}

	if (!params.m_myTick)
	{
		output.m_ignoreCollision = true;
		return;
	}

	m_partialTime = params.m_time;
	switch (m_collisionAction)
	{
	case 0: // stop

		m_collided = true; break;


	case 1: // push
		TVector delta = params.m_targetMatrix.rl - output.m_matrixToChangeTo.rl;
		TGO::Object_SetMovedBy(params.m_pTouched, this);
		bool status = TGO::MovePush(params.m_pTouched, delta, params.m_dynamicsTime * (1.0f - params.m_time), &params);
		TGO::Object_SetMovedBy(params.m_pTouched, 0);

		if (status)
		{
			output.m_ignoreCollision = true;




			break;
		}

		m_collided = true;

		if (m_pTriggerOnEncroachPlayer && params.m_pTouched == TGO::GetPlayer())
			if (!TGO::GodMode())
			{
				m_pTriggerOnEncroachPlayer = 0;
				IObject::GlobalSendTrigger(m_pTriggerOnEncroachPlayer, false, 0, false, 0, false); // the trigger was cleared first
			}



		if (m_bIgnoreCollisionWhenEncroaching)
		{

			output.m_ignoreCollision = true;
			m_collided = false;
		}

		if (m_bDestroyOnEncroach)
		{
			ICharacter* pChar = rtti_cast<ICharacter>(params.m_pTouched);

			if (pChar)
			{
				if (!m_dEncroachingList.Contains(pChar))
				{
					TGO::EnvironmentalAttack(pChar, this, "Encroach", pChar->Mtx_GetPosition(), 0, 0.0f, true);
					m_dEncroachingList.Add(pChar);
				}
			}
			else
			{
				TGDamage damage;
				damage.pObjectAttacker = this;
				damage.vImpactPoint = params.m_pTouched->Mtx_GetPosition();
				TGO::Object_Destroy(params.m_pTouched, this, damage);
			}
		}
		break;
	}


}
void IBrushPersistent::Tick(const TGTickParams& params)
{






















	if (m_pCinematics)
	{
		// the cinematic's sound plays while the cinematic does
		if (m_soundData.name.Length() && m_isSoundPlaying != Cine_IsPlaying())
		{
			m_isSoundPlaying = Cine_IsPlaying();
			if (m_isSoundPlaying)
				m_soundData.Play(0, 4, 100.0f, 1.0f, false, 0);
			else
				m_soundData.Stop();
		}



		if (Cine_GetState() == CINESTATE_STOP && m_useTickVelocities)
		{
			m_useTickVelocities = false;
			IBrush::Tick(params);

			SetInstantanousVelocity(TVector(0.0f, 0.0f, 0.0f));
			SetAverageVelocity(TVector(0.0f, 0.0f, 0.0f));
			m_useTickVelocities = true;
		}
		else
		{
			IBrush::Tick(params);
		}
	}
	else
		IBrush::Tick(params);




	m_aMoverSounds.Tick(params.elapsed);

	if (m_delayDamage)
	{
		m_delayDamage -= params.elapsed;
		if (m_delayDamage < 0.0f)
			m_delayDamage = 0.0f;
	}

	m_lastHitSoundTime -= params.elapsed;
}

void IBrushPersistent::Cine_Tick(float fElapsed)
{
	m_fPreviousCinematicTime = Cine_GetTime();
	m_fCurrentCinematicDelta = fElapsed;

	const TMatrix4& mtxBefore = Mtx_GetWorld();

	IBrush::Cine_Tick(fElapsed);


	if (m_collided)
	{




		Cine_SetTime(m_fPreviousCinematicTime);

		m_collided = false;
	}

	m_fCurrentCinematicDelta = 0.0f;
}

bool IBrushPersistent::Cine_SetTime(float fTime)
{
	bool bResult = IBrush::Cine_SetTime(fTime);

	m_fPreviousCinematicTime = Cine_GetTime();

	return bResult;
}























bool IBrushPersistent::Render_Init(TRenderGameData* pData)
{
	if (invisible)
		return false;

	if (!IBrush::Render_Init(pData))
		return false;

	pData->m_pBoundSphere = &m_boundSphere;

	m_boundSphere.m_currentCenter = Mtx_GetPosition();
	m_boundSphere.m_currentRadius = boundSphereRadius;

	return true;
}







void IBrushPersistent::Render(const TGRenderParams& params)
{
	if (!TGOMover::IsBrushLoaded(persistentBrushHandle))
		return;

	TVector center;
	TGOMover::MoverGetBoundSphere(persistentBrushHandle, center, m_boundSphere.m_currentRadius, Mtx_GetWorld());
	m_boundSphere.m_currentCenter = center;



	float alpha = m_fadeOpacity * m_ambient.a * CinematicsAlpha();
	if (m_sort == BRUSHSORT_ASALPHA || alpha != 1.0f)
	{
		m_pRenderData->SetGroup(3);
	}
	else
	{
		m_pRenderData->SetGroup(0);
	}

	if (alpha <= 0.0f)
		return;
























	if (alpha != 1.0f)
	{
		// draw the depth first, so the translucent brush hides its own back faces

		TGOMover::Render(persistentBrushHandle, Mtx_GetWorld(), params.flags, TRGBA(1.0f / 255.0f, 0.0f, 0.0f, 0.0f), 0);
	}

	TGOMover::Render(persistentBrushHandle, Mtx_GetWorld(), params.flags, TRGBA(alpha, 0.0f, 0.0f, 0.0f), 0);
}

// UNWRITTEN: void IBrushPersistent::Prop_Serialize()
// {





























































































// }

void IBrushPersistent::Ghost()
{
	if (m_bModifiesPathNetwork)
		SetModifiesPaths(false, true);

	IBrush::Ghost();




}

void IBrushPersistent::UnGhost()
{
	if (m_bModifiesPathNetwork)
		SetModifiesPaths(true, true);

	IBrush::UnGhost();




}

void IBrushPersistent::Event_Delete()
{
	if (m_bModifiesPathNetwork)
		SetModifiesPaths(false, true);

	IBrush::Event_Delete();
}

void IBrushPersistent::Set_FadeOpacity(float opacity, TArray<IObject*>* pdLinkedObjects)
{
	if (pdLinkedObjects)
	{
		if (m_fadeWhenOccludingPlayer_Passthrough)
		{
			if (!pdLinkedObjects->Contains(m_fadeWhenOccludingPlayer_Passthrough))
			{
				pdLinkedObjects->Add(m_fadeWhenOccludingPlayer_Passthrough);
				m_fadeWhenOccludingPlayer_Passthrough->Set_FadeOpacity(opacity, pdLinkedObjects);
			}
		}
	}
	IBrush::Set_FadeOpacity(opacity, pdLinkedObjects);
}

void IBrushPersistent::SerializeProperties(TArchive& aArchive)
{
	IBrush::SerializeProperties(aArchive);

	if (aCsgMode.m_nTrait != 2) // a persistent brush is always local
	{
		aCsgMode.SetTrait(2);
	}
}





bool IBrushPersistent::Sleep_AttemptToSleep()
{
	return !Cine_IsPlaying();
}

void IBrushPersistent::Mtx_SetWorld(const TMatrix4& input)
{
	IBrush::Mtx_SetWorld(input);

	m_boundSphere.m_currentCenter = input.rl;
}

bool IBrushPersistent::StaticMeshesCastShadows()
{
	return !m_aBreakController.CanBreak() && !m_breakController.Breakable();
}














































































































































































void IBrushPersistent::Trigger()
{
	if (m_aBreakController.CanBreak() && m_aBreakController.m_fTriggerDamage != 0.0f)
	{
		TGDamage aGDamage;
		aGDamage.pObject = this;
		aGDamage.pObjectAttacker = this;
		aGDamage.damage = m_aBreakController.m_fTriggerDamage;
		aGDamage.pObjectAttacker = 0;

		aGDamage.vImpactPoint = Mtx_GetPosition();

		aGDamage.vImpactVelocity.Set(0.0f, 0.0f, 0.0f);
		if (m_aBreakController.m_pBreakDirectionSource)
		{
			aGDamage.vImpactVelocity = Mtx_GetPosition() - m_aBreakController.m_pBreakDirectionSource->Mtx_GetPosition();
			aGDamage.vImpactVelocity.Normal(); // the normalised copy is thrown away
		}


		aGDamage.vImpactVelocity *= 10.0f * (aGDamage.damage - m_aBreakController.m_nDamageThreshold);

		TGO::Object_Damage(this, aGDamage);
	}
	else if (m_breakController.Breakable())
	{
		TGDamage damage = m_breakController.CreateBreakDamage(this, 0);
		TGO::Object_Damage(this, damage);
	}
	else
	{
		IBrush::Trigger();
	}
}

void IBrushPersistent::Event_TakeDamage(TEventParams_TakeDamage& params)
{
	if (m_aBreakController.CanBreak() && params.m_pDamage->damage >= m_aBreakController.m_nDamageThreshold)
	{

		params.m_healthAfter->current += m_aBreakController.m_nDamageThreshold;

		if (params.m_healthAfter->current > 0.0f)
		{



			params.m_bDestroyObject = false;
		}
	}
	else if (m_breakController.Breakable() && params.m_pDamage->damage >= m_breakController.m_damageThreshold)
	{
		params.m_healthAfter->current += m_breakController.m_damageThreshold;
		if (params.m_healthAfter->current > 0.0f)
		{
			params.m_healthAfter->isDead = false;

			params.m_bDestroyObject = false;
		}
	}
	else
	{
		params.m_bDestroyObject = false;
		params.m_healthAfter->current = params.m_healthBefore->current;
		params.m_pDamage = 0;
	}
}






























TTextureMaterialType IBrushPersistent::GetTextureMaterialType(int nSubIndex)
{
	return IBrush::GetTextureMaterialType(nSubIndex);
}



void IBrushPersistent::Event_CineStart()
{
	m_aMoverSounds.Start(16);
}



void IBrushPersistent::Event_CineEnd()
{
	m_aMoverSounds.Stop();
}




IMPLEMENT_INSTANCE(IInvisibleBrush, "IBrushPersistent")

IInvisibleBrush::IInvisibleBrush()
{
	invisible = true;
	m_lighting.shadowSceneFromStatic = false;
	m_lighting.receiveSceneShadows = false;

	managerFlags &= ~1;
}
IInvisibleBrush::~IInvisibleBrush()
{
}
bool IInvisibleBrush::Init()
{
	if (!IBrushPersistent::Init())
		return false;

	invisible = true;
	return true;
}
void IInvisibleBrush::Prop_Serialize()
{
	IBrushPersistent::Prop_Serialize();

	__s_IInvisibleBrushScriptDef.Prop_Show(&invisible, false);
	__s_IInvisibleBrushScriptDef.Prop_Show(&m_lighting, false);
}






IMPLEMENT_INSTANCE(ICameraBlocker, "IBrushPersistent")

ICameraBlocker::ICameraBlocker()
{
	m_forcePhysicsClass = 256;
	invisible = true;
	m_lighting.shadowSceneFromStatic = false;
	m_lighting.receiveSceneShadows = false;
}
ICameraBlocker::~ICameraBlocker()
{
}
bool ICameraBlocker::Init()
{
	m_bBlockProjectiles = false;
	m_bBlockPlayer = false;
	m_bBlockNPC = false;
	invisible = true;
	return IBrushPersistent::Init();
}
void ICameraBlocker::Prop_Serialize()
{
	IBrushPersistent::Prop_Serialize();

	__s_ICameraBlockerScriptDef.Prop_Show(&invisible, false);
	__s_ICameraBlockerScriptDef.Prop_Show(&m_lighting, false);
	__s_ICameraBlockerScriptDef.Prop_Show(&m_bBlockProjectiles, false);
	__s_ICameraBlockerScriptDef.Prop_Show(&m_bBlockPlayer, false);
	__s_ICameraBlockerScriptDef.Prop_Show(&m_bBlockNPC, false);
}
