#ifndef TFXTEMPLATE_H
#define TFXTEMPLATE_H

#include "TProperty.h"
#include "StdString.h"

class TScriptDef;
class TArchive;
class TFileName;

enum TFXType
{
	FX_PARTICLE = 1,
	FX_MESH = 2,
	FX_STRIP = 3
};





class TFXTemplate : public TRTTI
{
public:
	PROPERTY_RTTI(TFXTemplate, TRTTI)
	virtual void Copy(const TFXTemplate& aSource);
	virtual TFXType GetType() const = 0;
	virtual const char* GetName() const = 0;
	virtual void SetName(const char* name) = 0;
	virtual bool IsNamed(const char* name) const = 0;
	virtual bool PreCache() = 0;
	virtual void Prop_Serialize(TScriptDef* pDef) = 0;
	virtual void Serialize(TArchive& aArchive) = 0;
	virtual TString toString() const;
	bool m_bLoaded;
	bool m_bModified;
	static void Setup();
	void SetLoaded(bool bLoaded);
	TFXTemplate& operator=(const TFXTemplate& aSource);
	TFXTemplate();
};

#endif
