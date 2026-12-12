#ifndef ISTRIPFX_H
#define ISTRIPFX_H

#include "IEntity.h"
#include "InstanceManager.h"

class TFXStripInstance;
class TFXStripTemplate;













class IStripFX : public IEntity
{
public:
	PROPERTY_RTTI(IStripFX, IEntity) virtual bool IsEditorType() const { return false; }
	virtual TScriptDef* GetScriptDef();
	virtual unsigned int GetScriptSize();
	virtual const char* GetScriptName() const;
	virtual ~IStripFX();
	virtual bool Init();
	virtual void Trigger();
	virtual void UnTrigger();
	virtual void Tick(const TGTickParams& params);
	virtual void FixedTick(const TGTickParams& params);
	virtual void Render(const TGRenderParams& params);
	virtual void PostRender(const TGRenderParams&);
	virtual void Event_Delete();
	virtual void Object_Remove();
	virtual bool Render_Init(TRenderGameData* pData);
	virtual void DumpData();
	TFXStripTemplate* m_pTemplate;
	TFXStripInstance* m_pInstance;
	static IStripFX* Spawn(TFXStripTemplate* pTemplate);
	static IStripFX* SpawnBegin(TFXStripTemplate* pTemplate);
	static bool PreCache(const char* texturePath, int frames);
	IStripFX();
};

#endif
