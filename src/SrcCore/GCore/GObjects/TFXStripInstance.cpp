#include "TFXStripInstance.h"
#include "gamePolyRender.h"
// TickInterpolators calls GetInterpolant and the TRGBA operators out of line.
// flags: -inline auto,deferred,level=8,bottomup

#include "GO.h"
#include "IMasterCamera.h"
#include "StdSimple.h"
#include "EGInterface.h"


























TFXStripInstance::TFXStripInstance(TFXStripTemplate* pTemplate)
	: m_persistent(false),
	  m_props(pTemplate),
	  m_active(false),
	  m_cameraFacing(true),
	  m_alphaMul(1.0f),
	  m_timeElapsed(0.0f),
	  m_texFrameElapsed(0.0f),
	  m_currentTextureFrame(0),
	  m_pOverrideMatrix(0),
	  m_draw(0), m_segList(16),
	  m_totalSegsCreated(0)



{
}



TFXStripInstance::~TFXStripInstance()
{
	delete m_draw;
	m_draw = 0;
}



bool TFXStripInstance::Init(TFXTemplate* pTemplate)
{



	SetTemplate(pTemplate);

	Reset();

	m_props->PreCache();




	return true;
}























bool TFXStripInstance::IsActive() const
{
	return m_active || m_aCurrentState == 5;

}



// UNWRITTEN: unsigned char TFXStripInstance::SetTemplate(TFXTemplate* pTemplate)
// {









// }



void TFXStripInstance::Reset()
{
	TFXInstance::Reset();

	m_timeElapsed = 0.0f;
	m_totalSegsCreated = 0;








	while (!m_segList.IsEmpty())
	{
		m_segList.Pop();
	}
}



// UNWRITTEN: int TFXStripInstance::Tick(float elapsed, IGroupEntity* pParent)
// {






























// }



// UNWRITTEN: void TFXStripInstance::TickTextureFrame(float elapsed)
// {









// }



void TFXStripInstance::TickInterpolators(float elapsed) // NONMATCHING: active checks and clamp scheduling differ
{
	if (m_fadeInSlider.m_active)
	{
		m_fadeInSlider.Tick(elapsed);
		m_alphaMul = 1.0f - m_fadeInSlider.GetInterpolant();
	}
	if (m_fadeOutSlider.m_active)
	{
		m_fadeOutSlider.Tick(elapsed);
		m_alphaMul = m_fadeOutSlider.GetInterpolant();
	}
	if (m_colorShifter.m_active)
	{
		m_colorShifter.Tick(elapsed);
		m_stripColor = m_colorShifter.GetValue();
	}
}



int TFXStripInstance::Render(const TMatrix4& cameraPos, const TMatrix4&, float, const TGRenderParams& params)
{
	if (IsActive())
	{
		if (IStandard->base.pIF->pStaticParams)
		{
			IMasterCamera* pCamera = TGO::Interface_MasterCamera();

			if (pCamera)
				RenderStrip(params, pCamera->Mtx_GetPosition());
		}
		else
		{
			RenderStrip(params, cameraPos.rl);
		}
	}
	return 1;
}



// UNWRITTEN: void TFXStripInstance::Trigger()
// {














// }



// UNWRITTEN: void TFXStripInstance::UnTrigger()
// {









// }



void TFXStripInstance::UpdateStrip(float elapsed) // NONMATCHING: retail materializes the clamp's 0.0f before its 1.0f in the loop preheader
{
	float tipAlpha = m_props->m_tipAlpha.Result();
	float baseAlpha = m_props->m_baseAlpha.Result();
	for (TCircularArray<TStripSegment>::iterator it = m_segList.Begin(); it != m_segList.End(); ++it)
	{
		TStripSegment& seg = *it;
		seg.m_lifetime -= elapsed;
		seg.m_color = m_stripColor;
		seg.m_baseColor = seg.m_color;

		if (m_props->m_lifetimeFade)
		{
			seg.m_color.a = m_stripColor.a * tipAlpha * MClamp(seg.m_lifetime / m_props->m_segLifetime, 0.0f, 1.0f);
			seg.m_baseColor.a = seg.m_color.a * baseAlpha;
		}
	}


	while (!m_segList.IsEmpty() && m_segList.Begin()->m_lifetime <= 0.0f)
	{
		m_segList.Pop();
	}
}



// UNWRITTEN: void TFXStripInstance::PushNewSegment(const TStripSegment& seg) -- m_segList.Push(seg); m_totalSegsCreated++; written here, CW inlines it into InsertDegenerate, which retail calls out of line








bool TFXStripInstance::CheckDeletion()
{
	if (m_persistent) return false; return m_segList.GetSize() <= 0 && m_totalSegsCreated > 0;


}



void TFXStripInstance::InsertDegenerate(const TVector& start, const TVector& end)
{
	TStripSegment degSeg;


	degSeg.m_color.Set(0.0f, 0.0f, 0.0f, 0.0f);
	degSeg.m_width = 0.0f;
	degSeg.m_lifetime = m_props->m_segLifetime;


	degSeg.m_tip = degSeg.m_base = start;
	PushNewSegment(degSeg);


	degSeg.m_tip = degSeg.m_base = end;
	PushNewSegment(degSeg);
}

























static float L_CalcAlphaFade(const TStripSegment& firstSeg, const TStripSegment& thisSeg, const TVector& dir, float len, float fadeInRatio, float fadeOutRatio) // NONMATCHING: clamp constants reused across branches
{
	float alpha = 1.0f;
	float t = MClamp(Dot(dir, thisSeg.m_tip - firstSeg.m_tip) / len, 0.0f, 1.0f);
	if (t < fadeInRatio)
		alpha = MClamp(t / fadeInRatio, 0.0f, 1.0f);
	else if (t > 1.0f - fadeOutRatio)
		alpha = (1.0f - t) / fadeOutRatio;
	return alpha;
}



// UNWRITTEN: void TFXStripInstance::RecordSegmentJoint(const TStripSegment& seg, const TStripBuildData& buildData)
// {
//   float alpha;
//   float halfWidth;
//   TRGBA color;
//   TRGBA baseColor;
//   TVector v1;
//   TVector v2;
//   TVector pos1;
//   TVector pos2;
//   float ampx1;
//   float ampx2;
//   float ampy1;
//   float ampy2;






























































































// }

























// UNWRITTEN: void TFXStripInstance::RenderStrip(const TGRenderParams& params, const TVector& cameraPos)
// {
//   TVector2 uvOffset;
//   TVector dirtyPath;
//   void* currentTexture;
//   int rndFlags;
//   TMatrix4& tmCamera;
//   iterator curIter;
//   iterator nextIter;
//   int i;
//   TStripBuildData buildData;
//   signed char @22975;



































































































// }



// UNWRITTEN: void TFXStripInstance::RenderStripDebug(const TGRenderParams&)
// {
//   TString lifetime;
//   TMatrix4 pos;
//   TVector2 screen;
//   TStripSegment endSeg;





















// }
