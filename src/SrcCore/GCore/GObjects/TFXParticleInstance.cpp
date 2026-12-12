#include "TFXParticleInstance.h"








































































void FindColorPos(float fScalar, int nCount, int& nIndex, float& fPortion)
{
	float fPosition = fScalar * (nCount - 1);
	nIndex = (int)fPosition;
	fPortion = fPosition - nIndex;
}
















TFXParticleInstance::TFXParticleInstance()
{

	m_nBoneIndex = -1;

	m_pParticleList = 0;

	m_pNormalList = 0;

	m_nTickIter = 1;
	m_pEmitter = 0;

	DefaultInstance();
}







TFXParticleInstance::~TFXParticleInstance()
{
	FreeParticles();
	m_Age = 0.0f;
	Cleanup();
}

void TFXParticleInstance::DefaultInstance()
{
	FreeParticles();
	m_fScale = 1.0f;

	m_ptmOffset = 0;



	m_EmissionRemainder = 0.0f;

	m_colorMod.data = 0xffffffff;
	Reset();
}

// UNWRITTEN: void TFXParticleInstance::FreeParticles()
// {













// }
































// UNWRITTEN: void TFXParticleInstance::ChangeState(unsigned char aState, float fTimeToChange)
// {
//   TFXParticleTemplate* pTemplate;

















// }



bool TFXParticleInstance::Init(TFXTemplate* pTemplate) { return SetTemplate(pTemplate); }























// UNWRITTEN: void TFXParticleInstance::SetMesh(TGMMesh* pMesh)
// {
//   TParticleSynthEmitterMesh* pMeshEmitter;











// }

// UNWRITTEN: void TFXParticleInstance::SetMesh(TFXMeshInstance* pFXMeshInstance)
// {
//   TFXMeshTemplate* pMeshTemplate;











































// }





















// UNWRITTEN: void TFXParticleInstance::Reset()
// {













// }
























































// UNWRITTEN: void TFXParticleInstance::UpdateEmitter(TFXParticleTemplate* pParticleTemplate)
// {























// }

// UNWRITTEN: unsigned char TFXParticleInstance::SetTemplate(TFXTemplate* pTemplate)
// {
//   TFXParticleTemplate* pParticleTemplate;
//   TParticleSynthSim* pSim;

































// }

// UNWRITTEN: int TFXParticleInstance::CreateParticles(float aElapsedTime)
// {
//   TParticleSynthBasic* pParticle;
//   TFXParticleTemplate* pTemplate;
//   TParticleSynthCreationParams* pCreator;
//   TParticleSynthParticleParams* pLife;
//   float fFlowRate;
//   float fToCreate;
//   int nActuallyCreate;
//   int nEmitCap;
//   float fTweenPos;
//   TMatrix4 tmTweened;
//   float fVelocity;
//   float tColorPortion;
//   TVector colorMod;
//   unsigned char matrixInterpolate;
//   unsigned char positionInterpolate;
//   TMatrix4* m1;
//   TMatrix4* m2;
//   unsigned int emitterType;
//   TVector pPos;
//   TVector pVel;
//   int ii;
//   float aspect;
//   float pSize;
//   unsigned char pFrame;
//   TColor pColor;
//   unsigned short pColorStart;
//   TRGB color;
//   float lifetime;
//   unsigned short preComputeRotation;
//   unsigned char isZero;
//   TVector v;
//   TVector vCrossed;
//   float fTheta;
//   TVector vNorm;


































































































































































































































































































































// }

// UNWRITTEN: void TFXParticleInstance::UpdateParticles(float aElapsedTime, EParticleList aList)
// {
//   TParticleSynthBasic* pParticleList;
//   TFXParticleTemplate* pTemplate;
//   TParticleSynthBasic* pParticle;
//   TParticleSynthBasic* pPrevParticle;
//   unsigned char applyColorMod;
//   unsigned int colorMod_r;
//   unsigned int colorMod_g;
//   unsigned int colorMod_b;
//   float fParticleAge;
//   unsigned char bNormal;
//   float fRotationAngle;
//   float fScaledTime;
//   float tColorPortion;
//   TRGB colorTemp;
//   int nDelta;
//   TParticleSynthWind* pWind;
//   TParticleSynthCreationParams* pCreator;
//   TParticleSynthParticleParams* pLife;
//   TParticleSynthSim* pSim;
//   float reciprocalSqrt;
//   float moveFactor;
//   TVector vNorm;
//   float invertAge;
//   float invertAge;
//   int alpha;






































































































































































































































// }






















































































bool TFXParticleInstance::IsFinished() const // NONMATCHING: final bool conversion differs
{
	return TFXInstance::IsFinished() && m_nLivingParticleCount + m_nNormalLiving == 0;
}

void TFXParticleInstance::Finish(float fTimeToFinish)
{
	TFXInstance::Finish(fTimeToFinish);
}








bool TFXParticleInstance::IsActive() const
{
	return m_aCurrentState == 5 || m_aNextState == 2 || m_nLivingParticleCount + m_nNormalLiving > 0;
}

void TFXParticleInstance::FreeDependents()
{
	FreeParticles();
}






// UNWRITTEN: int TFXParticleInstance::Tick(float fElapsedTime, IGroupEntity* pParent)
// {
//   TFXParticleTemplate* pTemplate;
//   int ii;
//   unsigned char aState;
//   TParticleSynthSim* pSim;
//   int nTotalParticles;

































































// }

// UNWRITTEN: int TFXParticleInstance::Render(const TMatrix4& tmCamera, const TMatrix4& tmObject, float fFade, const TGRenderParams& params)
// {
//   TFXParticleTemplate* pTemplate;
//   unsigned int groupFlags;
//   int nParticle;
//   unsigned char bWireframe;
//   TParticleRenderAttributes aRenderAttributes;

















































































// }
