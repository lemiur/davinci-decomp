#include "ITriggerInteract.h"
#include "InstanceManager.h"
#include "GO.h"



























IMPLEMENT_INSTANCE(ITriggerInteract, "ITriggerActivate")
ITriggerInteract::ITriggerInteract()
	: m_SlideTime(1.0f)
{


	m_bImediateSequenceTrans = true;


	m_vMeshOffset.Set(0.0f, 0.0f, 0.0f);
	m_fSlideTimer = 0.0f;

	m_bPingpongMode = false;
	m_bStartAtPong = false;
	m_pingpongState = 0;
	m_bHasCollision = true;

	m_pCollisionContainer = 0;
}

ITriggerInteract::~ITriggerInteract()
{

}

void ITriggerInteract::Event_Delete()
{
	if (m_pCollisionContainer)
	{
		TGO::Object_Delete(m_pCollisionContainer);
		m_pCollisionContainer = 0;
	}
	ITriggerActivate::Event_Delete();
}

// UNWRITTEN: unsigned char ITriggerInteract::Init()
// {



































// }

// UNWRITTEN: void ITriggerInteract::Prop_Serialize()
// {





// }

// UNWRITTEN: void ITriggerInteract::Start(ICharacter* pCharacter)
// {






















// }

// UNWRITTEN: void ITriggerInteract::StartAnimation()
// {










// }

// UNWRITTEN: TMatrix4 ITriggerInteract::GetDesiredCharacterMatrix(ICharacter* pCharacter, float fElapsed)
// {
//   TMatrix4 mLever;
//   TMatrix4 m;
//   TMatrix4 deltaInv;
//   TMatrix4 mRet;

















// }

// UNWRITTEN: void ITriggerInteract::SlideCharacter(float elapsed)
// {
//   TVector vTargetPosition;
//   TVector vOldPosition;
//   TVector vCurrentPosition;
//   TQuat qTarget;
//   TQuat qOld;
//   TQuat qCurrent;
//   float bDoneSliding;
//   float fRatio;
//   TCollision output;
//   TVector vDelta;
//   TRotation rot;
























































// }

TMatrix4 ITriggerInteract::GetMeshMatrix()
{
	return m_meshToTriggerMat * Mtx_GetWorld();
}

// UNWRITTEN: void ITriggerInteract::Render(const TGRenderParams& params)
// {



































// }

// UNWRITTEN: void ITriggerInteract::UnTrigger()
// {










// }

// UNWRITTEN: unsigned char ITriggerInteract::CanApplyTo(ICharacter* pCharacter)
// {










// }

bool ITriggerInteract::SerializeSaveGame(TArchive& aArchive)
{
	if (!ITriggerActivate::SerializeSaveGame(aArchive))
		return false;
	int n = m_pingpongState;
	aArchive << n;
	m_pingpongState = n;

	return true;
}
