#include "XMLSpecialFXSerializer.h"




const char* XMLSpecialFXStrings[XML_FX_COUNT] =
{
	"SFX_Bloom",
	"SFX_Gloom",
	"SFX_DepthBlur",
	"SFX_HeatHaze",
	"SFX_Fog",
	"SFX_Wipe",
	"SFX_XFade",
	"SFX_Feedback",
	"SFX_ClosedCircuitTV",
	"SFX_RadialBlur",
	"SFX_WeatherTextures",
	"SFX_WeatherRain",
	"SFX_WeatherSnow",
	"SFX_WeatherFog",
	"SFX_FullScreenBlur",
	"SFX_FullScreenFade",
	"SFX_Desaturate"
};



































































// UNWRITTEN: TXMLStateManager::TXMLStateManager()
// {

// }























































// UNWRITTEN: void TXMLStateManager::ResetAll()
// {














// }


// UNWRITTEN: void TXMLStateManager::Push(const TXMLSpecialFX& effect, XMLSpecialFXType fxType)
// {
//   TWeatherFogFX fx;
//   TBloomFX fx;
//   TFogFX fx;
//   TRadialBlurFX fx;
//   TWeatherRainFX fx;
//   TFullScreenBlurFX fx;
//   TFullScreenFadeFX fx;














































































// }


// UNWRITTEN: void TXMLStateManager::Tick(float elapsed)
// {





















































































































// }


// UNWRITTEN: void TXMLStateManager::Render()
// {





























// }

IMPLEMENT_SINGLETON(TXMLSpecialFXManager, IObject)


TXMLSpecialFXManager::TXMLSpecialFXManager()
{
	managerFlags |= MANAGER_SINGLETON | 0x408;
}




void TXMLSpecialFXManager::BeginSerialization() {}


void TXMLSpecialFXManager::EndSerialization()
{


	int numElements = m_effectsGroupMgr.m_effectsGroup.Length();
	for (int i = 0; i < numElements; ++i)
	{

		TXMLEffectsGroup* pGroup = m_effectsGroupMgr.m_effectsGroup[i];
		for (int j = 0; j < pGroup->m_effects.Length(); ++j)
		{
			pGroup->m_effects[j]->LockResources();
		}
	}
}


// UNWRITTEN: unsigned char InsertNewEntries(const char* pGroupName, TXMLEffectsGroupManager& currGroup, const TXMLEffectsGroupManager& newGroup)
// {
//   TXMLEffectsGroup* pNewSubGroup;
//   TXMLEffectsGroup* pCurrSubGroup;
//   unsigned char checkFxName;
//   TArray entriesToAdd;
//   int i;
//   int j;
//   int numEntriesToAdd;
//   int i;
















































// }


// UNWRITTEN: unsigned char TXMLSpecialFXManager::SerializeDataFromXML(const char* pFilename)
// {
//   TXMLEffectsGroupManager xmlEffects;

















// }


// UNWRITTEN: unsigned char TXMLSpecialFXManager::SetTriggerableEffect(const char* groupName, const char* effectName)
// {
//   TXMLEffectsGroup* pGroup;
//   TArray indices;
//   XMLSpecialFXType fxType;
//   int i;






















// }


// UNWRITTEN: unsigned char TXMLSpecialFXManager::ResetTriggerableEffect(const char* groupName, bool firstTime)
// {
//   TXMLEffectsGroup* pGroup;
//   TArray indices;





































// }


void TXMLSpecialFXManager::InitInLevel()
{

	for (int i = 0; i < XML_FX_COUNT; ++i)
	{
		ResetTriggerableEffect(XMLSpecialFXStrings[i], true);
	}

}


// UNWRITTEN: void TXMLSpecialFXManager::Tick(const TGTickParams& params)
// {


// }

























// UNWRITTEN: unsigned char TBloomFX::Apply(bool firstTime)
// {










































// }


// UNWRITTEN: unsigned char TBloomFX::Tick(float elapsed, TXMLSpecialFX* pPrevEntry)
// {
//   TBloomFX* pPrevBloom;
//   float currentTime;













































// }


TXMLSpecialFX& TBloomFX::operator=(const TXMLSpecialFX& newEffect)
{
	TBloomFX bloomFx = static_cast<const TBloomFX&>(newEffect);
	m_name = bloomFx.m_name;
	m_rampTime = bloomFx.m_rampTime;

	m_enable = bloomFx.m_enable;
	m_bloomLevel = bloomFx.m_bloomLevel;
	m_bloomCutoff = bloomFx.m_bloomCutoff;
	m_bloomTint.r = bloomFx.m_bloomTint.r;
	m_bloomTint.g = bloomFx.m_bloomTint.g;
	m_bloomTint.b = bloomFx.m_bloomTint.b;
	m_bloomScale = bloomFx.m_bloomScale;
	m_applyFullScreenBloom = bloomFx.m_applyFullScreenBloom;

	return *this;
}













































































































// UNWRITTEN: unsigned char THeatHazeFX::Apply(bool)
// {







// }


TXMLSpecialFX& THeatHazeFX::operator=(const TXMLSpecialFX& newEffect)
{
	THeatHazeFX heatHazeFx = static_cast<const THeatHazeFX&>(newEffect);
	m_name = heatHazeFx.m_name;
	m_rampTime = heatHazeFx.m_rampTime;

	m_enable = heatHazeFx.m_enable;
	m_amplitudeX = heatHazeFx.m_amplitudeX;
	m_amplitudeY = heatHazeFx.m_amplitudeY;
	m_displacement = heatHazeFx.m_displacement;
	m_frameVelocity = heatHazeFx.m_frameVelocity;
	m_velocityX = heatHazeFx.m_velocityX;
	m_velocityY = heatHazeFx.m_velocityY;

	return *this;
}




// UNWRITTEN: unsigned char TFogFX::Apply(bool)
// {
















// }


// UNWRITTEN: unsigned char TFogFX::Tick(float elapsed, TXMLSpecialFX* pPrevEntry)
// {
//   TFogFX* pPrevFog;
//   float densityRange;
//   float redTintRange;
//   float greenTintRange;
//   float blueTintRange;
//   float currentTime;
//   float redInterp;
//   float greenInterp;
//   float blueInterp;























// }


TXMLSpecialFX& TFogFX::operator=(const TXMLSpecialFX& newEffect)
{
	TFogFX fogFx = static_cast<const TFogFX&>(newEffect);
	m_name = fogFx.m_name;
	m_rampTime = fogFx.m_rampTime;

	m_enable = fogFx.m_enable;
	m_tint.r = fogFx.m_tint.r;
	m_tint.g = fogFx.m_tint.g;
	m_tint.b = fogFx.m_tint.b;
	m_nearDistance = fogFx.m_nearDistance;
	m_farDistance = fogFx.m_farDistance;
	m_density = fogFx.m_density;

	return *this;
}














































































































































































// UNWRITTEN: unsigned char TRadialBlurFX::Apply(bool)
// {














// }


// UNWRITTEN: void TRadialBlurFX::LockResources()
// {






// }


// UNWRITTEN: unsigned char TRadialBlurFX::Tick(float elapsed, TXMLSpecialFX* pPrevEntry)
// {
//   TRadialBlurFX* pPrevRadialBlur;
//   float rangeZoomX;
//   float rangeZoomY;
//   float currentTime;














// }


TXMLSpecialFX& TRadialBlurFX::operator=(const TXMLSpecialFX& newEffect)
{
	TRadialBlurFX radialBlurFx = static_cast<const TRadialBlurFX&>(newEffect);
	m_name = radialBlurFx.m_name;
	m_rampTime = radialBlurFx.m_rampTime;

	m_enable = radialBlurFx.m_enable;
	m_zoomX = radialBlurFx.m_zoomX;
	m_zoomY = radialBlurFx.m_zoomY;
	m_textureName = radialBlurFx.m_textureName;
	m_texture = radialBlurFx.m_texture;

	return *this;
}




// UNWRITTEN: unsigned char TWeatherFXTextures::Apply(bool)
// {







// }


// UNWRITTEN: void TWeatherFXTextures::LockResources()
// {































// }


TXMLSpecialFX& TWeatherFXTextures::operator=(const TXMLSpecialFX& newEffect)
{
	TWeatherFXTextures weatherTextures = static_cast<const TWeatherFXTextures&>(newEffect);
	m_name = weatherTextures.m_name;
	m_rampTime = weatherTextures.m_rampTime;

	m_snowName = weatherTextures.m_snowName;
	m_rainName = weatherTextures.m_rainName;
	m_rainSheetName = weatherTextures.m_rainSheetName;
	m_splashName = weatherTextures.m_splashName;
	m_fogName = weatherTextures.m_fogName;
	m_snowTexture = weatherTextures.m_snowTexture;
	m_rainTexture = weatherTextures.m_rainTexture;
	m_rainSheetTexture = weatherTextures.m_rainSheetTexture;
	m_splashTexture = weatherTextures.m_splashTexture;
	m_fogTexture = weatherTextures.m_fogTexture;

	return *this;
}



// UNWRITTEN: unsigned char TWeatherRainFX::Apply(bool)
// {
//   TAudioPlayParams params;













// }


// UNWRITTEN: void TWeatherRainFX::LockResources()
// {

// }


// UNWRITTEN: unsigned char TWeatherRainFX::Tick(float elapsed, TXMLSpecialFX* pPrevEntry)
// {
//   TWeatherRainFX* pPrevRain;
//   float scaleRange;
//   float scaleFogRange;
//   float currentTime;
//   float weatherFogIntensity;




















// }


// UNWRITTEN: void TWeatherRainFX::Render()
// {
//   TSceneWeatherStats* pWeatherStats;
//   float rainVolume;














// }


TXMLSpecialFX& TWeatherRainFX::operator=(const TXMLSpecialFX& newEffect)
{
	TWeatherRainFX rainFx = static_cast<const TWeatherRainFX&>(newEffect);
	m_name = rainFx.m_name;
	m_rampTime = rainFx.m_rampTime;

	m_enable = rainFx.m_enable;
	m_enableFog = rainFx.m_enableFog;
	m_intensity = rainFx.m_intensity;
	m_intensityMin = rainFx.m_intensityMin;
	m_changeTimeMin = rainFx.m_changeTimeMin;
	m_changeTimeMax = rainFx.m_changeTimeMax;
	m_windDirection = rainFx.m_windDirection;
	m_windMagnitude = rainFx.m_windMagnitude;
	m_windChangeMin = rainFx.m_windChangeMin;
	m_windChangeMax = rainFx.m_windChangeMax;
	m_weatherFogIntensity = rainFx.m_weatherFogIntensity;

	return *this;
}




































































// UNWRITTEN: unsigned char TWeatherFogFX::Apply(bool)
// {











// }


TXMLSpecialFX& TWeatherFogFX::operator=(const TXMLSpecialFX& newEffect)
{
	TWeatherFogFX fogFx = static_cast<const TWeatherFogFX&>(newEffect);
	m_name = fogFx.m_name;
	m_rampTime = fogFx.m_rampTime;

	m_enable = fogFx.m_enable;
	m_windDirection = fogFx.m_windDirection;
	m_windMagnitude = fogFx.m_windMagnitude;
	m_windChangeMin = fogFx.m_windChangeMin;
	m_windChangeMax = fogFx.m_windChangeMax;
	m_intensity = fogFx.m_intensity;

	return *this;
}


// UNWRITTEN: unsigned char TWeatherFogFX::Tick(float elapsed, TXMLSpecialFX* pPrevEntry)
// {
//   TWeatherFogFX* pPrevFog;
//   float scaleFogRange;
//   float currentTime;















// }


// UNWRITTEN: unsigned char TFullScreenBlurFX::Apply(bool)
// {







// }


// UNWRITTEN: unsigned char TFullScreenBlurFX::Tick(float elapsed, TXMLSpecialFX* pPrevEntry)
// {
//   TFullScreenBlurFX* pPrevFullScreenBlur;
//   float blendRange;
//   float currentTime;















// }


TXMLSpecialFX& TFullScreenBlurFX::operator=(const TXMLSpecialFX& newEffect)
{
	TFullScreenBlurFX fullscreenBlurFx = static_cast<const TFullScreenBlurFX&>(newEffect);
	m_name = fullscreenBlurFx.m_name;
	m_rampTime = fullscreenBlurFx.m_rampTime;

	m_enable = fullscreenBlurFx.m_enable;
	m_blendAmount = fullscreenBlurFx.m_blendAmount;

	return *this;
}


bool TFullScreenFadeFX::Apply(bool)
{
	m_elapsedTime = 0.0f;

	return true;
}


bool TFullScreenFadeFX::Tick(float elapsed, TXMLSpecialFX* pPrevEntry)
{
	TFullScreenFadeFX* pPrevFullScreenBlur = static_cast<TFullScreenFadeFX*>(pPrevEntry);
	float alphaRange = m_alpha - pPrevFullScreenBlur->m_alpha;
	float redRange = m_tint.r - pPrevFullScreenBlur->m_tint.r;
	float greenRange = m_tint.g - pPrevFullScreenBlur->m_tint.g;
	float blueRange = m_tint.b - pPrevFullScreenBlur->m_tint.b;

	m_elapsedTime += elapsed;
	float currentTime = m_elapsedTime / m_rampTime;
	if (currentTime > 1.0f)
	{
		m_renderAlpha = m_alpha;
		m_renderTint = m_tint;

		return false;
	}

	m_renderAlpha = pPrevFullScreenBlur->m_alpha + alphaRange * currentTime;
	m_renderTint.r = pPrevFullScreenBlur->m_tint.r + redRange * currentTime;
	m_renderTint.g = pPrevFullScreenBlur->m_tint.g + greenRange * currentTime;
	m_renderTint.b = pPrevFullScreenBlur->m_tint.b + blueRange * currentTime;

	return true;
}


// UNWRITTEN: void TFullScreenFadeFX::Render()
// {




// }


TXMLSpecialFX& TFullScreenFadeFX::operator=(const TXMLSpecialFX& newEffect)
{
	TFullScreenFadeFX fullscreenFadeFx = static_cast<const TFullScreenFadeFX&>(newEffect);
	m_name = fullscreenFadeFx.m_name;
	m_rampTime = fullscreenFadeFx.m_rampTime;

	m_enable = fullscreenFadeFx.m_enable;
	m_alpha = fullscreenFadeFx.m_alpha;
	m_tint.r = fullscreenFadeFx.m_tint.r;
	m_tint.g = fullscreenFadeFx.m_tint.g;
	m_tint.b = fullscreenFadeFx.m_tint.b;
	m_renderAlpha = fullscreenFadeFx.m_renderAlpha;

	return *this;
}
