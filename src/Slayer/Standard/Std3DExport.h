#ifndef STD3DEXPORT_H
#define STD3DEXPORT_H

#include "StdMathQuat.h"
#include "StdDynArray.h"
#include "StdString.h"
#include "StdArchive.h"

// Both camera layouts share the same exported type code. The name is inferred.
enum { EXP_CAMERA = 5 };
// Common archive interface for exported primitives.
class TGExpPrim
{
public:
	virtual int GetType() = 0;
	virtual void Serialize(TArchive& archive) = 0;
	virtual TString GetName() = 0;
};

























































































































































































































































// Compact camera tracks store one rotation and translation per frame.
class TGExpCameraCompact : public TGExpPrim
{
public:
	TString name;
	TArray<TQuat> dWorldRot;
	TArray<TVector> dWorldTrans;
	TArray<float> dFOV;
	// TGExpCameraCompact::GetType
	virtual int GetType() { return EXP_CAMERA; }
	virtual void Serialize(TArchive& archive);

	// TGExpCameraCompact::GetName
	virtual TString GetName() { return name; }
};

TArchive& operator<<(TArchive& archive, TGExpCameraCompact& camera);












// The source camera carries a full world matrix for each frame.
class TGExpCamera : public TGExpPrim
{
public:
	TString name;
	TArray<TMatrix4> dWorldTM;
	TArray<float> dFOV;
	int originalFPS;
	// TGExpCamera::GetType
	virtual int GetType() { return EXP_CAMERA; }
	virtual void Serialize(TArchive& archive);

	// TGExpCamera::GetName
	virtual TString GetName() { return name; }
	void CreateCompactCameraData(TGExpCameraCompact& dst);
};

TArchive& operator<<(TArchive& archive, TGExpCamera& camera);

#endif
