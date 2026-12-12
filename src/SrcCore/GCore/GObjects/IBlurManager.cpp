// IBlurManager.cpp -- smooth motion and focus blur changes.

#include "IBlurManager.h"
#include "StdMathTrig.h"

enum { BLUR_MANAGER_FLAGS = MANAGER_SINGLETON | 0x8, BLUR_TICK_FLAG = 0x400 };


#define FX_IMPLEMENT_SCRIPT(Type, Parent) \
	TScriptDefTemplate<Type> __s_##Type##ScriptDef(#Type, #Parent); \
	TScriptDef* Type::GetScriptDef() { return &__s_##Type##ScriptDef; } \
	unsigned int Type::GetScriptSize() { return sizeof(Type); } \
	const char* Type::GetScriptName() const { return #Type; }







FX_IMPLEMENT_SCRIPT(IBlurManager, IEntity)


IBlurManager::IBlurManager() // NONMATCHING: needs out-of-line constructor in IEntity.h
	: m_motionBlur(0.0f),
	  m_focusBlur(0.0f)

{

	m_intendedMotionBlur = m_intendedFocusBlur = 0.0f;
	managerFlags |= BLUR_MANAGER_FLAGS;

	managerFlags |= BLUR_TICK_FLAG;
}



IBlurManager::~IBlurManager() // NONMATCHING: needs out-of-line destructor in IEntity.h
{
	CleanupSingleton();
}



bool IBlurManager::Init()
{
	return IEntity::Init();
}





void IBlurManager::CleanupSingleton() {}




void IBlurManager::Tick(const TGTickParams&)
{
	m_focusBlur += 0.07f * (m_intendedFocusBlur - m_focusBlur);
	if (m_focusBlur < 0.01f)
		m_focusBlur = 0.0f;
	m_motionBlur += 0.07f * (m_intendedMotionBlur - m_motionBlur);
	if (m_motionBlur < 0.01f)
		m_motionBlur = 0.0f;
}





void IBlurManager::SetMotionBlur(float v, bool instant) // NONMATCHING: MClamp schedules the lower bound after min.s
{
	m_intendedMotionBlur = MClamp(v, 0.1f, 0.9f);

	if (instant)
		m_motionBlur = m_intendedMotionBlur;
}





void IBlurManager::SetFocusBlur(float v, bool instant) // NONMATCHING: MClamp schedules the lower bound after min.s
{
	m_intendedFocusBlur = MClamp(v, 0.1f, 0.9f);

	if (instant)
		m_focusBlur = m_intendedFocusBlur;
}
