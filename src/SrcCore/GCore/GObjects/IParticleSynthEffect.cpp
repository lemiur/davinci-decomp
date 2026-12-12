#include "IParticleSynthEffect.h"
#define FX_IMPLEMENT_SCRIPT(Type, Parent) \
	TScriptDefTemplate<Type> __s_##Type##ScriptDef(#Type, #Parent); \
	TScriptDef* Type::GetScriptDef() { return &__s_##Type##ScriptDef; } \
	unsigned int Type::GetScriptSize() { return sizeof(Type); } \
	const char* Type::GetScriptName() const { return #Type; }













// UNWRITTEN: void TFXKeyTrait::Prop_Serialize(TScriptDef* pScriptDef)
// {

// }



// UNWRITTEN: void TFXFileTrait::Prop_Serialize(TScriptDef* pScriptDef)
// {

// }



TFXDataController::TFXDataController()
{
	SetTrait(FX_TRAIT_KEY);
}



TFXDataController::~TFXDataController()
{
	SetTrait(-1);
}


















// UNWRITTEN: void TFXDataController::Prop_Serialize(TScriptDef* pScriptDef)
// {




// }



void TFXDataController::SetTrait(unsigned int trait)
{
	switch (m_nTrait) {
	case FX_TRAIT_KEY: delete static_cast<TFXKeyTrait*>(m_pData); m_pData = 0; break;
	case FX_TRAIT_FILE: delete static_cast<TFXFileTrait*>(m_pData); m_pData = 0; break;
	default: m_pData = 0; break; }

	m_nTrait = trait; switch (m_nTrait) {
	case FX_TRAIT_KEY: m_pData = new TFXKeyTrait; break;
	case FX_TRAIT_FILE: m_pData = new TFXFileTrait; break;
	default: m_pData = 0; break; }
}












FX_IMPLEMENT_SCRIPT(IParticleSynthEffect, IFXGroup)
IParticleSynthEffect::IParticleSynthEffect() // NONMATCHING: needs TAudioObject in NewAudio.h
	: m_ghostWhenInactive(true),
	  m_glowEffect(false),
	  m_pChildOf(0),
	  m_localParentOffset(0, 0, 0),
	  m_triggered(false),
	  m_pFX(0),
	  m_pAttachment(0),
	  m_selected(false),
	  m_loaded(false),
	  m_triggerOnlyEffect(false),
	  m_hasLocalParentOffset(false),
	  m_effectActiveCheckDelay(0.5f)
{


	managerFlags |= 0x400081;




}



IParticleSynthEffect::~IParticleSynthEffect() // NONMATCHING: needs TAudioObject in NewAudio.h
{
	IFXHandleManager::ReleaseHandle(m_pFX, false);
}



// UNWRITTEN: void IParticleSynthEffect::Prop_Serialize()
// {


















// }



// UNWRITTEN: unsigned char IParticleSynthEffect::Init()
// {
//   TFXGroupTemplate* pTemplate;
//   int i;
//   int len;
//   TFXEventMapper* pMapper;









































// }



// UNWRITTEN: void IParticleSynthEffect::InitInLevel()
// {






















// }



// UNWRITTEN: void IParticleSynthEffect::Render(const TGRenderParams& params)
// {



















// }








void IParticleSynthEffect::PostRender(const TGRenderParams&) {}























































// UNWRITTEN: void IParticleSynthEffect::Trigger()
// {






// }



// UNWRITTEN: void IParticleSynthEffect::UnTrigger()
// {






// }



























































































































void IParticleSynthEffect::Mtx_SetWorld(const TMatrix4& input)
{



	IFXGroup::Mtx_SetWorld(input);
	m_bPositionDirty = true;
	if (!m_bPlaced)
	{
		UpdateLastPosition();
		m_bPlaced = true;
	}
}
