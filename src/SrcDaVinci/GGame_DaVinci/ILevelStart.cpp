#include "ILevelStart.h"
#include "InstanceManager.h"
IMPLEMENT_INSTANCE(ILevelStart, "IEntity")

ILevelStart::ILevelStart()
{
	m_triggerFlags |= 0x20;
}

bool ILevelStart::Init()
{
	return IObject::Init();
}

// UNWRITTEN: void ILevelStart::Trigger()
// {
//   int i;









// }

void ILevelStart::Prop_Serialize()
{
	IObject::Prop_Serialize();

	__s_ILevelStartScriptDef.Prop_AddInstList("Object", m_objectList, 128, 0);
}











void ILevelStart::SlayEd_QueryDrawInfo(TArray<TInstRenderData*>&) { }
