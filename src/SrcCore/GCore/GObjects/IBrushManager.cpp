#include "IBrushManager.h"
#include "InstanceManager.h"
#include <limits.h>

IBrushManager* IBrushManager::s_pGlobalInstance = 0;

// The collision classes a brush collides with: bits of TBrushInfo::m_collidesWith, each shown under its name.
// The debug info doesn't name the enum.
enum ECollidesWith
{
	COLLIDES_WITH_PLAYER = 1 << 0,
	COLLIDES_WITH_NON_PLAYER = 1 << 1,
	COLLIDES_WITH_PROJECTILES = 1 << 2,
	COLLIDES_WITH_LEDGE_CLIMBER = 1 << 3,
	COLLIDES_WITH_CAMERA = 1 << 4,
	COLLIDES_WITH_PATH_NODES = 1 << 5,
	COLLIDES_WITH_ENCROACHING_CHARACTERS = 1 << 6,
	COLLIDES_WITH_CHUNKS = 1 << 7,
	COLLIDES_WITH_SABER = 1 << 8,
	COLLIDES_WITH_LINEOFSIGHT = 1 << 9,
	COLLIDES_WITH_PARTICLES = 1 << 10
};



void TBrushInfo::Prop_Serialize(TScriptDef* pDef)
{
	pDef->Prop_AddInt("id", m_id, 0, INT_MIN, INT_MAX);
	pDef->Prop_AddInt("cls", m_collisionClass, 0, INT_MIN, INT_MAX);




	pDef->Prop_AddFlgBit("COLLIDES_WITH_PLAYER", m_collidesWith.m_pBits[0], 0, COLLIDES_WITH_PLAYER);
	pDef->Prop_AddFlgBit("COLLIDES_WITH_NON_PLAYER", m_collidesWith.m_pBits[0], 0, COLLIDES_WITH_NON_PLAYER);
	pDef->Prop_AddFlgBit("COLLIDES_WITH_PROJECTILES", m_collidesWith.m_pBits[0], 0, COLLIDES_WITH_PROJECTILES);
	pDef->Prop_AddFlgBit("COLLIDES_WITH_LEDGE_CLIMBER", m_collidesWith.m_pBits[0], 0, COLLIDES_WITH_LEDGE_CLIMBER);
	pDef->Prop_AddFlgBit("COLLIDES_WITH_CAMERA", m_collidesWith.m_pBits[0], 0, COLLIDES_WITH_CAMERA);
	pDef->Prop_AddFlgBit("COLLIDES_WITH_PATH_NODES", m_collidesWith.m_pBits[0], 0, COLLIDES_WITH_PATH_NODES);
	pDef->Prop_AddFlgBit("COLLIDES_WITH_ENCROACHING_CHARACTERS", m_collidesWith.m_pBits[0], 0, COLLIDES_WITH_ENCROACHING_CHARACTERS);
	pDef->Prop_AddFlgBit("COLLIDES_WITH_CHUNKS", m_collidesWith.m_pBits[0], 0, COLLIDES_WITH_CHUNKS);
	pDef->Prop_AddFlgBit("COLLIDES_WITH_SABER", m_collidesWith.m_pBits[0], 0, COLLIDES_WITH_SABER);
	pDef->Prop_AddFlgBit("COLLIDES_WITH_LINEOFSIGHT", m_collidesWith.m_pBits[0], 0, COLLIDES_WITH_LINEOFSIGHT);
	pDef->Prop_AddFlgBit("COLLIDES_WITH_PARTICLES", m_collidesWith.m_pBits[0], 0, COLLIDES_WITH_PARTICLES);
}






IMPLEMENT_INSTANCE(IBrushManager, "IObject")



IBrushManager::IBrushManager()
{
	managerFlags |= 0x40;

	m_startHandle = m_countHandle = 0;
}


IBrushManager::~IBrushManager()
{
	if (s_pGlobalInstance == this)
		s_pGlobalInstance = 0;
}


// UNWRITTEN: unsigned char IBrushManager::Init()
// {
//   TCollisionParams_BSP collision;
//   int i;
//   TCollisionInterface* pCollision;




































// }


void IBrushManager::Prop_Serialize()
{
	IObject::Prop_Serialize();
	// QUIRK: the group list's limit and flags are the other way round from ILensFlareSlayerManager's, as in ILightManager.
	__s_IBrushManagerScriptDef.Prop_AddInt("__handlestart", m_startHandle, 6, INT_MIN, INT_MAX);
	__s_IBrushManagerScriptDef.Prop_AddInt("__handlecount", m_countHandle, 6, INT_MIN, INT_MAX);
	__s_IBrushManagerScriptDef._fl_Prop_AddGrpList("__handledetails", m_dBrushInfo, 6, 10000, __FILE__, __LINE__);



}





void IBrushManager::Event_Bump(const TEventParams_Bump&, TEventOutput_Bump&) { }





void IBrushManager::Event_TakeDamage(TEventParams_TakeDamage& params) { params.m_bDestroyObject = false; }
