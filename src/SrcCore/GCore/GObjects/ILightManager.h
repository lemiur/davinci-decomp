#ifndef ILIGHTMANAGER_H
#define ILIGHTMANAGER_H

#include "IObject.h"
#include "InstanceManager.h"
#include "LightTypesDef.h"

class TLightBasis
{
public:
	int m_id;
	float m_intensity;
	TRGB m_color;
	int m_range;
	unsigned int m_flags;
	unsigned int m_mask;
	TVector m_position;

	virtual void Prop_Serialize(TScriptDef* pScriptDef);

















	TLightBasis()
	{
		m_id = -1;
		m_intensity = 1.0f;
		m_color.Set(1.0f, 1.0f, 1.0f);
		m_range = 256;
		m_flags = 0;
		m_mask = -1;
		m_position.Set(0.0f, 0.0f, 0.0f);
	}
};























class ILightManager : public IObject
{
public:
	PROPERTY_RTTI(ILightManager, IObject) virtual bool IsEditorType() const { return false; }
	virtual TScriptDef* GetScriptDef();
	virtual unsigned int GetScriptSize();
	virtual const char* GetScriptName() const;

	ILightManager();
	virtual ~ILightManager();
	virtual bool Init();
	virtual void Prop_Serialize();
	virtual int GetLight(TArray<unsigned int>& dLight);
	void Set(TLightDescriptor* pDst, TLightBasis& src, unsigned int LightHandle);

	static ILightManager* s_pGlobalInstance;
	TArray<TLightBasis> m_dLight;
	TArray<unsigned int> m_dHandle;
};

#endif
