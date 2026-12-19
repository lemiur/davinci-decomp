#ifndef IEVENTDIALOGUE_H
#define IEVENTDIALOGUE_H
#include "IEntity.h"













// Only what the cutscenes reach is declared; the rest of the class is not yet.
class IEventDialogue : public IEntity
{
public:
	static TScriptDef* GetClassScriptDef();
	ENTITY_RTTI(IEventDialogue, IEntity)

	IObject* m_pObject; // +0x1e0
};

#endif
