#ifndef AIDATA_H
#define AIDATA_H

#include "Controller.h"

class TAIControllerInfo : public TControllerInterface<unsigned int, TAIBaseControllerInfo>
{
public:
	void SetData(unsigned int Trait, TAIBaseControllerInfo* pInfo);
};

enum
{
	AI_CONTROLLER_NONE,
	AI_CONTROLLER_PURSUE,
	AI_CONTROLLER_ATTACK,
	AI_CONTROLLER_IDLE,
	AI_CONTROLLER_PATROL,
	AI_CONTROLLER_ROAM,
	AI_CONTROLLER_STALK,
	AI_CONTROLLER_WALL,
	AI_CONTROLLER_GOTO,
	AI_CONTROLLER_GIVEITEM,
	AI_CONTROLLER_INTERACTION,
	AI_CONTROLLER_RETREAT,
	AI_CONTROLLER_PICKUP,
	AI_CONTROLLER_COVERPOINT,
	AI_CONTROLLER_FOLLOW,
	AI_CONTROLLER_RUNAWAY
};

class TArchive; class TScriptDef; class ICharacter;

// TAIData -- A character's AI settings (size 0x2d4). Only the vtable and the owner are declared so far;
// the span stands for the recorded members m_AIClassName (+0x0) through the flags at +0x2c8..+0x2ca.
class TAIData
{
public:
	unsigned char unk0[0x2cc];
	virtual void SerializeProperties(TArchive& archive);
	virtual void Prop_Serialize(TScriptDef* scriptDef);
	virtual bool Init();
	ICharacter* m_pOwner; // +0x2d0
};

#endif
