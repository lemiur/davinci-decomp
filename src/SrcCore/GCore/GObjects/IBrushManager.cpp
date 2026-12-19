#include "IBrushManager.h"
#include "InstanceManager.h"
#include <limits.h>

IBrushManager* IBrushManager::s_pGlobalInstance = 0;




















// UNWRITTEN: void TBrushInfo::Prop_Serialize(TScriptDef* pDef)
// {

















// }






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
