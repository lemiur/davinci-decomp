// Line table: TFXStripTemplate.h
#include "TFXStripTemplate.h"


















TFXStripTemplate::TFXStripTemplate()
	: m_stripColor(TColor(0xFFFFFFFF)), m_uvScrollSpeed(0.0f, 0.0f), m_stripAlpha(1.0f, 0.0f), m_fadeInTime(0.0f, 0.0f), m_fadeOutTime(0.0f, 0.0f), m_fadeInRatio(0.0f, 0.0f), m_fadeOutRatio(0.0f, 0.0f), m_texLength(0.0f, 0.0f), m_texFrameTime(0.2f, 0.0f), m_endPointAlpha(0.0f, 0.0f), m_baseAlpha(1.0f, 0.0f), m_tipAlpha(1.0f, 0.0f), m_lifetime(0.0f), m_segLifetime(2.0f), m_textureFrames(0), m_persistent(false), m_addMode(true), m_UseHeatHaze(false), m_lifetimeFade(true)
{




}



// UNWRITTEN: unsigned char TFXStripTemplate::PreCache()
// {
//   unsigned char bReturn;
//   TString texturePath;
//   int i;
//   TString texture;
//   void* tex;
//   TString texture;
//   void* tex;
//   char @22179[12];





































































// }


















void TFXStripTemplate::ClearTextures()
{
	m_textures.Clear();
}



// UNWRITTEN: void TFXStripTemplate::Prop_Serialize(TScriptDef* pDef)
// {
//   TStripFXWaveDeformer m_deformer;








































// }



// UNWRITTEN: void TFXStripTemplate::Serialize(TArchive& aArchive)
// {
//   int nBindCount;
//   TVector vSerializePosition;
//   int ii;
//   int iTotal;
//   int ii;
//   int iTotal;
//   TStripFXWaveDeformer m_deformer;


















































// }






































void* TFXStripTemplate::ResourceSerialize(TArchive& aArchive, int, const TFileName&)
{
	TFXStripTemplate* pStripTemplate = 0;



	SerializeStrip(pStripTemplate, aArchive);



	return pStripTemplate;
}



void TFXStripTemplate::ResourceFree(void* pData)
{
	delete (TFXStripTemplate*)pData;
}



// UNWRITTEN: /* static */ unsigned char TFXStripTemplate::SerializeStrip(TFXStripTemplate*& pStripTemplate, TArchive& aArchive)
// {
//   unsigned char bSuccess;
//   TString strStripID;
//   TString strStripID;




































// }
