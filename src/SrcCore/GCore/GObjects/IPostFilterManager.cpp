// IPostFilterManager.cpp -- CCTV noise and rolling bar settings.

#include "IPostFilterManager.h"




TPostNoiseData::TPostNoiseData()
	: m_bPreCached(false),
	  m_fNoiseScale(1.0f),
	  m_fBarScale(1.0f),
	  m_fBarSpeed(-40.0f)
{



}










#define FX_IMPLEMENT_SCRIPT(Type, Parent) \
	TScriptDefTemplate<Type> __s_##Type##ScriptDef(#Type, #Parent); \
	TScriptDef* Type::GetScriptDef() { return &__s_##Type##ScriptDef; } \
	unsigned int Type::GetScriptSize() { return sizeof(Type); } \
	const char* Type::GetScriptName() const { return #Type; }
























// UNWRITTEN: void TPostNoiseData::Prop_Serialize(TScriptDef* pDef)
// {






// }

































FX_IMPLEMENT_SCRIPT(IPostFilterManager, IEntity)
// UNWRITTEN: IPostFilterManager::IPostFilterManager()
// {


// }

// UNWRITTEN: IPostFilterManager::~IPostFilterManager()
// {

// }


bool IPostFilterManager::Init()
{
	return IEntity::Init();
}



// UNWRITTEN: void IPostFilterManager::InitInLevel()
// {







// }

// UNWRITTEN: void IPostFilterManager::Tick(const TGTickParams&)
// {










// }





















// UNWRITTEN: void IPostFilterManager::Noise_Push(const TPostNoiseData& aPostNoiseData, bool bEnable)
// {






// }
