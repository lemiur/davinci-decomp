#ifndef TFXMESHINSTANCE_H
#define TFXMESHINSTANCE_H

#include "TFXInstance.h"
#include "StdColor.h"

class IGroupEntity;


// TFXMeshInstance -- One playing mesh effect: its template's mesh drawn at m_tmObject, scaled, tinted and
// distorted. TFXMeshInstance.cpp is unwritten.

class TFXMeshInstance : public TFXInstance
{
public:
	PROPERTY_RTTI(TFXMeshInstance, TFXInstance)
	virtual ~TFXMeshInstance();
	virtual bool Init(TFXTemplate* pTemplate);
	virtual bool SetTemplate(TFXTemplate* pTemplate);
	virtual void Reset();
	virtual void SetRenderOptions(unsigned int nOptions);
	virtual void ChangeState(unsigned char aState, float fTimeToChange);
	virtual void Finish(float fTimeToFinish);
	virtual bool IsFinished() const;
	virtual bool IsActive() const;
	virtual int Tick(float fTimeElapsed, IGroupEntity* pParent);
	virtual int Render(const TMatrix4& tmObject, const TMatrix4& tmCamera, float fFade, const TGRenderParams& params);
	virtual TString toString() const;
	TFXMeshInstance();


	virtual TFXType GetType() const { return FXMESH; }

	TMatrix4 m_tmObject;
	TVector m_vScale;
	TRGBA m_aColor;
	float m_fDistortion;
	IGroupEntity* m_pParentEntity;
	TVector2 m_vTextureUV;
	float m_fAge;
};

#endif
