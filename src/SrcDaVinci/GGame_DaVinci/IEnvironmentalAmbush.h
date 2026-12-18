#ifndef IENVIRONMENTALAMBUSH_H
#define IENVIRONMENTALAMBUSH_H
#include "IStatic.h"
#include "GOTypes.h"
class IDirectorInteractive; class ICharacterDaVinci; class TGMAttachment;

enum TAmbushType
{
	AMBUSH_OBELISK,
	AMBUSH_BOOKCASE,
	AMBUSH_Count
};












class IEnvironmentalAmbush : public IStatic
{
public:
	ENTITY_RTTI(IEnvironmentalAmbush, IStatic)
	virtual void Prop_Serialize();
	virtual TScriptDef* GetScriptDef();
	virtual unsigned int GetScriptSize();
	virtual const char* GetScriptName() const;
	virtual bool Init();
	virtual void Tick(const TGTickParams& params);
	virtual void PostRender(const TGRenderParams& params);
	virtual void Event_Bump(const TEventParams_Bump& params, TEventOutput_Bump& output);
	virtual void ActivateAmbush(ICharacterDaVinci* instigator);
	TAmbushType m_ambushType; // +0x3f0
	bool m_AmbushAngle[4]; // +0x3f4
	float m_AmbushRadius; // +0x3f8
	TCollisionBound m_AmbushBound; // +0x400
	int m_capsuleCollisionHandle; // +0x440
	IDirectorInteractive* m_AmbushCine; // +0x444
	ICharacterDaVinci* m_ambusher; // +0x448
	TGMAttachment* m_pivotPoints[4]; // +0x44c
	TString m_envAttackName; // +0x45c
	TArray<ICharacter*> m_victimList; // +0x460 DWARF: element type not recorded
	IEnvironmentalAmbush();
};






class ISingleAnimAmbushObject : public IEnvironmentalAmbush
{
public:
	ENTITY_RTTI(ISingleAnimAmbushObject, IEnvironmentalAmbush)
	virtual void Prop_Serialize();
	virtual TScriptDef* GetScriptDef();
	virtual unsigned int GetScriptSize();
	virtual const char* GetScriptName() const;
	virtual bool Init();
	virtual void ActivateAmbush(ICharacterDaVinci* instigator);
	TString m_cineName; // +0x470
	TIDString m_cineMesh; // +0x474
	ISingleAnimAmbushObject();
};

#endif // IENVIRONMENTALAMBUSH_H
