#include "INoiseMask.h"
#include "InstanceManager.h"
#include "GO.h"













IMPLEMENT_INSTANCE(INoiseMask, "IEntity")




INoiseMask::INoiseMask()
	: m_NoiseRadius(0.0f), m_NoiseSeverity(0.0f)
{


}
















void INoiseMask::Prop_Serialize() // NONMATCHING: 30/34, retail copies the 2 into v1 for the second nSlayEdPropType store and orders the second call's float arguments differently
{
	IObject::Prop_Serialize();

	__s_INoiseMaskScriptDef.Prop_AddFlt("Noise Radius", m_NoiseRadius, 0, -1.0e38f, 1.0e38f)->nSlayEdPropType = 2;
	__s_INoiseMaskScriptDef.Prop_AddFlt("Noise Severity Multiplier", m_NoiseSeverity, 0, 0.0f, 5.0f)->nSlayEdPropType = 2;
}






bool INoiseMask::Init()
{
	return IObject::Init();
}







void INoiseMask::Trigger()
{
	TGO::NoiseMaskAdd(m_NoiseRadius, this, m_NoiseSeverity);
}





void INoiseMask::UnTrigger()
{
	TGO::NoiseMaskRemove(this);
}
