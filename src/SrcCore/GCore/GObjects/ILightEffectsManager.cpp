// ILightEffectsManager.cpp -- light effect templates and active instances.

#include "ILightEffectsManager.h"
#include "stdMemory.h"






TLightEffectTemplate::TLightEffectTemplate()
	: m_fBoundingSphere(25.0f)
{

}







void TLightEffectTemplate::Prop_Serialize(TScriptDef* pDef)
{
	pDef->Prop_AddStr("Name", m_strTemplateName, 0);
	TProperty* pPropFloat = pDef->Prop_AddFlt("Bounding Sphere", m_fBoundingSphere, 0, 0.0f, 1.0e38f);
	pPropFloat->nSlayEdPropType = 2;

	pDef->_fl_Prop_AddGrp("Light Effect", m_aLightEffect, 0, __FILE__, __LINE__);
}









TLightEffectInstance::TLightEffectInstance()
	: m_instanceID(INVALID_LIGHT_EFFECT_ID),
	  m_pLightManager(0),
	  m_pObject(0),
	  m_pTemplate(0),
	  m_pAttachment(0),
	  m_boneIndex(-1),
	  m_bUseOffset(false),
	  m_matOffset(true),
	  m_bEnabled(true),
	  m_bGhosted(false),
	  m_state(0),
	  m_pProjectorLight(0),
	  m_timer(0.0f),
	  m_time(0.0f),
	  m_minAlpha(0.0f),
	  m_maxAlpha(1.0f),
	  m_cycleTimer(0.0f),
	  m_halfCycleTime(0.5f)
{

}

// UNWRITTEN: void TLightEffectInstance::Prop_Serialize(TScriptDef* pDef)
// {






// }






















// UNWRITTEN: unsigned char TLightEffectInstance::Init()
// {
//   TArray dLightManagerList;
//   unsigned int i;
//   unsigned int num;
//   TLightEffectTemplate* pLightTemplate;


































// }

















// UNWRITTEN: unsigned char TLightEffectInstance::ChangeTemplate(const TString& TemplateName)
// {
//   TLightEffectTemplate* pTemplate;
//   TLightFan* pFan;
















































// }












































































TLightEffectInfo::TLightEffectInfo()
	: m_pLightManager(0),
	  m_instanceID(INVALID_LIGHT_EFFECT_ID),
	  m_pObject(0)
{

}

// UNWRITTEN: void TLightEffectInfo::Prop_Serialize(TScriptDef* pDef)
// {




// }





























void TLightEffectInfo::Ghost()
{
	if (!m_pLightManager || m_instanceID == INVALID_LIGHT_EFFECT_ID)
		return;


	TLightEffectInstance* pManagerInstance = m_pLightManager->GetInstance(m_instanceID);
	if (pManagerInstance)



		pManagerInstance->Ghost();
}

void TLightEffectInfo::UnGhost()
{
	if (!m_pLightManager || m_instanceID == INVALID_LIGHT_EFFECT_ID)
		return;


	TLightEffectInstance* pManagerInstance = m_pLightManager->GetInstance(m_instanceID);
	if (pManagerInstance)



		pManagerInstance->UnGhost();
}


// UNWRITTEN: unsigned char TLightEffectInfo::Init()
// {
//   TArray dLightManagerList;
//   unsigned int i;
//   unsigned int num;
//   TLightEffectTemplate* pLightTemplate;
//   unsigned char bAdded;










































// }











void TLightEffectInfo::Event_Delete()
{
	if (m_pLightManager)
	{
		m_pLightManager->DeleteInstance(m_instanceID);
		m_pLightManager = 0;
	}
}































































































































#define FX_IMPLEMENT_SCRIPT(Type, Parent) \
	TScriptDefTemplate<Type> __s_##Type##ScriptDef(#Type, #Parent); \
	TScriptDef* Type::GetScriptDef() { return &__s_##Type##ScriptDef; } \
	unsigned int Type::GetScriptSize() { return sizeof(Type); } \
	const char* Type::GetScriptName() const { return #Type; }


FX_IMPLEMENT_SCRIPT(ILightEffectsManager, IEntity)
// UNWRITTEN: ILightEffectsManager::ILightEffectsManager()
// {





// }







































































bool ILightEffectsManager::Init()
{

	for (TLightEffectTemplate* itor = m_dLightEffectTemplates.Begin(), *iEnd = m_dLightEffectTemplates.End(); itor != iEnd; ++itor)
	{
		itor->m_aLightEffect.Init();
	}

	return IEntity::Init();
}

// UNWRITTEN: void ILightEffectsManager::InitInLevel()
// {
//   TLightEffectInstance* itor;
//   TLightEffectInstance* iEnd;






















// }

void ILightEffectsManager::Prop_Serialize()
{
	IObject::Prop_Serialize();

	GetScriptDef()->Prop_AddInt("Template to Render", m_nRenderTemplateIndex, 0, -1, 255)->nSlayEdPropType = 2;
	GetScriptDef()->_fl_Prop_AddGrpList("LightFX Templates", m_dLightEffectTemplates, 250, 0, __FILE__, __LINE__)->nSlayEdPropType = 3;
	GetScriptDef()->_fl_Prop_AddGrpList("LightFX Instances", m_dLightEffectInstances, 250, 0, __FILE__, __LINE__)->nSlayEdPropType = 3;
}

bool ILightEffectsManager::Render_Init(TRenderGameData* pData)
{

	m_defaultRenderSortGroup = 3;


	if (!IEntity::Render_Init(pData))
		return false;

	pData->OrFlags(0x2);

	return true;
}

// UNWRITTEN: void ILightEffectsManager::Tick(const TGTickParams& params)
// {
//   TLightEffectInstance* itor;
//   TLightEffectInstance* iEnd;














// }

// UNWRITTEN: void ILightEffectsManager::PostRender(const TGRenderParams& params)
// {
//   TLightEffectInstance* itor;
//   TLightEffectInstance* iEnd;
//   TMatrix4 tmAttachment;
//   void* hAnim;
//   TLightEffectTemplate* pTemplate;
//   TMatrix4 cam;
//   TVector vSrcPos;
//   TVector vEndPos;





































































































































































// }

TLightEffectTemplate* ILightEffectsManager::GetTemplate(const char* pszTemplateName)
{
	if (!pszTemplateName)
		return 0;

	for (unsigned int i = 0, num = m_dLightEffectTemplates.Length(); i < num; ++i)
	{
		if (!StrICmp(*m_dLightEffectTemplates[i].m_strTemplateName, pszTemplateName))
			return &m_dLightEffectTemplates[i];
	}
	return 0;
}
// UNWRITTEN: TLightEffectInstance* ILightEffectsManager::GetInstance(const unsigned int& instanceID)
TLightEffectInstance* ILightEffectsManager::GetInstance(const unsigned int& instanceID)
{
	if (instanceID == INVALID_LIGHT_EFFECT_ID)
		return 0;


	if (instanceID < m_dLightEffectInstances.Length() && m_dLightEffectInstances[instanceID].m_instanceID == instanceID)
		return &m_dLightEffectInstances[instanceID];

	for (unsigned int i = 0, num = m_dLightEffectInstances.Length(); i < num; ++i)
	{
		if (m_dLightEffectInstances[i].m_instanceID == instanceID)
			return &m_dLightEffectInstances[i];
	}
	return 0;
}
// UNWRITTEN: void ILightEffectsManager::DeleteInstance(const unsigned int& instanceID)
void ILightEffectsManager::DeleteInstance(const unsigned int& instanceID)
{
	if (instanceID == INVALID_LIGHT_EFFECT_ID)
		return;

	for (unsigned int i = 0, num = m_dLightEffectInstances.Length(); i < num; ++i)
	{
		if (m_dLightEffectInstances[i].m_instanceID == instanceID)
		{
			m_dLightEffectInstances[i].m_instanceID = INVALID_LIGHT_EFFECT_ID;
			m_dLightEffectInstances[i].m_bEnabled = false;
			break;
		}
	}
}

// UNWRITTEN: unsigned char ILightEffectsManager::AddInstanceToAttachment(IObject* pObject, const TIDString& AttachmentName, const TString& TemplateName, unsigned int& instanceID)
// {
//   TLightEffectTemplate* pTemplate;
//   TGMAttachment* pAtt;






























// }

// UNWRITTEN: unsigned char ILightEffectsManager::AddInstanceToBone(IObject* pObject, const TIDString& BoneName, const TString& TemplateName, unsigned int& instanceID)
// {
//   TLightEffectTemplate* pTemplate;
//   void* hAnim;
//   short boneIndex;




























// }

// UNWRITTEN: unsigned char ILightEffectsManager::AddInstance(IObject* pObject, const TString& TemplateName, unsigned int& instanceID)
// {
//   TLightEffectTemplate* pTemplate;
























// }

void ILightEffectsManager::Trigger()
{
	SetManagerFlags(managerFlags | 0x100000);
}

void ILightEffectsManager::UnTrigger()
{
	SetManagerFlags(managerFlags & ~0x100000);
}

void ILightEffectsManager::Ghost()
{
	IObject::Ghost();

	for (unsigned int i = 0, num = m_dLightEffectInstances.Length(); i < num; ++i)
	{
		if (m_dLightEffectInstances[i].m_pProjectorLight)
		{
			m_dLightEffectInstances[i].m_pProjectorLight->m_bIsActive = false;
		}
	}

	SetManagerFlags(managerFlags & ~0x100000);
}

void ILightEffectsManager::UnGhost()
{
	IObject::UnGhost();

	SetManagerFlags(managerFlags | 0x100000);
}

// UNWRITTEN: void ILightEffectsManager::FadeOut(const float& time)
// {
//   unsigned int i;
//   unsigned int num;


// }
