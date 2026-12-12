#ifndef ICAMERACONTROL_H
#define ICAMERACONTROL_H

#include "IEntity.h"
#include "TCameraInterp.h"

class ICameraControl;

class TCamData : public TCameraPFFR
{
public:
	float m_elapsed;
	bool m_firstPerson;
	IObject* m_firstPersonFocus;
};

class TControlInput
{
public:
	bool m_bUsingMouse;
	TVector m_moveInput;
	TVector2 m_rotInput;
	TVector2 m_fovZoom;
};

class TCameraControlBlender
{
public:
	bool m_bActive;
	bool m_bCacheActive;
	float m_elapsed;
	TInterpTime m_time;
	TCamData m_cache;
	ICameraControl* m_from;
	ICameraControl* m_to;
};

enum EFED_TYPE {};

class TFullscreenEffectData
{
public:
	EFED_TYPE m_type;
	enum { } m_dir;
	float m_duration;
	TString m_EffectName;
};

class TFullscreenEffect
{
public:
	bool m_bActive;
	float m_elapsed;
	TFullscreenEffectData m_data;
};

class ICameraControlManager : public IEntity
{
public:
	ICameraControlManager();
	static void SetCameraControlManager(ICameraControlManager* pManager) { m_pSingleton = pManager; }
	static ICameraControlManager* GetCameraControlManager() { return m_pSingleton; }
	// Virtual overrides not yet reconstructed.

private:
	static ICameraControlManager* m_pSingleton;
	TCamData m_camData;
	TControlInput m_controlInput;
	TArray<ICameraControl*> m_dActiveCameras;
	TArray<ICameraControl*> m_dDefaultCameras;
	ICameraControl* m_pDefaultCamera;
	TCameraControlBlender m_blender;
	TFullscreenEffect m_effect;
	float m_inputSmoothing;
	bool mPendingUnTrigger;
	const char* mPendingUnTriggerName;
	ICameraControl* mPendingUnTriggerCamera;
	bool m_wasFirstPerson;
	IObject* m_pOldFocus;
	ICameraControl* m_pOldCamera;
};

#endif
