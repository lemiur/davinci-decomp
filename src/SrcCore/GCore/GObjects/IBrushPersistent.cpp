// Line table: IBrushPersistent.h, TProperty.h, ps2_vu0.h, GOTypes.h, InstanceManager.h
#include "IBrushPersistent.h"
#include "InstanceManager.h"
#include "PathNode.h"
#include "GO.h"
#include "IPortal.h"
























































































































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


// UNWRITTEN: unsigned int IBrushPersistent::GenerateCollisionClass()
// {
//   unsigned int value;






































// }

// UNWRITTEN: unsigned char IBrushPersistent::ModifiesPath(const unsigned char&, const TVector& v1, const TVector& v2)
// {
//   TCollision coll;



// }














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







// UNWRITTEN: void IBrushPersistent::Render(const TGRenderParams& params)
// {
//   TVector center;
//   float alpha;



















































// }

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

// UNWRITTEN: void IBrushPersistent::Set_FadeOpacity(float opacity, TArray<IObject*>* pdLinkedObjects)
// {












// }

// UNWRITTEN: void IBrushPersistent::SerializeProperties(TArchive& aArchive)
// {






// }





bool IBrushPersistent::Sleep_AttemptToSleep()
{
	return !Cine_IsPlaying();
}

// UNWRITTEN: void IBrushPersistent::Mtx_SetWorld(const TMatrix4& input)
// {



// }

// UNWRITTEN: unsigned char IBrushPersistent::StaticMeshesCastShadows()
// {

// }














































































































































































// UNWRITTEN: void IBrushPersistent::Trigger()
// {
//   TGDamage aGDamage;
//   TGDamage damage;





























// }

// UNWRITTEN: void IBrushPersistent::Event_TakeDamage(TEventParams_TakeDamage& params)
// {





























// }






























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
