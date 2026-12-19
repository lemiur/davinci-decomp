#ifndef TFXSTRIPTRACER_H
#define TFXSTRIPTRACER_H

#include "TFXStripInstance.h"













// TFXStripTracerTemplate -- A strip laid once from m_startPos to m_endPos, its segments fading out from the start.
class TFXStripTracerTemplate : public TFXStripTemplate
{
public:

	PROPERTY_RTTI(TFXStripTracerTemplate, TFXStripTemplate)
	virtual TFXStripInstance* CreateInstance() const;
	int m_numSegments;
	float m_stripWidth;
	TVector m_startPos;
	TVector m_endPos;
};



// TFXStripTracer -- The tracer strip: segments are pushed once and untriggered when they have all faded.
class TFXStripTracer : public TFXStripInstance
{
public:

	PROPERTY_RTTI(TFXStripTracer, TFXStripInstance)
	TFXStripTracer(TFXStripTracerTemplate* pTemplate) : TFXStripInstance(pTemplate), m_tracerProps(pTemplate) {}
	virtual bool Init(TFXTemplate* pTemplate);
	virtual void UpdateStrip(float elapsed);
	virtual void Reset();
	TFXStripTracerTemplate* m_tracerProps;
protected:
	bool ResetTracer();
};

#endif
