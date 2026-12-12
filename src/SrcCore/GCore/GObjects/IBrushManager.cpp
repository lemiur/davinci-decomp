#include "IBrushManager.h"
#include "InstanceManager.h"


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


// UNWRITTEN: void IBrushManager::Prop_Serialize()
// {








// }





void IBrushManager::Event_Bump(const TEventParams_Bump&, TEventOutput_Bump&) { }





void IBrushManager::Event_TakeDamage(TEventParams_TakeDamage& params) { params.m_bDestroyObject = false; }
