#ifndef TFXSTRIPWAVEFORM_H
#define TFXSTRIPWAVEFORM_H

#include "TFXStripInstance.h"















class TFXStripWaveFormTemplate : public TFXStripTemplate
{
public:
	PROPERTY_RTTI(TFXStripWaveFormTemplate, TFXStripTemplate)
	virtual void Prop_Serialize(TScriptDef* pDef);
	virtual void Serialize(TArchive& aArchive);
	virtual TFXStripInstance* CreateInstance() const;
	virtual const char* GetStripID() const { return "SWAV"; }









	virtual int GetBindingCount() const { return 2; }
	virtual const char* GetBindingName(int index) const;
	virtual bool SetDefaultBinding(int nIndex, const TVector& vPosition);
	virtual bool GetDefaultBinding(int nIndex, TVector& vPosition) const;
	int m_segments;
	float m_joinTime;
	unsigned char unk178[0x14]; // m_stripWidth, TModAttribute
	TVector m_vDefaultBindOffsets[2];
	bool m_collide;
	TFXStripWaveFormTemplate();
};








class TFXStripWaveForm : public TFXStripInstance
{
public:
	PROPERTY_RTTI(TFXStripWaveForm, TFXStripInstance)
	virtual bool Init(TFXTemplate* pTemplate);
	virtual void Reset();
	virtual void Trigger();
	virtual bool GetBinding(int index, TGObjectBind& binding) const;
	virtual bool GetBinding(int index, TGObjectBind** pBinding);
	virtual bool SetBinding(int index, const TGObjectBind& binding);
	virtual void UpdateStrip(float elapsed);

	virtual bool CheckDeletion();
	TFXStripWaveFormTemplate* m_waveProps;
	float m_joinTimeLeft;
	TGObjectBind m_srcBind;
	TGObjectBind m_dstBind;

	TFXStripWaveForm(TFXStripWaveFormTemplate* pTemplate)
		: TFXStripInstance(pTemplate), m_waveProps(pTemplate), m_joinTimeLeft(0.0f)
	{
	}
};

#endif
