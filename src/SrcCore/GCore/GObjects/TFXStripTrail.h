#ifndef TFXSTRIPTRAIL_H
#define TFXSTRIPTRAIL_H

#include "TFXStripInstance.h"















class TFXStripTrailTemplate : public TFXStripTemplate
{
public:
	PROPERTY_RTTI(TFXStripTrailTemplate, TFXStripTemplate)
	virtual void Prop_Serialize(TScriptDef* pDef);
	virtual void Serialize(TArchive& aArchive);
	virtual TFXStripInstance* CreateInstance() const;










	virtual int GetBindingCount() const { return 1; }
	virtual const char* GetBindingName(int index) const;
	virtual bool SetDefaultBinding(int nIndex, const TVector& vPosition);
	virtual bool GetDefaultBinding(int nIndex, TVector& vPosition) const;
	unsigned char unk170[0x14]; // m_stripWidth, TModAttribute
	float m_maxSegLength;
	TVector m_vDefaultBindOffsets[1];
	TFXStripTrailTemplate();
};





class TFXStripTrail : public TFXStripInstance
{
public:
	PROPERTY_RTTI(TFXStripTrail, TFXStripInstance)
	virtual bool Init(TFXTemplate* pTemplate);
	virtual int Tick(float elapsed, IGroupEntity* pParent);
	virtual bool GetBinding(int index, TGObjectBind& binding) const;
	virtual bool GetBinding(int index, TGObjectBind** pBinding);
	virtual bool SetBinding(int index, const TGObjectBind& binding);
	virtual bool CheckDeletion();
	virtual void CreateSegments(const TVector& endPos);
	TFXStripTrailTemplate* m_trailProps;
	bool m_bindingValid;
	bool m_insertDegenerate;
	TGObjectBind m_binding;

	TFXStripTrail(TFXStripTrailTemplate* pTemplate)
		: TFXStripInstance(pTemplate), m_trailProps(pTemplate), m_bindingValid(false)
	{
	}
};








class TFXStripTrailPersistentTemplate : public TFXStripTrailTemplate
{
public:
	PROPERTY_RTTI(TFXStripTrailPersistentTemplate, TFXStripTrailTemplate)
	virtual void Prop_Serialize(TScriptDef* pDef);
	virtual void Serialize(TArchive& archive);


	virtual const char* GetStripID() const { return "STRL"; }
	virtual TFXStripInstance* CreateInstance() const;
};




class TFXStripTrail_Persistent : public TFXStripTrail
{
public:
	PROPERTY_RTTI(TFXStripTrail_Persistent, TFXStripTrail)
	virtual bool Init(TFXTemplate* pTemplate);
	virtual void Reset();
	virtual int Tick(float elapsed, IGroupEntity* pParent);
	virtual void Trigger();
	bool m_firstTrace;
	float m_moveSpeed;
	float m_angleToEndPoint;
	TVector m_currPoint;
	TVector m_startPoint;
	TVector m_endPoint;
	TVector m_dirVec;

	TFXStripTrail_Persistent(TFXStripTrailPersistentTemplate* pTemplate)
		: TFXStripTrail(pTemplate), m_firstTrace(true), m_moveSpeed(0.0f), m_angleToEndPoint(0.0f),
		  m_currPoint(0, 0, 0), m_startPoint(0, 0, 0), m_endPoint(0, 0, 0), m_dirVec(0, 0, 0)
	{
	}
};

#endif
