#ifndef LIGHTTYPESDEF_H
#define LIGHTTYPESDEF_H
#include <limits.h>
#include "GOTypes.h"
#include "StdLightTypes.h"
#include "StdDynArray.h"
#include "StdString.h"
#include "StdMathMatrix.h"
#include "InstanceManager.h"
class TScriptDef;
class IPSysBasicParticle;
class IBrush;
class ISurface;

// The shader light owns an array of brush/surface pairs.
class TBrushSurfacePtrs
{
public:
	IBrush* m_pBrush;
	ISurface* m_pSurface;
};

class TDynLightBase {};

enum
{
	LIGHT_NONE, LIGHT_FAST_FLICKER, LIGHT_FLICKER, LIGHT_PULSING, LIGHT_FIRE,
	LIGHT_STROBE, LIGHT_ROT_SPOT, LIGHT_FLOR_FLICKER, LIGHT_FAST_STROBE,
	LIGHT_FAST_PULSE, LIGHT_STRING
};










class TLightRotSpot : public TDynLightBase, public TControllerItemInterface<TLightRotSpot>
{
public:
	TRotation m_RotationDir;
	void Prop_Serialize(TScriptDef* pScriptDef);




	TLightRotSpot()
	{

		m_RotationDir.axis.x = 0.0f;
		m_RotationDir.axis.y = 0.0f;
		m_RotationDir.axis.z = 3.0f;
		m_RotationDir.angle = 10.0f;
		m_RotationDir.axis.Normalize();
	}

	~TLightRotSpot() {}
};






class TLightString : public TDynLightBase, public TControllerItemInterface<TLightString>
{
public:
	TString m_sCommand;
	float m_fSpeed;
	void Prop_Serialize(TScriptDef* pScriptDef);



	TLightString()
	{
		m_sCommand = "0123456789R";
		m_fSpeed = 1.0f;
	}
	~TLightString() {}
};

inline void TLightRotSpot::Prop_Serialize(TScriptDef* pScriptDef)
{
	pScriptDef->Prop_AddFlt("Rotation along X axis", m_RotationDir.axis.x, 0, -1.0e38f, 1.0e38f);
	pScriptDef->Prop_AddFlt("Rotation along Y axis", m_RotationDir.axis.y, 0, -1.0e38f, 1.0e38f);
	pScriptDef->Prop_AddFlt("Rotation along Z axis", m_RotationDir.axis.z, 0, -1.0e38f, 1.0e38f);
	pScriptDef->Prop_AddFlt("Amount of Rotation", m_RotationDir.angle, 0, -1.0e38f, 1.0e38f);
}

inline void TLightString::Prop_Serialize(TScriptDef* pScriptDef)
{
	pScriptDef->Prop_AddStr("Command", m_sCommand, 0);
	pScriptDef->Prop_AddFlt("Speed", m_fSpeed, 0, -1.0e38f, 1.0e38f);
}














class TLightPulsing : public TDynLightBase, public TControllerItemInterface<TLightPulsing>
{
public:
	float m_RampRate;
	float m_MinIntensity;
	float m_MaxIntensity;
	float m_RampTime;
	void Prop_Serialize(TScriptDef* pScriptDef);
	TLightPulsing()
	{
		m_RampRate = 0.7f;
		m_MinIntensity = 0.05f;
		m_MaxIntensity = 0.95f;
		m_RampTime = 0.1f;
	}
	~TLightPulsing() {}
};

inline void TLightPulsing::Prop_Serialize(TScriptDef* pScriptDef)
{
	pScriptDef->Prop_AddFlt("Pulse Rate", m_RampRate, 0, -1.0e38f, 1.0e38f);
	pScriptDef->Prop_AddFlt("Minimum Intensity", m_MinIntensity, 0, -1.0e38f, 1.0e38f);
	pScriptDef->Prop_AddFlt("Maxumum Intensity", m_MaxIntensity, 0, -1.0e38f, 1.0e38f);
	pScriptDef->Prop_AddFlt("Transition Time", m_RampTime, 0, -1.0e38f, 1.0e38f);
}









class TLightStrobe : public TDynLightBase, public TControllerItemInterface<TLightStrobe>
{
public:
	int m_StrobeRate;
	float m_MinIntensity;
	float m_MaxIntensity;
	void Prop_Serialize(TScriptDef* pScriptDef);

	TLightStrobe()
	{
		m_StrobeRate = 10;
		m_MinIntensity = 0.0f;
		m_MaxIntensity = 1.0f;
	}
	~TLightStrobe() {}
};
inline void TLightStrobe::Prop_Serialize(TScriptDef* pScriptDef)
{
	pScriptDef->Prop_AddInt("Strobe Rate", m_StrobeRate, 0, INT_MIN, INT_MAX);
	pScriptDef->Prop_AddFlt("Minimum Intensity", m_MinIntensity, 0, -1.0e38f, 1.0e38f);
	pScriptDef->Prop_AddFlt("Maxumum Intensity", m_MaxIntensity, 0, -1.0e38f, 1.0e38f);
}
class TFlorFlicker : public TDynLightBase, public TControllerItemInterface<TFlorFlicker>
{
public:
	float m_FlickerRate;
	void Prop_Serialize(TScriptDef* pScriptDef);



	TFlorFlicker()
	{
		m_FlickerRate = 0.07f;
	}
	~TFlorFlicker() {}
};
inline void TFlorFlicker::Prop_Serialize(TScriptDef* pScriptDef)
{
	pScriptDef->Prop_AddFlt("Chance for Flicker", m_FlickerRate, 0, -1.0e38f, 1.0e38f);
}


class TFastStrobe : public TDynLightBase, public TControllerItemInterface<TFastStrobe>
{
public:
	int m_StrobeRate;
	float m_MinIntensity;
	float m_MaxIntensity;
	void Prop_Serialize(TScriptDef* pScriptDef);

	TFastStrobe()
	{
		m_StrobeRate = 6;
		m_MaxIntensity = 1.0f;
		m_MinIntensity = 0.0f;
	}
	~TFastStrobe() {}
};

inline void TFastStrobe::Prop_Serialize(TScriptDef* pScriptDef)
{
	pScriptDef->Prop_AddInt("Strobe Rate", m_StrobeRate, 0, INT_MIN, INT_MAX);
	pScriptDef->Prop_AddFlt("Minimum Intensity", m_MinIntensity, 0, -1.0e38f, 1.0e38f);
	pScriptDef->Prop_AddFlt("Maxumum Intensity", m_MaxIntensity, 0, -1.0e38f, 1.0e38f);
}


class TFastPulse : public TDynLightBase, public TControllerItemInterface<TFastPulse>
{
public:
	float m_RampRate;
	float m_MinIntensity;
	float m_MaxIntensity;
	float m_RampTime;
	void Prop_Serialize(TScriptDef* pScriptDef);
	TFastPulse()
	{
		m_RampRate = 1.5f;
		m_MaxIntensity = 0.95f;
		m_MinIntensity = 0.05f;
		m_RampTime = 0.1f;
	}
	~TFastPulse() {}
};

inline void TFastPulse::Prop_Serialize(TScriptDef* pScriptDef)
{
	pScriptDef->Prop_AddFlt("Pulse Rate", m_RampRate, 0, -1.0e38f, 1.0e38f);
	pScriptDef->Prop_AddFlt("Minimum Intensity", m_MinIntensity, 0, -1.0e38f, 1.0e38f);
	pScriptDef->Prop_AddFlt("Maxumum Intensity", m_MaxIntensity, 0, -1.0e38f, 1.0e38f);
	pScriptDef->Prop_AddFlt("Tranistion Time", m_RampTime, 0, -1.0e38f, 1.0e38f);
}






















































































class TLightUpdateMode : public TControllerInterface<unsigned int, TDynLightBase>
{
public:
	TLightUpdateMode() { SetTrait(LIGHT_NONE); }
	~TLightUpdateMode() { SetTrait(-1); }
	void SetTrait(unsigned int nTrait);
	void Prop_Serialize(TScriptDef* pScriptDef);
};



inline void TLightUpdateMode::SetTrait(unsigned int nTrait)
{
	switch (m_nTrait) {
	case LIGHT_NONE: m_pData = 0; break;
	case LIGHT_FAST_FLICKER: m_pData = 0; break;
	case LIGHT_FLICKER: m_pData = 0; break;
	case LIGHT_PULSING: delete static_cast<TLightPulsing*>(m_pData); m_pData = 0; break;
	case LIGHT_FIRE: m_pData = 0; break;
	case LIGHT_STROBE: delete static_cast<TLightStrobe*>(m_pData); m_pData = 0; break;
	case LIGHT_ROT_SPOT: delete static_cast<TLightRotSpot*>(m_pData); m_pData = 0; break;
	case LIGHT_FLOR_FLICKER: delete static_cast<TFlorFlicker*>(m_pData); m_pData = 0; break;
	case LIGHT_FAST_STROBE: delete static_cast<TFastStrobe*>(m_pData); m_pData = 0; break;
	case LIGHT_FAST_PULSE: delete static_cast<TFastPulse*>(m_pData); m_pData = 0; break;
	case LIGHT_STRING: delete static_cast<TLightString*>(m_pData); m_pData = 0; break;
	default: m_pData = 0; break;
	}
	m_nTrait = nTrait; switch (m_nTrait) {
	case LIGHT_NONE: m_pData = 0; break;
	case LIGHT_FAST_FLICKER: m_pData = 0; break;
	case LIGHT_FLICKER: m_pData = 0; break;
	case LIGHT_PULSING: m_pData = new TLightPulsing; break;
	case LIGHT_FIRE: m_pData = 0; break;
	case LIGHT_STROBE: m_pData = new TLightStrobe; break;
	case LIGHT_ROT_SPOT: m_pData = new TLightRotSpot; break;
	case LIGHT_FLOR_FLICKER: m_pData = new TFlorFlicker; break;
	case LIGHT_FAST_STROBE: m_pData = new TFastStrobe; break;
	case LIGHT_FAST_PULSE: m_pData = new TFastPulse; break;
	case LIGHT_STRING: m_pData = new TLightString; break;
	default: m_pData = 0; break; }
}

inline void TLightUpdateMode::Prop_Serialize(TScriptDef* pScriptDef)
{
	pScriptDef->_fl_Prop_Controller_Begin("Light Update Modes ", *GetController(), 0, __FILE__, __LINE__)->SetHelpText(""); // the help text is not in the binary
	pScriptDef->Prop_Controller_AddNull("None");
	pScriptDef->Prop_Controller_AddNull("Fast Flicker");
	pScriptDef->Prop_Controller_AddNull("Flicker");
	pScriptDef->_fl_Prop_Controller_Add("Pulsing", TLightPulsing(), __FILE__, __LINE__);
	pScriptDef->Prop_Controller_AddNull("Fire");
	pScriptDef->_fl_Prop_Controller_Add("Strobe", TLightStrobe(), __FILE__, __LINE__);
	pScriptDef->_fl_Prop_Controller_Add("Rotating Spot Light", TLightRotSpot(), __FILE__, __LINE__);
	pScriptDef->_fl_Prop_Controller_Add("Florescent Flicker", TFlorFlicker(), __FILE__, __LINE__);
	pScriptDef->_fl_Prop_Controller_Add("Fast Strobe", TFastStrobe(), __FILE__, __LINE__);
	pScriptDef->_fl_Prop_Controller_Add("Fast Pulse", TFastPulse(), __FILE__, __LINE__);
	pScriptDef->_fl_Prop_Controller_Add("String", TLightString(), __FILE__, __LINE__);
	pScriptDef->Prop_Controller_End();
}

extern char* pLightFlagDesc[];
extern char* pLightMaskDesc[];

enum { LIGHT_AMBIENT, LIGHT_OMNI, LIGHT_SPOT, LIGHT_PARALLEL, LIGHT_SHADER };
enum { LIGHT_IGNORE_DYNAMIC = 0x2, LIGHT_CHARACTER_SHADOWS = 0x8, LIGHT_NO_CHARACTER_SHADOWS = 0x2000 };
enum { DYN_LIGHT_DIRTY = 0x1, DYN_LIGHT_CHARACTER_SHADOWS = 0x2, DYN_LIGHT_IGNORE_DYNAMIC = 0x4, DYN_LIGHT_NO_CHARACTER_SHADOWS = 0x10 };

class TLightDefBase {};

class TLightDefAmbient : public TLightDefBase, public TControllerItemInterface<TLightDefAmbient>
{
public:
	~TLightDefAmbient() {}
	void Prop_Serialize(TScriptDef*) {}
};

class TLightDefOmni : public TLightDefBase, public TControllerItemInterface<TLightDefOmni>
{
public:
	~TLightDefOmni() {}
	void Prop_Serialize(TScriptDef*) {}
};

class TLightDefSpot : public TLightDefBase, public TControllerItemInterface<TLightDefSpot>
{
public:
	~TLightDefSpot() {}
	TLightDefSpot() { innerAngle = 35; outerAngle = 60; }
	void Prop_Serialize(TScriptDef* pScriptDef) { pScriptDef->Prop_AddInt("BrightAngle", innerAngle, 0, 0, 180); pScriptDef->Prop_AddInt("AttenAngle", outerAngle, 0, 0, 180); }
	int innerAngle;
	int outerAngle;
};

class TLightDefParallel : public TLightDefBase, public TControllerItemInterface<TLightDefParallel>
{
public:
	~TLightDefParallel() {}
	TLightDefParallel() { planarRadius = 65536; }
	void Prop_Serialize(TScriptDef* pScriptDef) { pScriptDef->Prop_AddInt("PlaneRadius", planarRadius, 0, 0, 65536); }
	int planarRadius;
};

class TLightDefShader : public TLightDefBase, public TControllerItemInterface<TLightDefShader>
{
public:
	TArray<TBrushSurfacePtrs> aSurfaceList;
	void Prop_Serialize(TScriptDef*) {}
};

class TLightDef : public TControllerInterface<unsigned int, TLightDefBase>, public TControllerItemInterface<TLightDef>
{
public:
	TLightDef();
	~TLightDef();
	void Init();
	static unsigned int GetDynFlags(unsigned int flags);
	TLightDescriptor& Update(const TMatrix4& matrix, bool isDynamic, float intensityScale);
	void ClearDirtyFlag();
	TLightDescriptor* Get();
	void Prop_Serialize(TScriptDef* pScriptDef);
	void SetTrait(unsigned int nTrait);

	float intensity;
	TRGB color;
	int range;
	unsigned int attenuation;
	unsigned int flags;
	unsigned int mix;
	unsigned int mask;
	TLightUpdateMode dynamicUpdate;
	TMatrix4 m_Matrix;
	bool m_bIsMoveable;
	float m_numParticles;
	IPSysBasicParticle* m_Fire;
	bool m_bStop;
	float m_fSlayedIntensity;
	float m_saveIntensityForGhosting;
	unsigned int m_handle;
	float m_currentScale;
	float m_animTime;
	float m_fOriginalIntensity;
	int m_Counter;
	int m_bRamping;
	float m_AccumTime;
	TVector m_Direction;
	TRotation m_Rotation;
};

bool LightBoundCheck(TLightDescriptor* pLight, const TVector& center, float radius, float* getScore, float minScore);

#endif
