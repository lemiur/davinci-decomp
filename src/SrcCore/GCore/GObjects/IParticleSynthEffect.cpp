#include "IParticleSynthEffect.h"


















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












// UNWRITTEN: char* IParticleSynthEffect::GetScriptName() const { }
// UNWRITTEN: IParticleSynthEffect::IParticleSynthEffect()
// {



















// }



// UNWRITTEN: IParticleSynthEffect::~IParticleSynthEffect()
// {

// }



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








// UNWRITTEN: void IParticleSynthEffect::PostRender(const TGRenderParams&) { }























































// UNWRITTEN: void IParticleSynthEffect::Trigger()
// {






// }



// UNWRITTEN: void IParticleSynthEffect::UnTrigger()
// {






// }



























































































































// UNWRITTEN: void IParticleSynthEffect::Mtx_SetWorld(const TMatrix4& input)
// {










// }
