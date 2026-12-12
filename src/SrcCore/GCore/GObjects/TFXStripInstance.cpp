// Line table: TFXStripInstance.h, ps2_immediaterender.h, StdMathVector.h, StdColor.h, ps2StdMathVector.h, StdList.h, StripFXSupport.h, ps2_vu0.h


































// UNWRITTEN: TFXStripInstance::TFXStripInstance(TFXStripTemplate* pTemplate)
// {














// }



// UNWRITTEN: TFXStripInstance::~TFXStripInstance()
// {


// }



// UNWRITTEN: unsigned char TFXStripInstance::Init(TFXTemplate* pTemplate)
// {













// }























// UNWRITTEN: unsigned char TFXStripInstance::IsActive() const
// {


// }



// UNWRITTEN: unsigned char TFXStripInstance::SetTemplate(TFXTemplate* pTemplate)
// {









// }



// UNWRITTEN: void TFXStripInstance::Reset()
// {
















// }



// UNWRITTEN: int TFXStripInstance::Tick(float elapsed, IGroupEntity* pParent)
// {






























// }



// UNWRITTEN: void TFXStripInstance::TickTextureFrame(float elapsed)
// {









// }



// UNWRITTEN: void TFXStripInstance::TickInterpolators(float elapsed)
// {















// }



// UNWRITTEN: int TFXStripInstance::Render(const TMatrix4& cameraPos, const TMatrix4&, float, const TGRenderParams& params)
// {
//   IMasterCamera* pCamera;














// }



// UNWRITTEN: void TFXStripInstance::Trigger()
// {














// }



// UNWRITTEN: void TFXStripInstance::UnTrigger()
// {









// }



// UNWRITTEN: void TFXStripInstance::UpdateStrip(float elapsed)
// {
//   float tipAlpha;
//   float baseAlpha;



















// }



// UNWRITTEN: void TFXStripInstance::PushNewSegment(const TStripSegment& seg)
// {


// }




// UNWRITTEN: unsigned char TFXStripInstance::CheckDeletion()
// {



// }



// UNWRITTEN: void TFXStripInstance::InsertDegenerate(const TVector& start, const TVector& end)
// {
//   TStripSegment degSeg;













// }

























// UNWRITTEN: float L_CalcAlphaFade(const TStripSegment& firstSeg, const TStripSegment& thisSeg, const TVector& dir, float len, float fadeInRatio, float fadeOutRatio)
// {
//   float alpha;
//   float t;





// }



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
