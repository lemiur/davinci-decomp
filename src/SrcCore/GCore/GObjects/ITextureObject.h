#ifndef ITEXTUREOBJECT_H
#define ITEXTUREOBJECT_H
#include "IEntity.h"
#include "InstanceManager.h"
class TCSGLocalSolidProperties : public TControllerItemInterface<TCSGLocalSolidProperties>
{
public:
	TCSGLocalSolidProperties() : aCollideFlags(0xffffffff) {}
	void Prop_Serialize(TScriptDef* pScriptDef);
	unsigned int aCollideFlags; // what a solid local CSG brush collides with, all of it by default
};

// TCSGLocalTypeController -- a local CSG brush is solid (0) or not (1).
class TCSGLocalTypeController : public TControllerInterface<unsigned int, TCSGLocalSolidProperties>
{
public:
	TCSGLocalTypeController() { SetTrait(0); }
	~TCSGLocalTypeController() { SetTrait(-1); }
	void SetTrait(unsigned int nTrait);
	void Prop_Add(TScriptDef* pScriptDef);
};

class TCSGLocalProperties : public TControllerItemInterface<TCSGLocalProperties>
{
public:
	TCSGLocalTypeController aLocalTypeController;
	void Prop_Serialize(TScriptDef* pScriptDef);
};

// TCSGModeController -- a CSG brush adds (0), subtracts (1) or is local (2).
class TCSGModeController : public TControllerInterface<unsigned int, TCSGLocalProperties>
{
public:
	TCSGModeController() { SetTrait(0); }
	~TCSGModeController() { SetTrait(-1); }
	void SetTrait(unsigned int nTrait);
	void Prop_Add(TScriptDef* pScriptDef);
};
inline void TCSGLocalSolidProperties::Prop_Serialize(TScriptDef* pScriptDef)
{
	pScriptDef->_fl_Prop_AddFlg_Begin("CollideFlags", aCollideFlags, 0, __FILE__, __LINE__);
	pScriptDef->Prop_AddFlgBit("CollWthPlayer", aCollideFlags, 0, 0x1);
	pScriptDef->Prop_AddFlgBit("CollWthScene", aCollideFlags, 0, 0x2);
	pScriptDef->Prop_AddFlgBit("CollWthMeshes", aCollideFlags, 0, 0x4);
	pScriptDef->Prop_AddFlgBit("CollApplyGrav", aCollideFlags, 0, 0x8);
	pScriptDef->Prop_AddFlg_End();
}

inline void TCSGLocalTypeController::SetTrait(unsigned int nTrait)
{
	switch (m_nTrait) {
	case 0: TCSGLocalSolidProperties::Destructor(m_pData); m_pData = 0; break;
	case 1: m_pData = 0; break;
	default: m_pData = 0; break;
	}
	m_nTrait = nTrait; switch (m_nTrait) {
	case 0: m_pData = TCSGLocalSolidProperties::Constructor(); break;
	case 1: m_pData = 0; break;
	default: m_pData = 0; break; }
}








inline void TCSGLocalTypeController::Prop_Add(TScriptDef* pScriptDef)
{
	TCSGLocalSolidProperties aSolidProperties;
	pScriptDef->_fl_Prop_Controller_Begin("Type", *GetController(), 0, __FILE__, __LINE__);
	pScriptDef->_fl_Prop_Controller_Add("Solid", aSolidProperties, __FILE__, __LINE__);
	pScriptDef->Prop_Controller_AddNull("Non-solid");
	pScriptDef->Prop_Controller_End();
}



















inline void TCSGLocalProperties::Prop_Serialize(TScriptDef* pScriptDef)
{
	aLocalTypeController.Prop_Add(pScriptDef);
}






















inline void TCSGModeController::Prop_Add(TScriptDef* pScriptDef)
{
	TCSGLocalProperties aLocalProperties;
	pScriptDef->_fl_Prop_Controller_Begin("CSG Mode", *GetController(), 8, __FILE__, __LINE__)->nSlayEdPropType = 2;
	pScriptDef->Prop_Controller_AddNull("Add");
	pScriptDef->Prop_Controller_AddNull("Subtract");
	pScriptDef->_fl_Prop_Controller_Add("Local", aLocalProperties, __FILE__, __LINE__);
	pScriptDef->Prop_Controller_End();
}

inline void TCSGModeController::SetTrait(unsigned int nTrait)
{
	switch (m_nTrait) {
	case 0: m_pData = 0; break;
	case 1: m_pData = 0; break;
	case 2: TCSGLocalProperties::Destructor(m_pData); m_pData = 0; break;
	default: m_pData = 0; break;
	}
	m_nTrait = nTrait; switch (m_nTrait) {
	case 0: m_pData = 0; break;
	case 1: m_pData = 0; break;
	case 2: m_pData = TCSGLocalProperties::Constructor(); break;
	default: m_pData = 0; break; }
}




class ITextureObject : public IObject
{
public:
	INSTANCE_RTTI(ITextureObject, IObject)
	virtual void Prop_Serialize();
	virtual TScriptDef* GetScriptDef();
	virtual unsigned int GetScriptSize();
	virtual const char* GetScriptName() const;
	virtual ~ITextureObject();
	TCSGModeController aCsgMode; // +0x1d0
	bool faceOptimize; // +0x1d8
	ITextureObject();
};

#endif
