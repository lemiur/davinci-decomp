#include "IPickupDaVinci.h"
#include "InstanceManager.h"






















// UNWRITTEN: char* IPickupDaVinci::GetScriptName() const { }
























// UNWRITTEN: IPickupDaVinci::IPickupDaVinci()
// {


































// }




// UNWRITTEN: unsigned char IPickupDaVinci::Init()
// {
//   TVector center;
//   float radius;
//   TCollisionParams_Sphere sphere;





















































// }

// UNWRITTEN: unsigned char IPickupDaVinci::SerializeSaveGame(TArchive& archive)
// {
//   unsigned char hasCinematics;
//   TString pickupName;
//   EntityInfo* info;


































// }

// UNWRITTEN: unsigned char IPickupDaVinci::CanPickup(ICharacter* character) const
// {







// }

// UNWRITTEN: void IPickupDaVinci::Tick(const TGTickParams& params)
// {
//   ICharacterDaVinci* player;
//   TVector path;












// }

// UNWRITTEN: void IPickupDaVinci::Ghost()
// {

// }

// UNWRITTEN: void IPickupDaVinci::UnGhost()
// {

// }

// UNWRITTEN: void IPickupDaVinci::BePickedUp(ICharacter* pCharacter)
// {



// }

















// UNWRITTEN: void TSimplePickup::XML_Serialize(TXMLPropertyFormatter& f)
// {









// }

// UNWRITTEN: void IPickupDaVinci::SetupPickup()
// {






























// }

// UNWRITTEN: void IPickupDaVinci::LoadSetupProperties()
// {
//   char* name;
//   TSimplePickup* info;
//   TString tag;
//   TString descriptionTag;


















// }




















// UNWRITTEN: void IPickupDaVinci::Prop_Serialize()
// {
















// }

// UNWRITTEN: void IPickupDaVinci::Event_Die(TEventParams_Die& params)
// {






// }





































// UNWRITTEN: void IPickupDaVinci::Event_ComeToRest(IObject* restUponObject)
// {






// }












// UNWRITTEN: unsigned char IPickupDaVinci::UsePickup()
// {
//   ICharacterDaVinci* currentPlayer;
//   TArray triggers;
//   int i;
//   IPickupUseListener* trig;
//   ITriggerActivateDVC* failTrigger;
//   int i;




































































// }

// UNWRITTEN: /* static */ IPickupDaVinci* IPickupDaVinci::Combine(IPickupDaVinci* firstPickup, IPickupDaVinci* secondPickup)
// {
//   TIDString result;
//   unsigned char destroyItem1;
//   unsigned char destroyItem2;
//   TArray listeners;
//   int i;
//   ICharacter* currentPlayer;
//   IPickupDaVinci* pNewPickup;























// }




// UNWRITTEN: void IPickupDaVinci::InitInLevel()
// {









// }




// UNWRITTEN: void IPickupDaVinci::BeHeld(ICharacter* pCharacter, bool bShow)
// {

// }




// UNWRITTEN: unsigned char IPickupDaVinci::StraightToInventory(IPickup*) const { }




// UNWRITTEN: void IPickupDaVinci::BeDropped()
// {












// }



















// UNWRITTEN: void IPickupDaVinci::Render_GetCustomAmbient(TRGBA& ambient, const TGRenderParams& params)
// {

// }




// UNWRITTEN: void IPickupDaVinci::Render(const TGRenderParams& params)
// {

// }














// UNWRITTEN: char* IPickupDaVinci::GetPickupRuleName() const
// {

// }


// UNWRITTEN: void IPickupDaVinci::GetCollisionResponseParams(const TEventParams_Bump& bumpParams, TCollisionResponseParams& aParams)
// {















// }





// UNWRITTEN: void IPickupDaVinci::Event_MakeNoise(const TEventParams_Bump*)
// {
//   ICharacter* pExpectedThrower;


// }








// UNWRITTEN: void IPickupDaVinci::ModifyAttackData(TAttackCollision& data)
// {





// }

// UNWRITTEN: void IPickupDaVinci::MirroredRender(const TMatrix4& reflectMtx, const TGRenderParams& params)
// {
//   unsigned char saveFixUpRenderPosition;








// }

IMPLEMENT_INSTANCE(IPickupRespawnManager, "IEntity")
IPickupRespawnManager::IPickupRespawnManager()
{
	managerFlags |= MANAGER_SINGLETON | 0x8;
}

// UNWRITTEN: void IPickupRespawnManager::Tick(const TGTickParams& params)
// {
//   int i;











// }










IMPLEMENT_INSTANCE(IPickupCombinationListener, "IEntity")
IPickupCombinationListener::IPickupCombinationListener()
{
}

// UNWRITTEN: void IPickupCombinationListener::Prop_Serialize()
// {




// }



















void IPickupCombinationListener::SlayEd_QueryDrawInfo(TArray<TInstRenderData*>&) { }

IMPLEMENT_INSTANCE(IPickupUseListener, "ITrigger")
IPickupUseListener::IPickupUseListener()
{
	m_destroyItemWhenUsed = true;
}

// UNWRITTEN: void IPickupUseListener::Prop_Serialize()
// {



// }


























void IPickupUseListener::SlayEd_QueryDrawInfo(TArray<TInstRenderData*>&) { }


IMPLEMENT_INSTANCE(IGlintManager, "IObject")
IGlintManager::IGlintManager()
{
	Sleep_Allow(false);
	managerFlags |= MANAGER_SINGLETON | 0x8;
}

// UNWRITTEN: void IGlintManager::Tick(const TGTickParams& params)
// {
//   int i;
//   TGlint& glint;
//   TArray& renderables;
//   int j;
//   IPickupDaVinci* p;
//   TMatrix4 world;





































// }

// UNWRITTEN: void IGlintManager::AddGlint(IPickupDaVinci* pickup, const TIDString& glintId)
// {
//   int i;
//   TFXHandle* fx;
//   TGlint glint;




















// }
