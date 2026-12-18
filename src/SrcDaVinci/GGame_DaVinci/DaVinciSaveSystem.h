#ifndef DAVINCISAVESYSTEM_H
#define DAVINCISAVESYSTEM_H
#include "IEntity.h"



class ISaveLinker : public IEntity
{
public:
	ENTITY_RTTI(ISaveLinker, IEntity)
	virtual void Prop_Serialize();
	virtual TScriptDef* GetScriptDef();
	virtual unsigned int GetScriptSize();
	virtual const char* GetScriptName() const;
	virtual bool Init();
	virtual void SlayEd_QueryDrawInfo(TArray<TInstRenderData*>&);
	TArray<IObject*> m_savedObjects; // +0x1e0 DWARF: element type not recorded; Prop_Serialize registers it as an instance list
	static IObject* DeserializeObject(TArchive& archive);
	static void SerializeObject(IObject* object, TArchive& archive);
	static void SerializeSaveData(TArchive& archive);
	ISaveLinker();
};

#endif // DAVINCISAVESYSTEM_H
