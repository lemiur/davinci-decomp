// Line table: IBrushPersistent.h, TProperty.h, ps2_vu0.h, GOTypes.h, InstanceManager.h
#include "IBrushPersistent.h"
#include "InstanceManager.h"
#include "PathNode.h"
#include "GO.h"
#include "IPortal.h"
#include "Manager_Object.h"























































































































IMPLEMENT_INSTANCE(IBrushPersistent, "IBrush")













// UNWRITTEN: IBrushPersistent::IBrushPersistent()
// {

































































































// }
// UNWRITTEN: IBrushPersistent::~IBrushPersistent()
// {








// }


















// UNWRITTEN: unsigned char IBrushPersistent::Init()
// {
//   TCollisionParams_BSP collision;






























































































// }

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
// UNWRITTEN: void IBrushPersistent::Mtx_SetRelative(const TMatrix4& relative, bool applyDeltaToChildren)
// {
//   TMatrix4 matrix_previous;
//   TMatrix4 matrix_current;
//   TRotation transform_rotation;
//   TVector transform_position;






































// }




void IBrushPersistent::Event_Touch(const TEventParams_Touch&) { }

// UNWRITTEN: void IBrushPersistent::Event_Bump(const TEventParams_Bump& params, TEventOutput_Bump& output)
// {
//   ICharacter* pChar;
//   ICharacter* pOwner;
//   ICharacter* pChar;
//   TVector delta;
//   unsigned char status;
//   ICharacter* pChar;
//   TGDamage damage;


















































































































// }
// UNWRITTEN: void IBrushPersistent::Tick(const TGTickParams& params)
// {


































































// }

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
