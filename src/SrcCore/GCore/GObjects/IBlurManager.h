#ifndef IBLURMANAGER_H
#define IBLURMANAGER_H

#include "IEntity.h"
#include "InstanceManager.h"


















class IBlurManager : public IEntity
{
public:
	PROPERTY_RTTI(IBlurManager, IEntity) virtual bool IsEditorType() const { return false; }
	virtual TScriptDef* GetScriptDef();
	virtual unsigned int GetScriptSize();
	virtual const char* GetScriptName() const;
	IBlurManager();
	virtual ~IBlurManager();
	virtual bool Init();
	virtual void CleanupSingleton();
	virtual void Tick(const TGTickParams&);
	virtual void SetMotionBlur(float v, bool instant);
	virtual void SetFocusBlur(float v, bool instant);
	virtual float GetMotionBlur() { return m_motionBlur; }
	virtual float GetFocusBlur() { return m_focusBlur; }

private:
	float m_motionBlur;
	float m_focusBlur;
	float m_intendedMotionBlur;
	float m_intendedFocusBlur;
};

#endif
