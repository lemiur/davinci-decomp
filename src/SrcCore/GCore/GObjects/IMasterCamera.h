#ifndef IMASTERCAMERA_H
#define IMASTERCAMERA_H

#include "IEntity.h"

class TCCMode;

class IMasterCamera : public IEntity
{
public:
	virtual void AddCameras();
	virtual void Activate();
	virtual void SetCamera(int camera);
	virtual bool IsModeSlayEd();
	virtual void SetCameraMode(int mode);
	virtual unsigned int GetCameraMode();
	virtual unsigned int GetCameraIndex();
	virtual bool IsInFirstPersonMode();
	virtual void AttachTo(int id);
	virtual IObject* GetTarget();
	virtual TCCMode* GetCamera(int CameraIndex);
	virtual TCCMode* GetCurrentCamera();
	virtual void ResetCamera(TVector* dir, bool bSnap, bool bFacePlayer, float resetRate);
	virtual bool GetWallResetDir(TVector&);
	virtual void SetPositionLocked(bool lockStatus);
	virtual bool IsPositionLocked();
	virtual void SetForceMatrix(const TMatrix4& mat);
	virtual void SetForcePosition(const TVector& loc, const TVector& foc);
	virtual unsigned int SetForcePositionOn(bool bOn);
	virtual unsigned int IsPositionForced();
	// Remaining virtual methods and instance members not yet reconstructed.
};

#endif
