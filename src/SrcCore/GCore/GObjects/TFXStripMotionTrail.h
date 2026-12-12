#ifndef TFXSTRIPMOTIONTRAIL_H
#define TFXSTRIPMOTIONTRAIL_H

#include "TFXStripInstance.h"















class TFXStripMotionTrailTemplate : public TFXStripTemplate
{
public:
	PROPERTY_RTTI(TFXStripMotionTrailTemplate, TFXStripTemplate)
	virtual void Prop_Serialize(TScriptDef* pDef);
	virtual void Serialize(TArchive& aArchive);
	virtual TFXStripInstance* CreateInstance() const;
	virtual const char* GetStripID() const { return "SMTN"; }












	virtual int GetBindingCount() const { return 2; }
	virtual const char* GetBindingName(int index) const;
	virtual bool SetDefaultBinding(int nIndex, const TVector& vPosition);
	virtual bool GetDefaultBinding(int nIndex, TVector& vPosition) const;
	int m_subsPerFrame;
	unsigned char unk174[0x3c]; // m_velocity, TModVectorAttribute
	TVector m_vDefaultBindOffsets[2];
	TFXStripMotionTrailTemplate();
};





class TFXStripMotionTrail : public TFXStripInstance
{
public:
	PROPERTY_RTTI(TFXStripMotionTrail, TFXStripInstance)
	virtual bool Init(TFXTemplate* pTemplate);
	virtual void Reset();
	virtual int Tick(float elapsed, IGroupEntity* pParent);
	virtual int Render(const TMatrix4& cameraPos, const TMatrix4& objectPos, float fade, const TGRenderParams& params);
	virtual void Trigger();
	virtual void UnTrigger();
	virtual bool GetBinding(int index, TGObjectBind& binding) const;

	virtual bool RequiresFixedTick() const { return true; }
	virtual bool GetBinding(int index, TGObjectBind** pBinding);
	virtual bool SetBinding(int index, const TGObjectBind& binding);
	virtual bool GetEndFrameSegment(TStripSegment& seg) const;
	TFXStripMotionTrailTemplate* m_trailProps;
	bool m_trailing;
	bool m_insertDegenerate;
	TGObjectBind m_srcBind;
	TGObjectBind m_dstBind;
	int m_numPrevSegs;
	TStripSegment m_prevSegs[3];
	void UpdateTrail();

	TFXStripMotionTrail(TFXStripMotionTrailTemplate* pTemplate)
		: TFXStripInstance(pTemplate), m_trailProps(pTemplate)
	{
		m_persistent = true;
		m_cameraFacing = false;
		m_insertDegenerate = false;
		m_numPrevSegs = 0;
	}
};

#endif
