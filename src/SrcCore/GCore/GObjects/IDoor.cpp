// Line table: IDoor.h, StdDynArray.hpp, InstanceManager.h








































// UNWRITTEN: unsigned char TDoorSounds::Init(int nID)
// {


















// }


























// UNWRITTEN: TDoorControl::TDoorControl(const TVector& worldLocationAddress)
// {






















// }
// UNWRITTEN: unsigned char TDoorControl::Init(IObject* pOwner)
// {
//   IBrushPersistent* pBrush;
//   TVector cMin;
//   TVector cMax;
//   TVector vCenter;
//   TMatrix4 tm1;
//   TMatrix4 tmTransform;
//   TVector v1;
//   TMatrix4 tm2;
//   TVector v2;




































// }













// UNWRITTEN: void TDoorControl::Prop_Serialize(TScriptDef* pScriptDef)
// {




















// }





























// UNWRITTEN: void TDoorControl::Tick(float time, bool runningCinematics)
// {





































// }

// UNWRITTEN: unsigned char TDoorControl::CharacterNearbye()
// {
//   TArray dChar;










// }




















































































// UNWRITTEN: void TDoorControl::SetState(unsigned int _state, float data)
// {

















































// }














// UNWRITTEN: char* IDoor::GetScriptName() const { }




// UNWRITTEN: IDoor::IDoor()
// {






















// }
// UNWRITTEN: IDoor::~IDoor()
// {
// }

// UNWRITTEN: unsigned char IDoor::Init()
// {






// }

// UNWRITTEN: unsigned char IDoor::InitModifyNetworkOn()
// {

// }

// UNWRITTEN: CINESTATE IDoor::Cine_Play(CINESTATE nNewState, bool bRelative)
// {
//   CINESTATE bReturn;
// }


// UNWRITTEN: void IDoor::ModifyPath(TPathNodeConnection& connection)
// {
//   TArray dList;

























// }

// UNWRITTEN: unsigned char IDoor::IsOpen()
// {

// }

// UNWRITTEN: unsigned char IDoor::IsBlocked()
// {

// }

// UNWRITTEN: void IDoor::Prop_Serialize()
// {






// }
// UNWRITTEN: void IDoor::Tick(const TGTickParams& params)
// {
//   TMatrix4 tmThis;
//   TMatrix4 tmInverse;
//   TArray dChild;
//   int ii;
//   TChildData aData;
//   TMatrix4 tmChild;

















































// }
// UNWRITTEN: void IDoor::Trigger()
// {





// }
// UNWRITTEN: void IDoor::UnTrigger()
// {



// }

// UNWRITTEN: unsigned char IDoor::Sleep_AttemptToSleep()
// {

// }






















// UNWRITTEN: unsigned char IDoor::Render_Init(TRenderGameData* pData)
// {







// }

// UNWRITTEN: void IDoor::Event_TakeDamage(TEventParams_TakeDamage& params)
// {






// }

// UNWRITTEN: void IDoor::Event_Bump(const TEventParams_Bump& params, TEventOutput_Bump& output)
// {
//   TVector delta;



















































































// }

// UNWRITTEN: void IDoor::GetAsTarget(TGTargetProspect& aProspect, const IObject* pTriggerer, const TGTargeterTransform& aTransform) const
// {



// }


























// UNWRITTEN: unsigned char IDoor::SerializeSaveGame(TArchive& aArchive)
// {
//   TMatrix4 m;







// }
