// ILightManager.cpp -- create runtime lights from level data.

#include "ILightManager.h"
#include "GO.h"
#include <limits.h>
ILightManager* ILightManager::s_pGlobalInstance;

enum { LIGHT_MANAGER_FLAG = 0x10 };

#define FX_IMPLEMENT_SCRIPT(Type, Parent) \
	TScriptDefTemplate<Type> __s_##Type##ScriptDef(#Type, #Parent); \
	TScriptDef* Type::GetScriptDef() { return &__s_##Type##ScriptDef; } \
	unsigned int Type::GetScriptSize() { return sizeof(Type); } \
	const char* Type::GetScriptName() const { return #Type; }
















void TLightBasis::Prop_Serialize(TScriptDef* pScriptDef)
{
	pScriptDef->Prop_AddInt("__id", m_id, 0, INT_MIN, INT_MAX);
	pScriptDef->Prop_AddFlt("__intn", m_intensity, 0, -1.0e38f, 1.0e38f);
	pScriptDef->Prop_AddClr("__clr", m_color, 0);
	pScriptDef->Prop_AddInt("__rng", m_range, 0, INT_MIN, INT_MAX);
	pScriptDef->Prop_AddFlt("__x", m_position.x, 0, -1.0e38f, 1.0e38f);
	pScriptDef->Prop_AddFlt("__y", m_position.y, 0, -1.0e38f, 1.0e38f);
	pScriptDef->Prop_AddFlt("__z", m_position.z, 0, -1.0e38f, 1.0e38f);


	pScriptDef->_fl_Prop_AddFlg_Begin("Flags", m_flags, 0, __FILE__, __LINE__)->nSlayEdPropType = 16;
	for (int i = 0; pLightFlagDesc[i]; i++)
		pScriptDef->Prop_AddFlgBit(pLightFlagDesc[i], m_flags, 0, 1 << i);
	pScriptDef->Prop_AddFlg_End();

	pScriptDef->_fl_Prop_AddFlg_Begin("Mask flags", m_mask, 0, __FILE__, __LINE__);
	for (int i = 0; pLightMaskDesc[i]; i++)
		pScriptDef->Prop_AddFlgBit(pLightMaskDesc[i], m_mask, 0, 1 << i);
	pScriptDef->Prop_AddFlg_End();
}



















































FX_IMPLEMENT_SCRIPT(ILightManager, IObject)




ILightManager::ILightManager()
{
	managerFlags |= LIGHT_MANAGER_FLAG;
}


ILightManager::~ILightManager()
{
}


bool ILightManager::Init()
{
	if (!IObject::Init())
		return false;

	s_pGlobalInstance = this;


	m_dHandle.SetLength(m_dLight.Length());
	for (int i = 0; i < m_dLight.Length(); ++i)
	{
		TLightBasis& light = m_dLight[i];
		if (light.m_flags & LIGHT_IGNORE_DYNAMIC)
			continue;

		m_dHandle[i] = TGOLight::Light_Allocate();
		TLightDescriptor* pDst = TGOLight::Light_Get(m_dHandle[i]);

		Set(pDst, light, m_dHandle[i]);
	}



















	m_dLight.Reset();

	return true;
}


void ILightManager::Prop_Serialize()
{
	IObject::Prop_Serialize();
	// QUIRK: retail passes the item limit and the flags the other way round from ILensFlareSlayerManager's (10000, 6).
	__s_ILightManagerScriptDef._fl_Prop_AddGrpList("__lights", m_dLight, 6, 10000, __FILE__, __LINE__);



}


int ILightManager::GetLight(TArray<unsigned int>& dLight)
{
	dLight.Add(m_dHandle);
	return m_dHandle.Length();
}





void ILightManager::Set(TLightDescriptor* pDst, TLightBasis& src, unsigned int LightHandle)
{
	pDst->type = LIGHT_OMNI;
	pDst->stdFlags = src.m_flags;
	pDst->dynFlags = TLightDef::GetDynFlags(src.m_flags);
	pDst->mix = 0;
	pDst->color.Set(1.0f, src.m_color.r, src.m_color.g, src.m_color.b);
	pDst->intensity = src.m_intensity;
	pDst->location = src.m_position;
	pDst->direction.Set(0.0f, 1.0f, 0.0f);
	pDst->range = src.m_range;
	pDst->attenuation = 2;
	pDst->isDynamic = false;
	pDst->bMoveable = false;
	pDst->mask = src.m_mask;
	pDst->pHandle = 0;
	pDst->handle = LightHandle;
	pDst->debugId = src.m_id;
}
