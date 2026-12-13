// IDynamicProjector.cpp -- projected lights and their animation controls.

#include "IDynamicProjector.h"
#include "GO.h"

#define FX_IMPLEMENT_SCRIPT(Type, Parent) \
	TScriptDefTemplate<Type> __s_##Type##ScriptDef(#Type, #Parent); \
	TScriptDef* Type::GetScriptDef() { return &__s_##Type##ScriptDef; } \
	unsigned int Type::GetScriptSize() { return sizeof(Type); } \
	const char* Type::GetScriptName() const { return #Type; }

#define PROJECTOR_IMPLEMENT_SCRIPT(Type, Parent) \
	FX_IMPLEMENT_SCRIPT(Type, Parent) \
	TScriptDef* Type::GetClassScriptDef() { return &__s_##Type##ScriptDef; }

enum { PROJECTOR_TICK = 0x8 };

























PROJECTOR_IMPLEMENT_SCRIPT(IDynamicProjector, IEntity)

IDynamicProjector::IDynamicProjector() // NONMATCHING: needs out-of-line constructor in IEntity.h
{
	managerFlags |= PROJECTOR_TICK;

	m_fovInDegrees = 60.0f;
	m_aProjProps.m_fWidth = 100.0f;
	m_aProjProps.m_fAspectRatio = 1.0f;
	m_aProjProps.m_bIsStatic = true;
	m_aProjProps.m_bIsBoundSector = true;

	m_pLight = 0;

	m_aProjProps.m_fNearDistance = 1.0f;
	m_aProjProps.m_fFarDistance = 300.0f;

	m_attenuateNear = 1.0f;
	m_attenuateFar = 300.0f;
	m_bAttenuate = true;

	m_offset.Set(0.0f, 0.0f, 0.0f);

	m_textureName = "g_cinema4d_searchlight";

	m_bConsiderShadow = true;

	Ghost();
}
IDynamicProjector::~IDynamicProjector() // NONMATCHING: needs out-of-line destructor in IEntity.h
{
}
// UNWRITTEN: unsigned char IDynamicProjector::Init()
// {
//   TMatrix4 world;


























// }
void IDynamicProjector::Ghost()
{
	IEntity::Ghost();

	if (m_pLight)
		m_pLight->m_bIsActive = false;
}
void IDynamicProjector::UnGhost()
{
	IEntity::UnGhost();

	if (m_pLight)
		m_pLight->m_bIsActive = true;
}
void IDynamicProjector::Trigger()
{
	IEntity::Trigger();

	if (m_pLight)
		m_pLight->m_bIsActive = true;
}
void IDynamicProjector::UnTrigger()
{
	IEntity::UnTrigger();

	if (m_pLight)
		m_pLight->m_bIsActive = false;
}
void IDynamicProjector::Tick(const TGTickParams& params) // NONMATCHING: offset vector and translation addresses scheduled in reverse order
{


	IEntity::Tick(params);


	TMatrix4 world = Mtx_GetWorld();
	world.rl += m_offset;
	m_pLight->SetWorldMatrix(world);
	m_pLight->UpdateProjector(TGO::GetCamera()->Mtx_GetWorld());
}







// UNWRITTEN: void IDynamicProjector::Prop_Serialize()
// {























// }
























































































































































FX_IMPLEMENT_SCRIPT(IDynamicProjectorEffect, IEntity)
IDynamicProjectorEffect::IDynamicProjectorEffect() : m_projector(0) // NONMATCHING: needs out-of-line constructor in IEntity.h
{
}

bool IDynamicProjectorEffect::Init()
{
	Ghost();

	if (!IEntity::Init())
		return false;



	if (!m_projector)
		return false;

	return true;

}

// UNWRITTEN: void IDynamicProjectorEffect::Prop_Serialize()
// {


// }







void IDynamicProjectorEffect::SlayEd_QueryDrawInfo(TArray<TInstRenderData*>&) {}

FX_IMPLEMENT_SCRIPT(IDynamicProjectorEffectChangeColor, IDynamicProjectorEffect)
IDynamicProjectorEffectChangeColor::IDynamicProjectorEffectChangeColor() : m_startColor(0.0f, 0.0f, 0.0f), m_endColor(0.0f, 0.0f, 0.0f), m_time(1.0f), m_elapsed(0.0f), m_triggerWhenDone(0) {

	managerFlags |= PROJECTOR_TICK;
	Sleep_Allow(false);
}

// UNWRITTEN: void IDynamicProjectorEffectChangeColor::Prop_Serialize()
// {




// }







void IDynamicProjectorEffectChangeColor::SlayEd_QueryDrawInfo(TArray<TInstRenderData*>&) {}

// UNWRITTEN: void IDynamicProjectorEffectChangeColor::Tick(const TGTickParams& params)
// {
//   float t;











// }

void IDynamicProjectorEffectChangeColor::Trigger()
{
	UnGhost();
	m_elapsed = 0.0f;
	m_startColor = m_projector->m_aProjProps.m_rgbColor;
}

void IDynamicProjectorEffectChangeColor::UnTrigger()
{
	Ghost();
}

FX_IMPLEMENT_SCRIPT(IDynamicProjectorEffectPulseColor, IDynamicProjectorEffect)
// UNWRITTEN: IDynamicProjectorEffectPulseColor::IDynamicProjectorEffectPulseColor() {



// }

// UNWRITTEN: void IDynamicProjectorEffectPulseColor::Prop_Serialize()
// {




// }

// UNWRITTEN: void IDynamicProjectorEffectPulseColor::Tick(const TGTickParams& params)
// {
//   float t;










// }

void IDynamicProjectorEffectPulseColor::Trigger()
{
	UnGhost();
	m_elapsed = 0.0f;
	m_startColor = m_projector->m_aProjProps.m_rgbColor;
}

void IDynamicProjectorEffectPulseColor::UnTrigger()
{
	Ghost();
}

PROJECTOR_IMPLEMENT_SCRIPT(IDynamicProjectorEffectFlicker, IDynamicProjectorEffect)
// UNWRITTEN: IDynamicProjectorEffectFlicker::IDynamicProjectorEffectFlicker() {



// }

// UNWRITTEN: void IDynamicProjectorEffectFlicker::Prop_Serialize()
// {








// }

bool IDynamicProjectorEffectFlicker::Init()
{
	return IDynamicProjectorEffect::Init();



}

// UNWRITTEN: void IDynamicProjectorEffectFlicker::Tick(const TGTickParams& params)
// {
//   TRGB color;
//   TMatrix4 world;
































// }

void IDynamicProjectorEffectFlicker::Trigger()
{
	m_originalColor = m_projector->m_aProjProps.m_rgbColor;
	m_originalPosition = m_projector->Mtx_GetWorld().rl;
	UnGhost();
	m_projector->UnGhost();
	m_time = TGO::RandInRange(m_onDurationMin, m_onDurationMax);
	m_elapsed = 0.0f;
	m_on = true;
}

void IDynamicProjectorEffectFlicker::UnTrigger()
{
	Ghost();
	m_projector->SetColor(m_originalColor);
}
