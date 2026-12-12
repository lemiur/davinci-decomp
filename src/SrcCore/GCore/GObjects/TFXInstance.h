#ifndef TFXINSTANCE_H
#define TFXINSTANCE_H

#include "TFXTemplate.h"
#include "stdmatrixlist.h"

class IGroupEntity;
class TGRenderParams;










class TFXInstance : public TRTTI
{
public:
	PROPERTY_RTTI(TFXInstance, TRTTI)

	TFXInstance();
	virtual ~TFXInstance();
	void SetParent(IGroupEntity* pParent);
	bool UpdateState(float fTimeElapsed);
	void Cleanup();

	virtual TFXType GetType() const = 0;
	virtual bool Init(TFXTemplate* pTemplate) = 0;
	virtual bool SetTemplate(TFXTemplate* pTemplate);
	virtual void Reset();
















	void SetScale(float scale)
	{
		m_fScale = scale;
		m_bPropUpdated = true;
	}

	void SetOffset(TMatrix4* offset)
	{
		m_ptmOffset = offset;
		m_bPropUpdated = true;
	}



















	virtual void SetRenderOptions(unsigned int) {}
	virtual void ChangeState(unsigned char aState, float fTimeToChange);
	virtual void Finish(float fTimeToFinish);
	virtual bool IsFinished() const;
	virtual bool IsActive() const = 0;



	virtual void FreeDependents() {}
	virtual int Tick(float elapsed, IGroupEntity* pParent);
	virtual int Render(const TMatrix4& cameraPos, const TMatrix4& world, float elapsed, const TGRenderParams& params) = 0;
	virtual TString toString() const;












	TFXTemplate* GetTemplate() const { return m_pTemplate; }

	TFXTemplate* m_pTemplate;
	TMatrix4* m_ptmOffset;
	IGroupEntity* m_pParentEntity;
	TMatrix4* m_ptmActive;
	TMatrix4List::TMatrix4Data* m_ptmFrozen;
	unsigned char m_aCurrentState;
	unsigned char m_aNextState;
	float m_fNextStateTime;
	float m_fScale;
	float m_fTimeToFreeze;
	bool m_bPropUpdated;
	unsigned short m_sPrevIndex;
	unsigned short m_sNextIndex;
};

#endif
