#ifndef XMLSPECIALFXSERIALIZER_H
#define XMLSPECIALFXSERIALIZER_H

#include "IObject.h"
#include "InstanceManager.h"
#include "StdColor.h"
#include "StdString.h"
#include "TXMLPropertyFormatter.h"

enum XMLSpecialFXType
{
	XML_SFX_BLOOM,
	XML_SFX_GLOOM,
	XML_SFX_DEPTHBLUR,
	XML_SFX_HEATHAZE,
	XML_SFX_FOG,
	XML_SFX_WIPE,
	XML_SFX_XFADE,
	XML_SFX_FEEDBACK,
	XML_SFX_CLOSEDCIRCUITTV,
	XML_SFX_RADIALBLUR,
	XML_SFX_WEATHER_TEXTURES,
	XML_SFX_WEATHER_RAIN,
	XML_SFX_WEATHER_SNOW,
	XML_SFX_WEATHER_FOG,
	XML_SFX_FULLSCREENBLUR,
	XML_SFX_FULLSCREENFADE,
	XML_SFX_DESATURATE,
	NUM_XML_SFX
};

#define FX_XML_NAME(name) \
	static const char* XML_GetName() { return name; } \
	virtual const char* XML_GetInstName() const { return name; }






















class TXMLSpecialFX
{
public:
	FX_XML_NAME("TXMLSpecialFX")

	TXMLSpecialFX(XMLSpecialFXType type)
		: m_serialized(false), m_type(type), m_rampTime(0.0f), m_elapsedTime(0.0f)
	{
	}


	virtual void XML_Serialize(TXMLPropertyFormatter& f) // NONMATCHING: XML_Attr<float> inlines into the base serializer
	{
		f.XML_Attr("Name", m_name);
		f.XML_Attr("RampTime", m_rampTime);


		if (m_rampTime < 0.05f)
		{

			m_rampTime = 0.05f;
		}

	}
	virtual TXMLSpecialFX& operator=(const TXMLSpecialFX& newEffect)
	{
		m_type = newEffect.m_type;
		m_rampTime = newEffect.m_rampTime;
		m_name = newEffect.m_name;
		return *this;
	}
	virtual bool Apply(bool) { return true; }
	virtual bool Tick(float, TXMLSpecialFX*) { return true; }
	virtual void Render() {}
	virtual void LockResources() {}
	virtual TXMLSpecialFX* CreateCopy() { return 0; }

	bool m_serialized;
	XMLSpecialFXType m_type;
	TString m_name;
	float m_rampTime;
	float m_elapsedTime;
};


class TBloomFX : public TXMLSpecialFX
{
public:
	FX_XML_NAME("Bloom")

	TBloomFX() : TXMLSpecialFX(XML_SFX_BLOOM) {}

	virtual inline void XML_Serialize(TXMLPropertyFormatter& f);
























	virtual TXMLSpecialFX& operator=(const TXMLSpecialFX& newEffect);
	virtual bool Apply(bool firstTime);
	virtual bool Tick(float elapsed, TXMLSpecialFX* pPrevEntry);
	virtual TXMLSpecialFX* CreateCopy()
	{
		TBloomFX* pCopy = new TBloomFX;
		*pCopy = *this;
		return pCopy;
	}
	bool m_enable;
	TString m_bloomLevel;
	bool m_applyFullScreenBloom;
	float m_bloomCutoff;
	TRGB m_bloomTint;
	unsigned int m_bloomScale;
	float m_tickCount;
};
class TFogFX : public TXMLSpecialFX
{
public:
	FX_XML_NAME("Fog")

	TFogFX() : TXMLSpecialFX(XML_SFX_FOG) {}

	virtual inline void XML_Serialize(TXMLPropertyFormatter& f);
















	virtual TXMLSpecialFX& operator=(const TXMLSpecialFX& newEffect);
	virtual bool Apply(bool);
	virtual bool Tick(float elapsed, TXMLSpecialFX* pPrevEntry);
	virtual TXMLSpecialFX* CreateCopy()
	{
		TFogFX* pCopy = new TFogFX;
		*pCopy = *this;
		return pCopy;
	}
	bool m_enable;
	TRGB m_tint;
	float m_nearDistance, m_farDistance;
	float m_density;
};
class TRadialBlurFX : public TXMLSpecialFX
{
public:
	FX_XML_NAME("RadialBlur")

	TRadialBlurFX() : TXMLSpecialFX(XML_SFX_RADIALBLUR) {}

	virtual inline void XML_Serialize(TXMLPropertyFormatter& f);








	virtual TXMLSpecialFX& operator=(const TXMLSpecialFX& newEffect);
	virtual bool Apply(bool);
	virtual bool Tick(float elapsed, TXMLSpecialFX* pPrevEntry);
	virtual void LockResources();
	virtual TXMLSpecialFX* CreateCopy()
	{
		TRadialBlurFX* pCopy = new TRadialBlurFX;
		*pCopy = *this;
		return pCopy;
	}

	bool m_enable;
	float m_zoomX;
	float m_zoomY;
	TString m_textureName;
	void* m_texture;
};
class THeatHazeFX : public TXMLSpecialFX
{
public:
	FX_XML_NAME("HeatHaze")

	THeatHazeFX() : TXMLSpecialFX(XML_SFX_HEATHAZE) {}

	virtual inline void XML_Serialize(TXMLPropertyFormatter& f);











	virtual TXMLSpecialFX& operator=(const TXMLSpecialFX& newEffect);
	virtual bool Apply(bool);
	virtual TXMLSpecialFX* CreateCopy()
	{
		THeatHazeFX* pCopy = new THeatHazeFX;
		*pCopy = *this;
		return pCopy;
	}
	bool m_enable;
	float m_amplitudeX;
	float m_amplitudeY;
	float m_displacement;
	float m_frameVelocity;
	float m_velocityX;
	float m_velocityY;
};
class TWeatherFXTextures : public TXMLSpecialFX
{
public:
	FX_XML_NAME("WeatherTextures")

	TWeatherFXTextures() : TXMLSpecialFX(XML_SFX_WEATHER_TEXTURES) {}
	virtual void XML_Serialize(TXMLPropertyFormatter& f) // NONMATCHING: XML_Attr<float> inlines into the base serializer
	{
		TXMLSpecialFX::XML_Serialize(f);
		f.XML_Attr("SnowTexture", m_snowName);
		f.XML_Attr("RainTexture", m_rainName);
		f.XML_Attr("RainSheetTexture", m_rainSheetName);
		f.XML_Attr("SplashTexture", m_splashName);
		f.XML_Attr("FogTexture", m_fogName);

		m_serialized = true;
	}
	virtual TXMLSpecialFX& operator=(const TXMLSpecialFX& newEffect);
	virtual bool Apply(bool);
	virtual void LockResources();
	virtual TXMLSpecialFX* CreateCopy()
	{
		TWeatherFXTextures* pCopy = new TWeatherFXTextures;
		*pCopy = *this;
		return pCopy;
	}

	TString m_snowName;
	TString m_rainName;
	TString m_rainSheetName;
	TString m_splashName;
	TString m_fogName;
	void* m_snowTexture;
	void* m_rainTexture;
	void* m_rainSheetTexture;
	void* m_splashTexture;
	void* m_fogTexture;
};
class TWeatherRainFX : public TXMLSpecialFX
{
public:
	FX_XML_NAME("WeatherRain")

	TWeatherRainFX() : TXMLSpecialFX(XML_SFX_WEATHER_RAIN) {}

	virtual inline void XML_Serialize(TXMLPropertyFormatter& f);





















	virtual TXMLSpecialFX& operator=(const TXMLSpecialFX& newEffect);
	virtual bool Apply(bool);
	virtual bool Tick(float elapsed, TXMLSpecialFX* pPrevEntry);
	virtual void Render();
	virtual void LockResources();
	virtual TXMLSpecialFX* CreateCopy()
	{
		TWeatherRainFX* pCopy = new TWeatherRainFX;
		*pCopy = *this;
		return pCopy;
	}

	bool m_enable;
	bool m_enableFog;
	float m_intensity;
	float m_intensityMin;
	float m_changeTimeMin;
	float m_changeTimeMax;
	float m_windDirection;
	float m_windMagnitude;
	float m_windChangeMin;
	float m_windChangeMax;
	float m_weatherFogIntensity;
	TString m_rainSoundFx;
};




class TWeatherFogFX : public TXMLSpecialFX
{
public:
	FX_XML_NAME("WeatherFog")

	TWeatherFogFX() : TXMLSpecialFX(XML_SFX_WEATHER_FOG) {}

	virtual inline void XML_Serialize(TXMLPropertyFormatter& f);














	virtual TXMLSpecialFX& operator=(const TXMLSpecialFX& newEffect);
	virtual bool Apply(bool);
	virtual bool Tick(float elapsed, TXMLSpecialFX* pPrevEntry);
	virtual TXMLSpecialFX* CreateCopy()
	{
		TWeatherFogFX* pCopy = new TWeatherFogFX;
		*pCopy = *this;
		return pCopy;
	}

	bool m_enable;
	float m_windDirection;
	float m_windMagnitude;
	float m_windChangeMin;
	float m_windChangeMax;
	float m_intensity;
};
class TFullScreenBlurFX : public TXMLSpecialFX
{
public:
	FX_XML_NAME("FullScreenBlur")

	TFullScreenBlurFX() : TXMLSpecialFX(XML_SFX_FULLSCREENBLUR) {}

	virtual inline void XML_Serialize(TXMLPropertyFormatter& f);








	virtual TXMLSpecialFX& operator=(const TXMLSpecialFX& newEffect);
	virtual bool Apply(bool);
	virtual bool Tick(float elapsed, TXMLSpecialFX* pPrevEntry);
	virtual TXMLSpecialFX* CreateCopy()
	{
		TFullScreenBlurFX* pCopy = new TFullScreenBlurFX;
		*pCopy = *this;
		return pCopy;
	}
	bool m_enable;
	float m_blendAmount;
};
class TFullScreenFadeFX : public TXMLSpecialFX
{
public:
	FX_XML_NAME("FullScreenFade")

	TFullScreenFadeFX() : TXMLSpecialFX(XML_SFX_FULLSCREENFADE) {}

	virtual inline void XML_Serialize(TXMLPropertyFormatter& f);


















	virtual TXMLSpecialFX& operator=(const TXMLSpecialFX& newEffect);
	virtual bool Apply(bool);
	virtual bool Tick(float elapsed, TXMLSpecialFX* pPrevEntry);
	virtual void Render();
	virtual TXMLSpecialFX* CreateCopy()
	{
		TFullScreenFadeFX* pCopy = new TFullScreenFadeFX;
		*pCopy = *this;
		return pCopy;
	}

	TRGB m_tint;
	float m_alpha;
	bool m_enable;
	TRGB m_renderTint;
	float m_renderAlpha;
};








































































































































































































































































































































class TXMLEffectsGroup
{
public:
	FX_XML_NAME("EffectsGroup")
	TString m_name;
	TArray<TXMLSpecialFX*> m_effects;

	void XML_Serialize(TXMLPropertyFormatter& f);
};








































class TXMLEffectsGroupManager
{
public:
	TArray<TXMLEffectsGroup*> m_effectsGroup;
	TXMLEffectsGroupManager() { m_effectsGroup.Clear(); }
	void XML_Serialize(TXMLPropertyFormatter& f);
};

class TXMLStateManager
{
public:
	TXMLStateManager();
	void Render();
	void Tick(float elapsed);
	void Push(const TXMLSpecialFX& effect, XMLSpecialFXType fxType);
	void ResetAll();

	// TSList in StdList.h is still missing.
	unsigned char unk0[8]; // m_bloomStates
	unsigned char unk8[8]; // m_fogStates
	unsigned char unk10[8]; // m_radialBlurStates
	unsigned char unk18[8]; // m_rainStates
	unsigned char unk20[8]; // m_weatherFogStates
	unsigned char unk28[8]; // m_fullScreenBlurStates
	unsigned char unk30[8]; // m_fullScreenFadeStates
};

#undef FX_XML_NAME













































class TXMLSpecialFXManager : public IObject
{
public:
	PROPERTY_RTTI(TXMLSpecialFXManager, IObject) virtual bool IsEditorType() const { return true; }
	virtual TScriptDef* GetScriptDef();
	virtual unsigned int GetScriptSize();
	virtual const char* GetScriptName() const;
	virtual ~TXMLSpecialFXManager();
	virtual void Tick(const TGTickParams& params);
	virtual void InitInLevel();
	TXMLEffectsGroupManager m_effectsGroupMgr;
	TXMLStateManager m_rampFxMgr;
	bool ResetTriggerableEffect(const char* groupName, bool firstTime);
	bool SetTriggerableEffect(const char* groupName, const char* effectName);
	bool SerializeDataFromXML(const char* pFilename);
	void EndSerialization();
	static void BeginSerialization();
	TXMLSpecialFXManager();
	static IInstance* GetSingleton();
};

#endif
