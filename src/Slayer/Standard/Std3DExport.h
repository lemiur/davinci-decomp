#ifndef STD3DEXPORT_H
#define STD3DEXPORT_H

#include "StdMathQuat.h"
#include "StdDynArray.h"
#include "StdString.h"
#include "StdArchive.h"

TArchive& operator<<(TArchive& archive, TString& str);
template<class T> TArchive& operator<<(TArchive& archive, TArray<T>& array);

class TGExpPrim
{
public:
	virtual int GetType() = 0;
	virtual void Serialize(TArchive& archive) = 0;
	virtual TString GetName() = 0;
};


























































































































































































































































class TGExpCameraCompact : public TGExpPrim
{
public:
	TString name;
	TArray<TQuat> dWorldRot;
	TArray<TVector> dWorldTrans;
	TArray<float> dFOV;

	virtual int GetType() { return 5; }
	virtual void Serialize(TArchive& archive);


	virtual TString GetName() { return name; } // NONMATCHING: needs TString copy constructor in StdString.h
};

TArchive& operator<<(TArchive& archive, TGExpCameraCompact& camera);













class TGExpCamera : public TGExpPrim
{
public:
	TString name;
	TArray<TMatrix4> dWorldTM;
	TArray<float> dFOV;
	int originalFPS;

	virtual int GetType() { return 5; }
	virtual void Serialize(TArchive& archive);


	virtual TString GetName() { return name; } // NONMATCHING: needs TString copy constructor in StdString.h
	void CreateCompactCameraData(TGExpCameraCompact& dst);
};

TArchive& operator<<(TArchive& archive, TGExpCamera& camera);

#endif
