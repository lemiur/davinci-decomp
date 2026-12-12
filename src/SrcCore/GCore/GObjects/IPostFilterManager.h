#ifndef IPOSTFILTERMANAGER_H
#define IPOSTFILTERMANAGER_H

#include "StdString.h"
#include "IEntity.h"
#include "InstanceManager.h"

class TScriptDef;
class IPostFilterManager;

class TPostNoiseData
{
public:
	bool m_bPreCached;
	void* m_hndNoiseTexture;
	void* m_hndBarTexture;
	TString m_strNoiseTexture;
	float m_fNoiseScale;
	TString m_strBarTexture;
	float m_fBarScale;
	float m_fBarSpeed;
	void Prop_Serialize(TScriptDef* pDef);
	TPostNoiseData();
};













































class IPostFilterManager : public IEntity
{
public:
	PROPERTY_RTTI(IPostFilterManager, IEntity) virtual bool IsEditorType() const { return true; }
	virtual TScriptDef* GetScriptDef();
	virtual unsigned int GetScriptSize();
	virtual const char* GetScriptName() const;
	virtual ~IPostFilterManager();
	virtual bool Init();
	virtual void Tick(const TGTickParams&);
	virtual void InitInLevel();
	bool m_bNoiseEnabled;
	unsigned char unk1E4[8]; // m_llCCTVNoise needs TSList<TPostNoiseData> in StdList.h
	TPostNoiseData m_anActiveNoiseData;
	void Noise_Push(const TPostNoiseData& aPostNoiseData, bool bEnable);
	IPostFilterManager();
};

#endif
