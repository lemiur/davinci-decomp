#include "ITriggerActivate.h"
#include "InstanceManager.h"































IMPLEMENT_INSTANCE(ITriggerActivate, "ITriggerBound")
ITriggerActivate::ITriggerActivate() // NONMATCHING: needs default constructors in GMMeshSpec.h and GotoPt.h
	: m_bTriggeredFromScript(false), m_LockInput(true), m_pMesh(0)
{


	managerFlags |= 0x20080;

	m_tiRequiredHeldItem = TTypeInfoPrim();
	m_tiSwapHeldItemFor = TTypeInfoPrim();
	m_meshSpec.m_file.SetPath("Items");
	m_bAutomatic = false;
	m_bUseDirection = true;
	m_pSlideCharacter = 0;
	m_bEquipItem = true;
	m_bPutHeldItemAway = false;
	m_delayTime = 1.0f;
	m_waitTime = 0.0f;
	m_bActivated = false;
	m_renderClassify = 1;
	m_bGhostAfterTrigger = false;
	m_turnSpeed = 12.0f;
	m_moveSpeed = 10.0f / 3.0f;
	m_requiredRange = 0.0f;
	m_preventTime = 0.0f;
	m_testAgainst = 0x8;
	m_pLastUsedItem = 0;
	m_pLastUseCharacter = 0;
	m_bUseUpItem = false;
	m_bAlwaysActivate = false;
	m_restoreItemID = 0;
	m_bRestoreOriginalItem = false;

	m_bCheckRequiredItemIsReady = false;
	m_meshToTriggerMat.Identity();
	m_bImediateSequenceTrans = false;

	m_offset.Set(0.0f, 0.0f, 0.0f);



	Sleep_Allow(false);
}

ITriggerActivate::~ITriggerActivate()
{

}
































// UNWRITTEN: void ITriggerActivate::Event_Delete()
// {






// }

void ITriggerActivate::SetMeshToTriggerMat(const TMatrix4& input)
{
	m_meshToTriggerMat = input;
}

// UNWRITTEN: unsigned char ITriggerActivate::Mesh_Get(TGMMeshSpec*& spec, TGMMesh*& mesh)
// {



// }

// UNWRITTEN: unsigned char ITriggerActivate::Init()
// {
//   TMatrix4 saveMatrix;
//   TMatrix4 baseMatrix;


























// }


// UNWRITTEN: void ITriggerActivate::Render(const TGRenderParams& params)
// {
//   TMatrix4& csToRender;
//   TMatrix4 baseMatrix;
//   TLightingDesc* pLighting;





















// }




// UNWRITTEN: void ITriggerActivate::Mtx_SetWorld(const TMatrix4& input)
// {
//   TMatrix4 baseMatrix;






// }




// UNWRITTEN: void ITriggerActivate::SerializeProperties(TArchive& aArchive)
// {



// }















// UNWRITTEN: void ITriggerActivate::Trigger()
// {
//   IPickup* pPickupNew;

























// }

// UNWRITTEN: void ITriggerActivate::Prop_Serialize()
// {




























// }

void ITriggerActivate::Ghost()
{
	if (m_waitTime > 0.0f)
		m_bGhostAfterTrigger = true;
	else
		ITriggerBound::Ghost();
}

// UNWRITTEN: unsigned char ITriggerActivate::SatisfyInventoryRequirements(ICharacter* pCharacter)
// {
//   int i;
//   int n;
//   int i;
//   int n;






















































// }

// UNWRITTEN: IPickup* ITriggerActivate::ItemToEquip(ICharacter* pCharacter)
// {
//   int i;
//   int n;
//   int i;
//   int n;






















// }
















// UNWRITTEN: void ITriggerActivate::RestoreItem(IPickup* pPickup)
// {



// }














// UNWRITTEN: void ITriggerActivate::SlideCharacter(float deltaTime)
// {
//   TVector targetPosition;
//   TVector delta;
//   float dist;
//   unsigned char bDoneMoving;
//   TMatrix4& from;
//   float fromAngle;
//   TMatrix4& to;
//   float toAngle;
//   TVector delta;
//   float diff;
//   unsigned char bDoneTurning;
//   float a;
//   TRotation rot;

























































// }

// UNWRITTEN: unsigned char ITriggerActivate::CanApplyTo(ICharacter* pCharacter)
// {






// }

// UNWRITTEN: unsigned char ITriggerActivate::FadeHeldItem(ICharacter* pCharacter)
// {
//   TScrSequence* pSequence;








// }











// UNWRITTEN: IPickup* ITriggerActivate::RequireTakeOut(ICharacter* pCharacter)
// {
//   IPickup* pItemToEquip;











// }

// UNWRITTEN: void ITriggerActivate::Start(ICharacter* pCharacter)
// {
//   TCommandManager* pCommandManager;
















































// }

// UNWRITTEN: void ITriggerActivate::Event_Touch(const TEventParams_Touch& params)
// {













// }

// UNWRITTEN: void ITriggerActivate::Tick(const TGTickParams& params)
// {




































// }

// UNWRITTEN: void ITriggerActivate::GetAsTarget(TGTargetProspect& aProspect, const IObject* pTriggerer, const TGTargeterTransform& aTransform) const
// {
//   ITriggerActivate* pThis;
//   IObject* pObject;
































// }

// UNWRITTEN: TString ITriggerActivate::GetSequenceName()
// {
//   TString sequence;













// }

// UNWRITTEN: TScrSequence* ITriggerActivate::GetSequence(ICharacter* pCharacter)
// {
//   TString sequence;
//   TScrSequence* pSequence;



// }

// UNWRITTEN: void ITriggerActivate::GatherSequences(TSequenceUsageTracker* pSequences)
// {
//   TString seq1;
//   TString seq2;
//   ICharacter* pCharacter;



















// }

// UNWRITTEN: void ITriggerActivate::Execute(ICharacter* pCharacter)
// {






















// }

// UNWRITTEN: void ITriggerActivate::Completed()
// {
//   TString temp;
//   TCommandManager* pCommandManager;
//   IPickup* pPickup;


























// }

// UNWRITTEN: unsigned char ITriggerActivate::SerializeSaveGame(TArchive& aArchive)
// {









// }

const char* ITriggerActivate::GetIconName()
{
	return "TriggerActivate";
}
