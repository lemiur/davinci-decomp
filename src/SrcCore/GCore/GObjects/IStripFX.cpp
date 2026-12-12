// IStripFX.cpp -- game object interface to strip effects.

#include "IStripFX.h"

#define FX_IMPLEMENT_SCRIPT(Type, Parent) \
	TScriptDefTemplate<Type> __s_##Type##ScriptDef(#Type, #Parent); \
	TScriptDef* Type::GetScriptDef() { return &__s_##Type##ScriptDef; } \
	unsigned int Type::GetScriptSize() { return sizeof(Type); } \
	const char* Type::GetScriptName() const { return #Type; }









FX_IMPLEMENT_SCRIPT(IStripFX, IEntity)
// UNWRITTEN: IStripFX::IStripFX()
// {









// }



IStripFX::~IStripFX() // NONMATCHING: needs out-of-line destructor in IEntity.h
{
	DumpData();
}



void IStripFX::Event_Delete()
{
	IEntity::Event_Delete();
	DumpData();
}



void IStripFX::Object_Remove()
{
	IEntity::Object_Remove();
	DumpData();
}



void IStripFX::DumpData() // NONMATCHING: needs TModAttribute in TModAttribute.h for strip template destruction
{
	if (m_pInstance)
		delete m_pInstance;
	m_pInstance = 0;
	if (m_pTemplate)
		delete m_pTemplate;
	m_pTemplate = 0;
}



// UNWRITTEN: unsigned char IStripFX::Init()
// {










// }



// UNWRITTEN: void IStripFX::Tick(const TGTickParams& params)
// {



// }



// UNWRITTEN: void IStripFX::FixedTick(const TGTickParams& params)
// {



// }



void IStripFX::Render(const TGRenderParams& params)
{
	if (m_waitingForDeletion || m_isDeathInitiated || !m_pInstance)
		return;


	m_pInstance->Render(m4Identity, m4Identity, 0.0f, params);
}






void IStripFX::PostRender(const TGRenderParams&) {}



bool IStripFX::Render_Init(TRenderGameData* pData)
{
	if (!IEntity::Render_Init(pData))
		return false;

	pData->OrFlags(0x2);
	return true;
}



void IStripFX::Trigger()
{
	if (m_pInstance)
		m_pInstance->Trigger();
}



void IStripFX::UnTrigger()
{
	if (m_pInstance)
		m_pInstance->UnTrigger();
}



// UNWRITTEN: /* static */ unsigned char IStripFX::PreCache(const char* texturePath, int frames)
// {
//   int i;
//   TString texture;






















// }



// UNWRITTEN: /* static */ IStripFX* IStripFX::SpawnBegin(TFXStripTemplate* pTemplate)
// {
//   IStripFX* pStripFX;






// }



// UNWRITTEN: /* static */ IStripFX* IStripFX::Spawn(TFXStripTemplate* pTemplate)
// {
//   IStripFX* pStripFX;








// }
