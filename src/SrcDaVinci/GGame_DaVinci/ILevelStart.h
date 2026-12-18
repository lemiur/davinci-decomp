#ifndef ILEVELSTART_H
#define ILEVELSTART_H
#include "IEntity.h"
class TInstRenderData;



class ILevelStart : public IEntity
{
public:
	ENTITY_RTTI(ILevelStart, IEntity)
	virtual void Prop_Serialize();
	virtual TScriptDef* GetScriptDef();
	virtual unsigned int GetScriptSize();
	virtual const char* GetScriptName() const;
	virtual bool Init();
	virtual void UnTrigger() { }
	virtual void Trigger();
	virtual void SlayEd_QueryDrawInfo(TArray<TInstRenderData*>&);
	TArray<int> m_objectList; // +0x1e0 DWARF: element type not recorded
	ILevelStart();
};

#endif // ILEVELSTART_H
