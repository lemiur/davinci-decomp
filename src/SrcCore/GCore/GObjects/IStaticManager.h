#ifndef ISTATICMANAGER_H
#define ISTATICMANAGER_H
#include "IObject.h"
#include "TStaticManager.h"

class IStaticManager : public IObject
{
public:
	IStaticManager();
	virtual ~IStaticManager();
	virtual TScriptDef* GetScriptDef();
	virtual unsigned int GetScriptSize();
	virtual const char* GetScriptName() const;






	PROPERTY_RTTI(IStaticManager, IObject) virtual bool IsEditorType() const { return false; }
	virtual bool Init();
	virtual void Tick(const TGTickParams& params);
	virtual void Render(const TGRenderParams&);
	virtual void RenderAsSectorManager(int iSector, bool alphaMode, bool isFinalSector, float fTimeElapsed);
	virtual void Event_TakeDamage(TEventParams_TakeDamage& params);
	virtual void Event_Bump(const TEventParams_Bump&, TEventOutput_Bump&);
	virtual void Prop_Serialize();

	static int s_staticManagerDisplayLevel;
	TStaticManager m_manager;
	int m_exportTimeStaticCount;
	int m_ep3HackMission7;
};
#endif
