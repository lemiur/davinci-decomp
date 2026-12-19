// ILensFlare.cpp -- lens flare elements and their world object.

#include "ILensFlare.h"
#include "GO.h"
#include "stdMemory.h"
#include "StdSimple.h"
#include "EGInterface.h"
#include "stdglobalparticleinterface.h"

#define FX_IMPLEMENT_SCRIPT(Type, Parent) \
	TScriptDefTemplate<Type> __s_##Type##ScriptDef(#Type, #Parent); \
	TScriptDef* Type::GetScriptDef() { return &__s_##Type##ScriptDef; } \
	unsigned int Type::GetScriptSize() { return sizeof(Type); } \
	const char* Type::GetScriptName() const { return #Type; }

enum { FLARE_MANAGER_FLAGS = 0x400001, FLARE_GROUP = 5, FLARE_CLASSIFY = 12 };
const float DEG_TO_RAD = 0.0174532924f;






// UNWRITTEN: void TLens_GlowElement::Prop_Serialize(TScriptDef* pScriptDef)
// {






// }

























// UNWRITTEN: void TLens_ReflectElement::Prop_Serialize(TScriptDef* pScriptDef)
// {


// }




















void TLensGlow::Prop_Serialize(TScriptDef* pScriptDef)
{
	TArray<const char*> dLensTextures;
	IStandard->base.pIF->pParticleSynth->GetLensFlareTextures(dLensTextures);
	pScriptDef->Prop_AddDrpStr("Glow Texture", m_strGlowTxr, 0, dLensTextures)->SetSlayEdPropType(3);
	pScriptDef->Prop_AddFlt("Fade Distance", m_fFadeDistance, 0, 0.0f, 1.0e38f);
	pScriptDef->Prop_AddFlt("Pull Distance", m_fPullDistance, 0, 0.0f, 1.0e38f);
	pScriptDef->_fl_Prop_AddGrpList("Lens Glows", m_dGlowElements, 16, 0, __FILE__, __LINE__)->SetSlayEdPropType(3);
}





void TLensReflect::Prop_Serialize(TScriptDef* pScriptDef)
{
	TArray<const char*> dLensTextures;
	IStandard->base.pIF->pParticleSynth->GetLensFlareTextures(dLensTextures);
	pScriptDef->Prop_AddDrpStr("Reflection Texture", m_strReflectionsTxr, 0, dLensTextures)->SetSlayEdPropType(3);
	pScriptDef->_fl_Prop_AddGrpList("Lens Reflections", m_dReflectElements, 32, 0, __FILE__, __LINE__)->SetSlayEdPropType(3);
}





void TLensFlare_RenderOpts::Init()
{
	m_fFadeInTimeInv = 1.0f / m_fFadeInTime;
	m_fFadeOutTimeInv = 1.0f / m_fFadeOutTime;
	m_fWashoutAngleInv = 1.0f / (DEG_TO_RAD * m_fWashoutAngle);

	m_fDistanceFadeBeginSq = m_fDistanceFadeBegin * m_fDistanceFadeBegin;
	m_fDistanceFadeEndSq = m_fDistanceFadeEnd * m_fDistanceFadeEnd;

	if (m_fFadeInTimeInv == 0.0f) m_fFadeInTimeInv = 0.000001f;
	if (m_fFadeOutTimeInv == 0.0f) m_fFadeOutTimeInv = 0.000001f;
	if (m_fWashoutAngleInv == 0.0f) m_fWashoutAngleInv = 0.000001f;
}

void TLensFlare_RenderOpts::Prop_Serialize(TScriptDef* pScriptDef)
{
	pScriptDef->Prop_AddFlt("Visibility-test Time", m_fVisibilityTestTime, 0, 0.0f, 10.0f)->nSlayEdPropType = 1;
	pScriptDef->Prop_AddFlt("Fade IN Time", m_fFadeInTime, 0, 0.0f, 10.0f);
	pScriptDef->Prop_AddFlt("Fade OUT Time", m_fFadeOutTime, 0, 0.0f, 10.0f);
	pScriptDef->Prop_AddFlt("Fade Angle Begin", m_fViewFadeAngleBegin, 0, 0.0f, 100.0f)->nSlayEdPropType = 1;
	pScriptDef->Prop_AddFlt("Fade Angle End", m_fViewFadeAngleEnd, 0, 0.0f, 100.0f)->nSlayEdPropType = 1;
	pScriptDef->Prop_AddFlt("Fade Distance Begin", m_fDistanceFadeBegin, 0, -1.0e38f, 1.0e38f)->nSlayEdPropType = 1;
	pScriptDef->Prop_AddFlt("Fade Distance End", m_fDistanceFadeEnd, 0, -1.0e38f, 1.0e38f)->nSlayEdPropType = 1;

	pScriptDef->Prop_AddFlt("Washout Angle", m_fWashoutAngle, 0, 0.0f, 90.0f);
	pScriptDef->Prop_AddFlt("Washout Max Alpha", m_fMaxWashAlpha, 0, 0.0f, 1.0f);

	pScriptDef->Prop_AddFlt("Distance to begin screen edge fade (%)", m_fEdgeFadeDistance, 0, 0.0f, 100.0f)->nSlayEdPropType = 1;
	pScriptDef->Prop_AddFlt("Bounding Sphere", m_fBoundSphere, 0, 0.0f, 10000)->nSlayEdPropType = 1;


	pScriptDef->_fl_Prop_AddFlg_Begin("Options", m_flgOptions, 0, __FILE__, __LINE__);
	pScriptDef->Prop_AddFlgBit("Wash-out screen when centered", m_flgOptions, 0, 2)->nSlayEdPropType = 1;
	pScriptDef->Prop_AddFlgBit("Fade based on angle", m_flgOptions, 0, 1)->nSlayEdPropType = 1;
	pScriptDef->Prop_AddFlgBit("Shrink Glow on Fade", m_flgOptions, 0, 16)->nSlayEdPropType = 1;
	pScriptDef->Prop_AddFlgBit("Occluded by Characters", m_flgOptions, 0, 4)->nSlayEdPropType = 1;
	pScriptDef->Prop_AddFlgBit("Occluded by Scene", m_flgOptions, 0, 8)->nSlayEdPropType = 1;
	pScriptDef->Prop_AddFlgBit("Glow on LENS", m_flgOptions, 0, 32)->nSlayEdPropType = 1;

	pScriptDef->Prop_AddFlg_End();
}




TLensFlare::TLensFlare()
	: m_hndGlowTxr(0), m_usGlowCount(0), m_pGlowList(0), m_hndReflectionsTxr(0), m_usReflectCount(0), m_pReflectionList(0), m_bIsPositionDirty(true)
{
	m_fTimeToCheckVisibility = m_aRenderOptions.m_fVisibilityTestTime;
	m_aState = EOff;

	m_fFadeValue = 1.0f;
	m_aGlowRenderType = 0;
	m_fStateTime = 0.0f;
}

TLensFlare::~TLensFlare()
{
	Cleanup();
}
TLensFlare& TLensFlare::operator=(const TLensFlare& aSrc) // NONMATCHING: Clear folds the array base into member offsets
{


	m_strLensFlareName = aSrc.m_strLensFlareName;




	m_aGlow.m_strGlowTxr = aSrc.m_aGlow.m_strGlowTxr;
	m_aGlow.m_dGlowElements.Clear();
	for (int ii = 0; ii < aSrc.m_aGlow.m_dGlowElements.Length(); ++ii)
	{
		m_aGlow.m_dGlowElements.Add(aSrc.m_aGlow.m_dGlowElements[ii]);
	}


	m_aReflect.m_strReflectionsTxr = aSrc.m_aReflect.m_strReflectionsTxr;
	m_aReflect.m_dReflectElements.Clear();
	for (int ii = 0; ii < aSrc.m_aReflect.m_dReflectElements.Length(); ++ii)
	{
		m_aReflect.m_dReflectElements.Add(aSrc.m_aReflect.m_dReflectElements[ii]);
	}

	m_flgOptions = aSrc.m_flgOptions;

	m_aRenderOptions = aSrc.m_aRenderOptions;


	m_hndGlowTxr = 0;
	m_usGlowTxrCount = 1;
	m_usGlowCount = 0;
	m_pGlowList = 0;

	m_hndReflectionsTxr = 0;
	m_usReflectTxrCount = 1;
	m_usReflectCount = 0;
	m_pReflectionList = 0;

	m_aState = EOff;

	m_tmMatrix = aSrc.m_tmMatrix;
	m_bIsPositionDirty = true;

	m_fFadeValue = 1.0f;
	m_aGlowRenderType = 0;

	return *this;
}

TLensFlare::TLensFlare(const TLensFlare& aSrc)
{
	if (this != &aSrc) *this = aSrc;
}

// UNWRITTEN: void TLensFlare::Cleanup()
// {











// }


// UNWRITTEN: unsigned char TLensFlare::Init()
// {






























































// }


























// UNWRITTEN: unsigned char TLensFlare::Init_PoolProperties()
// {
//   TParticleSynthBasic* pGlow;
//   TParticleSynthBasic* pReflection;
//   int ii;
//   int ii;











































static inline bool TextureNameEmpty(const TString& name)
{
	return !(*name && name.Length());
}

static inline int FindFrameCountMarker(const TString& name)
{
	const char* texture = *name;
	const char* marker = StrStr(texture, "_fc");
	return marker ? marker - texture : -1;
}




// }

void TLensFlare::CalculateTextureFrameCounts()
{
	if (!TextureNameEmpty(m_aGlow.m_strGlowTxr))
	{
		int pos = FindFrameCountMarker(m_aGlow.m_strGlowTxr);
		if (pos > 0)
		{

			TString strPos("%s", *m_aGlow.m_strGlowTxr + (pos + 3));
			m_usGlowTxrCount = strPos.ToInt();
		}
		else
		{
			m_usGlowTxrCount = 1;
		}
	}
	else
	{
		m_usGlowTxrCount = 1;
	}

	if (!TextureNameEmpty(m_aReflect.m_strReflectionsTxr))
	{
		int pos = FindFrameCountMarker(m_aReflect.m_strReflectionsTxr);
		if (pos > 0)
		{


			TString strPos("%s", *m_aReflect.m_strReflectionsTxr + (pos + 3));
			m_usReflectTxrCount = strPos.ToInt();
		}
		else
		{
			m_usReflectTxrCount = 1;
		}
	}
	else
	{
		m_usReflectTxrCount = 1;
	}
}


















// UNWRITTEN: unsigned char TLensFlare::Apply_ScreenEdgeFade()
// {
//   TVector2 vScreenCoord;
//   float fWidth;
//   float fHeight;
//   float fWidthSpace;
//   float fHeightSpace;






































// }


































































// UNWRITTEN: void TLensFlare::UpdateLens(float fTimeElapsed, const TMatrix4& tmCamera)
// {
//   float fDistanceFade;
//   TVector vLensDir;
//   float fDistanceFromCameraSq;
//   float fAngleFade;
//   float fTheta;
//   float fMappedAngle;
//   TCollision aCollision;
//   TVector startPoint;
//   TVector endPoint;
//   unsigned char bInvis;
//   IObject* pHitObject;
//   IBrushPersistent* pBrush;
//   float fFadeValue;
//   TVector vPosLight;
//   TVector vPosCamera;
//   TVector vDirCamera;
//   TVector vPosCenter;
//   TVector vLightDir;
//   float fDot;
//   TVector vAxis;
//   TVector vReflPos;
//   TParticleSynthBasic* pReflection;
//   TVector glowPos;
//   TVector vCamVector;
//   float fDistance;
//   float fDot;
//   TParticleSynthBasic* pGlow;
//   float fFinalAlpha;
//   float fFinalAlpha;








































































































































































































































// }

// UNWRITTEN: void TLensFlare::UpdatePosition(const TMatrix4& tmMatrix)
// {






// }





























































// UNWRITTEN: void TLensFlare::Render(const TGRenderParams& params, const TMatrix4& tmCamera)
// {
//   TParticleRenderAttributes aRenderAttribs;


















// }

// UNWRITTEN: void TLensFlare::Render(const TGRenderParams& params, const TMatrix4& tmCamera, const TRGBA& washOutColor)
// {
//   TParticleRenderAttributes aRenderAttribs;
//   TVector cameraToLight;
//   float fDotCameraLight;
//   float angleToLight;
//   TRGBA rgbaWashout;
//   float fDot;
//   float angle;






































// }


















































void TLensFlare::Prop_Serialize(TScriptDef* pScriptDef)
{
	pScriptDef->Prop_AddStr("Lensflare Name", m_strLensFlareName, 0);
	pScriptDef->_fl_Prop_AddGrp("Glow Properties", m_aGlow, 0, __FILE__, __LINE__);
	pScriptDef->_fl_Prop_AddGrp("Reflection Properties", m_aReflect, 0, __FILE__, __LINE__);
	pScriptDef->_fl_Prop_AddGrp("Render Options", m_aRenderOptions, 0, __FILE__, __LINE__);


	pScriptDef->Prop_AddTfm("CopiedWorldPosition", m_tmMatrix, 6);
}

































FX_IMPLEMENT_SCRIPT(ILensFlare, IEntity)
ILensFlare::ILensFlare()
	: m_fLength(0.0f), m_nQuantity(1), m_bLockToWorld(true), m_washOutColor(1.0f, 1.0f, 1.0f, 1.0f)
{

	m_pLensFlare = &m_aLensFlare;


	managerFlags |= FLARE_MANAGER_FLAGS;
	managerSortOrder = FLARE_GROUP;
	m_renderClassify = FLARE_CLASSIFY;
}

ILensFlare::~ILensFlare()
{
	Cleanup();
}

void ILensFlare::Cleanup()
{
	if (m_pLensFlare) m_pLensFlare->Cleanup();
}

















// UNWRITTEN: /* static */ unsigned char ILensFlare::Init_Pool(TParticleSynthBasic*& pPool, int nCount)
// {
//   unsigned char bSuccess;
//   int nCreated;
//   int ii;



































// }


































































bool ILensFlare::Init()
{
	if (!IEntity::Init())
		return false;




	if (m_pLensFlare)
		return m_pLensFlare->Init();













	return true;
}




void ILensFlare::PreRender(const TGPreRenderParams&) {}





void ILensFlare::PostRender(const TGRenderParams&) {}

// UNWRITTEN: void ILensFlare::Render(const TGRenderParams& params)
// {
//   TMatrix4 tmCamera;



















// }

bool ILensFlare::Render_Init(TRenderGameData* pData)
{
	if (!IEntity::Render_Init(pData))
		return false;


	m_boundSphere.m_currentCenter = Mtx_GetPosition();
	m_boundSphere.m_currentRadius = m_pLensFlare->m_aRenderOptions.m_fBoundSphere;

	pData->SetGroup(FLARE_GROUP);
	pData->m_pBoundSphere = &m_boundSphere;

	return true;
}



void ILensFlare::Render_ModifyBoundSphere(const TVector&, float) {}



void ILensFlare::Tick(const TGTickParams&) {}

void ILensFlare::Prop_Serialize()
{
	IEntity::Prop_Serialize();


	GetScriptDef()->_fl_Prop_AddGrp("LensFlare", m_aLensFlare, 0, __FILE__, __LINE__);




	GetScriptDef()->Prop_AddFlt("Length", m_fLength, 0, 0.0f, 1.0e38f)->nSlayEdPropType = 1;
	GetScriptDef()->Prop_AddInt("Copies", m_nQuantity, 0, 0, 100)->nSlayEdPropType = 1;
	GetScriptDef()->Prop_AddBool("Lock to World", m_bLockToWorld, 0)->nSlayEdPropType = 2;
	GetScriptDef()->Prop_AddClr("Wash Out Color", (TRGB&)m_washOutColor.r, 0); // the TRGBA's r, g, b as one TRGB
	m_washOutColor.a = 1.0f;
}
