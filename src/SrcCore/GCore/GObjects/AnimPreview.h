#ifndef ANIMPREVIEW_H
#define ANIMPREVIEW_H

#include "StdString.h"
#include "StdDynArray.h"

class TScriptDef;

// TAnimPreviewData -- The animation an editor preview is playing and how far it has got.
class TAnimPreviewData
{
public:
	TAnimPreviewData();
	void Clear();
	void Tick(float fElapsed);

	TString m_strAnimPreview;
	int m_nAnimPreviewLength;
	int m_nAnimPreviewFrame;
	float m_fAnimPreviewElapsed;
	float m_fAnimScaleSpeed;
	unsigned int m_nAnimPreviewMode;
};

// TAnimPreview -- Preview data plus the list of animations the editor offers.
class TAnimPreview : public TAnimPreviewData
{
public:
	TAnimPreview();
	void Prop_Serialize(TScriptDef* pDef, const TString& scriptName);

	TArray<TString> m_dAnimPreviewList;
	unsigned int m_nPreviewMode;
	bool m_bEnableAnimation;
};

#endif
