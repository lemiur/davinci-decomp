// Line table: IPickup.h, ps2_vu0.h, StdDynArray.hpp, InstanceManager.h

























































































































































































































































































































































































































































// UNWRITTEN: /* static */ void IPickup::PrecachePickups()
// {
//   TArray dList;
//   int i;
//   int n;
//   TScriptDef* pDef;
//   IPickup* pInst;
//   unsigned char bInitSuccess;
//   int countToPickup;
//   TString itemName;
//   int n;











































































// }






// UNWRITTEN: /* static */ void IPickup::UncachePickups() { }

















































// UNWRITTEN: TVector TVelocityIterpreter::GetVelocity()
// {
//   int ixOld;






















// }







// UNWRITTEN: char* IPickup::GetScriptName() const { }
// UNWRITTEN: IPickup::IPickup()
// {
















































































































































// }

// UNWRITTEN: IPickup::~IPickup()
// {
//   int n;


















// }

// UNWRITTEN: void IPickup::SetWeaponData(TAIWeaponData& data)
// {



// }
// UNWRITTEN: unsigned char IPickup::BlocksWeapons(int type)
// {






// }

// UNWRITTEN: unsigned char IPickup::PersistBetweenLevels(bool)
// {

















// }


// UNWRITTEN: void IPickup::Event_UsedOnDoor()
// {












// }





// UNWRITTEN: void IPickup::Event_Grabbed(ICharacter*, bool) { }








// UNWRITTEN: unsigned char IPickup::CountsForMaximum(IPickup* pPickup)
// {

// }

// UNWRITTEN: unsigned char IPickup::MustStayInHand(ICharacter* pOwner)
// {
//   TArray& dpItems;
//   int count;
//   int n;



















// }

// UNWRITTEN: unsigned char IPickup::ExceedsMaximum(ICharacter* pOwner)
// {
//   TArray& dpItems;
//   int count;
//   int n;














// }

// UNWRITTEN: unsigned char IPickup::MatchDialogCondition(const char* pName)
// {
//   TString name;
//   TString name;
//   TScriptDef* pDef;
//   TTypeInfoPrim runTimeID;






















// }





// UNWRITTEN: unsigned char IPickup::Condition(int) { }

// UNWRITTEN: float IPickup::GetRenderAlpha(const TGRenderParams& params, const TVector&, bool, int)
// {
//   ICharacter* pOwner;











// }

// UNWRITTEN: unsigned char IPickup::Sleep_AttemptToSleep()
// {









// }









// UNWRITTEN: void IPickup::PrecacheOptionalMeshes()
// {
//   TArray dTypes;
//   TWeaponPropertyReader* weaponPropertyReader;
//   int n;
//   TGMAnimMesh* pMesh;
//   TGMMeshSpec meshSpec;
//   TWeaponProperties weaponProperties;
//   TString queryName;
























// }

// UNWRITTEN: void IPickup::DelayedInit()
// {

// }

// UNWRITTEN: /* static */ void IPickup::ResetStatics()
// {




// }






















// UNWRITTEN: unsigned char IPickup::Init()
// {
//   unsigned char bFindInInitedItems;
//   int n;
















































































































































// }

// UNWRITTEN: void IPickup::InitInLevel()
// {

// }





// UNWRITTEN: void IPickup::Mtx_SetWorld(const TMatrix4& input)
// {
//   TVector delta;












// }




// UNWRITTEN: void IPickup::Break()
// {
//   TGDamage damage;


// }

// UNWRITTEN: void IPickup::UpdateFX(const TMatrix4& tmWorld)
// {




// }

// UNWRITTEN: unsigned char IPickup::SpawnParticleEventProcessor(const TIDString& strAttachment, const TIDString&)
// {
//   unsigned char bReturn;
//   TFXHandle* pFXEvent;











// }

// UNWRITTEN: unsigned char IPickup::SetAnimation(TString name, bool bLoop, float speed)
// {


// }


// UNWRITTEN: unsigned char IPickup::IsInSolid()
// {
//   TMatrix4 tmLocalToWorld;
//   TVector vCollisionPoint;








// }































// UNWRITTEN: TMatrix4 IPickup::UpdateHeldPosition(float elapsedTime, bool bApplyNewMatrix)
// {
//   TMatrix4 tmReturn;
//   IObject* pOwner;
//   ICharacter* pCharacter;
//   TMatrix4 m;
//   int att;
//   TMatrix4 attachmentWorld;
//   unsigned char success;
//   TMatrix4 to;
//   TMatrix4 tmAdjustedForAttachment;
















































































































































// }

































// UNWRITTEN: void IPickup::Trigger()
// {









// }


// UNWRITTEN: unsigned char IPickup::Faded()
// {



// }

// UNWRITTEN: void IPickup::Event_Used()
// {


// }

// UNWRITTEN: void IPickup::FadeUp(float rate, int delayTicks)
// {
//   ICharacter* pOwner;











// }

// UNWRITTEN: void IPickup::FadeDown(float rate)
// {
//   ICharacter* pOwner;










// }


// UNWRITTEN: void IPickup::SetFadePercent(float percent)
// {

// }

// UNWRITTEN: void IPickup::FixedTick(const TGTickParams& params)
// {





// }

// UNWRITTEN: void IPickup::UpdatePhysicsAndCollisions(const TGTickParams& params)
// {
//   TCrashDataGuard __tmp_crash_guard;




















// }

// UNWRITTEN: void IPickup::Tick(const TGTickParams& params)
// {
//   TCrashDataGuard __tmp_crash_guard;
//   IObject* pOwner;
//   TWeaponProperties* pWeaponProps;
//   ICharacter* pOwner;































































































































// }

// UNWRITTEN: unsigned char IPickup::DamageSelfInWalls()
// {
//   ICharacter* pOwner;
//   TGDamage damage;





























// }

// UNWRITTEN: void IPickup::UpdateCollideWithObjects()
// {




// }

// UNWRITTEN: void IPickup::Tick_DoInSolidTest()
// {



















// }




// UNWRITTEN: void IPickup::Event_NoRoomInInventory() { }

// UNWRITTEN: void IPickup::UpdatePhysics(float fElapsed)
// {
//   unsigned char bMoved;
//   TMatrix4 tmResult;
//   unsigned char bDone;
//   TMatrix4 worldmat;
//   unsigned char saveGravity;
//   ICharacter* pOwner;























































































// }

// UNWRITTEN: void IPickup::SetOwner(IObject* pObject)
// {












// }
// UNWRITTEN: int IPickup::GetPower() const
// {





// }

// UNWRITTEN: int IPickup::GetHand() const
// {
//   int hand;













// }




















// UNWRITTEN: void IPickup::SpecialTickCases() { }



















// UNWRITTEN: void IPickup::BeDropped()
// {
//   unsigned char bAddMotion;
//   unsigned char bInSolid;
//   ICharacter* pOwner;
//   TMatrix4 tmNew;
//   TCollision aCollision;
//   TPlane aPlane;


















































































































// }

// UNWRITTEN: unsigned char IPickup::CanPickup(ICharacter*) const
// {















// }


// UNWRITTEN: TMatrix4 IPickup::GetTwoHandedTransform()
// {

// }

// UNWRITTEN: TMatrix4 IPickup::GetAlignmentMatrix(const TVector& path)
// {
//   TMatrix4 m;

















// }
















// UNWRITTEN: void IPickup::InitBounds()
// {
//   TCollisionParams_Capsules* pCylinder;
//   unsigned char bSphereFound;
//   TCollisionParams* pParams;
//   float fRadius;
//   TVector vOffset;
//   TCollisionParams_Capsules* pCapsules;
//   TCollisionParams_Sphere* pSphere;
//   TCollisionParams_OBB* pBox;
//   TBoundBox bb;
//   int iVector;
//   TCollisionParams_Sphere aSphere;



























































// }

// UNWRITTEN: void IPickup::CapsuleScale(float scaleRadius, float scaleLength)
// {
//   TCollisionParams_Capsules* pCylinder;


















// }

// UNWRITTEN: unsigned char IPickup::GeometryOpenToOwner(IObject* pObject) const
// {
//   ICharacter* pOwner;
//   ICharacterCapsules* pTarCapsules;
//   ICharacter* pTarChar;
//   float sourceHeight;
//   TVector sa;
//   TVector sb;
//   TCollision info;
//   float height;
//   TVector da;
//   TVector db;
//   TVector a;

































































// }

// UNWRITTEN: void IPickup::Event_Touch(const TEventParams_Touch& params)
// {
//   unsigned char bIgnoreCollision;
//   IObject* pThrower;
//   unsigned char s_bGameIndy;
//   signed char @34174;

























































































// }


// UNWRITTEN: void IPickup::Event_MakeNoise(const TEventParams_Bump*)
// {
//   ICharacter* pExpectedThrower;


// }



// UNWRITTEN: void IPickup::Event_Bump(const TEventParams_Bump& params, TEventOutput_Bump& output)
// {
//   unsigned char bIgnoreCollision;
//   IObject* pThrower;






















































































































































// }







































// UNWRITTEN: void IPickup::Event_ChangeSector(const ISectorInfo*, const ISectorInfo*)
// {







// }

// UNWRITTEN: void IPickup::Reset()
// {





// }


// UNWRITTEN: void IPickup::SetCollision(bool bEnable, bool bIgnoreCharacters, bool bAllowSelfDamage)
// {
//   int ii;
//   unsigned char fNo;





































































// }

// UNWRITTEN: unsigned char IPickup::StickToCharacter(ICharacter* pCharacter, const TMatrix4& stickPoint, short boneIndex)
// {
//   TVector horizontalVelocity;





















// }

// UNWRITTEN: void IPickup::ClearAttackData()
// {

// }


// UNWRITTEN: void IPickup::SetAttackerSequence(ICharacter* pCharacter)
// {


// }

// UNWRITTEN: char* IPickup::GetAttackSequenceName()
// {

// }

// UNWRITTEN: ICharacter* IPickup::GetAttackOwningCharacter() const
// {
//   ICharacter* pCharacter;





// }


// UNWRITTEN: void IPickup::CauseReaction(ICharacter* pCharacter, int capsuleIndex)
// {
//   TAttackCollision data;
//   ICharacter* pOwner;
//   TVector input;
//   TVector attackLineZ;

















































// }




// UNWRITTEN: TReactionTable* IPickup::UseReactionTable() { }

// UNWRITTEN: void IPickup::Event_HitChar(ICharacterCapsules* pCapsules, int capsuleIndex)
// {
//   ICharacter* pCharacter;















// }

// UNWRITTEN: void IPickup::AdjustStickPoint(ICharacter*, TMatrix4& stickPoint)
// {
//   TMatrix4 m;


// }

// UNWRITTEN: void IPickup::Execute_HitChar(ICharacterCapsules* pCapsules, int capsuleIndex)
// {
//   ICharacter* pCharacter;
//   TCapsuleDef& def;
//   TRegisterCapsule* pCollideCapsule;
//   float length;
//   TCollisionParams_Capsules* pCapsule;
//   TVector start;
//   TVector finish;
//   TMatrix4 stickPoint;
//   ICharacter* pOwner;


















































// }

// UNWRITTEN: void IPickup::PlayHitEnemyDialog(ICharacter* pEnemy)
// {
//   ICharacter* pOwner;
















// }

// UNWRITTEN: void IPickup::FireEvent(int style, const TVector&)
// {


// }

// UNWRITTEN: void IPickup::PlayFireFX(int style)
// {














// }

// UNWRITTEN: void IPickup::Event_Swing()
// {




// }





// UNWRITTEN: void IPickup::Event_Manipulate() { }





// UNWRITTEN: void IPickup::Event_TakeOut() { }





// UNWRITTEN: void IPickup::Event_PutAway() { }


// UNWRITTEN: void IPickup::UnFire(const TScrSequence*, const TVector&)
// {




// }








// UNWRITTEN: void IPickup::Event_BumpEnv(const TEventParams_Bump& params, TEventOutput_Bump& output)
// {















































// }

// UNWRITTEN: unsigned char IPickup::StickToWorld(const TEventParams_Bump& params, TEventOutput_Bump& output)
// {
//   float maoc;
//   float cosMaxAngleOfIncidence;
//   float embedSpeed;
//   float percentEmbed;
//   TMatrix4 m;
//   TCollisionParams_Capsules* pCapsule;
//   TCollisionParams_Sphere* pSphere;
//   float length;
//   float shift;






















































// }

// UNWRITTEN: unsigned char IPickup::DamageObject(IObject* pVictim)
// {
//   unsigned char bKilled;
//   TGDamage damage;
//   ICharacter* pOwner;
//   TEventParams_Bump params;



































































// }

// UNWRITTEN: unsigned char IPickup::CanEquip() const
// {

// }






// UNWRITTEN: unsigned char IPickup::StraightToInventory(IPickup*) const { }

// UNWRITTEN: unsigned char IPickup::IsHeld() const
// {
//   unsigned char bReturn;
//   ICharacter* pOwner;








// }

// UNWRITTEN: void IPickup::Event_ComeToRest(IObject* pRestUponObject)
// {



















// }

// UNWRITTEN: void IPickup::Event_Die(TEventParams_Die& params)
// {
//   ICharacter* pOwner;


























// }

// UNWRITTEN: void IPickup::Event_LoseParent(const TEventParams_LoseParent& params)
// {














// }


// UNWRITTEN: void IPickup::Event_Delete()
// {
//   ICharacter* pOwner;





















// }

// UNWRITTEN: void IPickup::Event_PostPhysics(TEventParams_PostPhysics& physics)
// {
//   TCollision data;
//   TSurfaceMini surface;
//   TArray dObject;














// }

// UNWRITTEN: void IPickup::Event_PhysicsPush(TEventParams_PhysicsPush& params)
// {







// }

// UNWRITTEN: void IPickup::Event_BumpOther(const TEventParams_Bump& params, TEventOutput_Bump& output)
// {





























// }


































// UNWRITTEN: void IPickup::HandleCollisionDecal(const TEventParams_Bump&) { }


// UNWRITTEN: void IPickup::GetCollisionResponseParams(const TEventParams_Bump& bumpParams, TCollisionResponseParams& aParams)
// {



// }

// UNWRITTEN: void IPickup::Rsp_Response(const TEventParams_Bump& params, TEventOutput_Bump& output)
// {
//   TMatrix4 tmTransform;
//   TVector vPoint;
//   TCollisionParams_Sphere* pParams;
//   float fCollisionPlaneY;
//   TVector vRay;
//   TVector vAdjNormal;
//   unsigned char bHitGround;
//   TCollisionParams* pParams;
//   TCollision aCollision;
//   TVector vAdjPoint;
//   TPlane aCollisionPlane;
//   float m_fAtRestThresholdSpeed;
//   unsigned char bComeToRest;
//   TRotation identityRotation;
//   TCollisionResponseParams aParams;






















































































































































// }

// UNWRITTEN: void IPickup::RestOnPlane(IObject* pRestUponObject, const TMatrix4& tmStartMatrix, const TPlane& aPlane, float fTween)
// {




























// }


// UNWRITTEN: unsigned char IPickup::QueryReactionClassify(TArray<TString>& dList) const
// {



// }

// UNWRITTEN: unsigned char IPickup::QueryAttackerClassify(TArray<TString>& dList) const
// {


// }




// UNWRITTEN: void IPickup::SetWeaponPropertiesName(const char* pszName)
// {

// }

// UNWRITTEN: void IPickup::Prop_Serialize()
// {
//   TScriptDef* pScriptDef;
//   TArray dTypes;









































// }





// UNWRITTEN: unsigned char IPickup::Reaction_Handle(const TReactionExt&, const TAttackCollision*) { }

// UNWRITTEN: void IPickup::LoadWeaponProperties()
// {
//   TString queryName;
//   unsigned char successfulRead;









































// }

// UNWRITTEN: void IPickup::CreateWeaponProperties()
// {








// }
















// UNWRITTEN: void IPickup::Render_GetCustomAmbient(TRGBA& ambient, const TGRenderParams& params)
// {
//   ICharacter* pOwner;




























// }

// UNWRITTEN: void IPickup::FixupRenderPosition(TGRenderParams& params, TMatrix4& tmTemp)
// {












// }

// UNWRITTEN: unsigned char IPickup::Inventory_MeshGet(TGMMeshSpec*& _spec, TGMMesh*& _mesh)
// {



// }

// UNWRITTEN: unsigned char IPickup::Render_Init(TRenderGameData* pData)
// {





// }


// UNWRITTEN: unsigned char IPickup::AutoGhostForGiveController()
// {




// }

// UNWRITTEN: void IPickup::Inventory_Ghost()
// {





// }

// UNWRITTEN: void IPickup::Inventory_UnGhost()
// {




// }

// UNWRITTEN: void IPickup::Ghost()
// {














// }

// UNWRITTEN: void IPickup::UnGhost()
// {



















// }


// UNWRITTEN: void IPickup::Render(const TGRenderParams& params)
// {
//   IObject* pOwner;
//   TGRenderParams rp;
//   TMatrix4 mTmp;
























































































































































































// }



















































































































// UNWRITTEN: void IPickup::InventoryRender(const TGRenderParams&, float, TLightingDesc&) { }















// UNWRITTEN: void IPickup::Render_CustomViewport(const TGRenderParams&) { }




// UNWRITTEN: unsigned char IPickup::HandlePickup(IPickup*) { }

// UNWRITTEN: void IPickup::AttachToCharacter(ICharacter* pCharacter, const TMatrix4& attachLoc, short boneIndex)
// {
//   TGMMeshSpec* pSpecs;
//   TGMMesh* pMeshes;
//   TIDString idPickupAttachment;
//   signed char @35171;
















// }

// UNWRITTEN: ICharacter* IPickup::CharacterOwner() const
// {



// }

// UNWRITTEN: IObject* IPickup::Owner() const
// {

// }





















// UNWRITTEN: void IPickup::AttachToObject(IObject* pObject, const TMatrix4& attachLoc)
// {
//   TIDString id;
//   signed char @35211;




// }

// UNWRITTEN: void IPickup::Event_TakeDamage(TEventParams_TakeDamage& params)
// {
//   unsigned char s_bGameIndy;
//   signed char @35221;





















// }

// UNWRITTEN: void IPickup::BePickedUp(ICharacter* pNewOwner)
// {
//   TArray dChildren;
//   int ii;
//   TArray dStack;













































// }

// UNWRITTEN: void IPickup::BeOwned(ICharacter* pCharacter)
// {







// }

// UNWRITTEN: void IPickup::BeWorn()
// {









// }

// UNWRITTEN: unsigned char IPickup::UseSameWearAttachment(IPickup* pCompare)
// {





// }

// UNWRITTEN: void IPickup::BeHeld(ICharacter* pCharacter, bool bShow)
// {
















































// }

// UNWRITTEN: void IPickup::PlayAnimation(char* pszAnim, bool loop, float speed, short skipTicks, float fTweenTime)
// {







// }


// UNWRITTEN: void IPickup::StopAnimation()
// {







// }


// UNWRITTEN: void IPickup::LockPosition(bool bLock)
// {
//   TMatrix4 inverse;



// }

// UNWRITTEN: void IPickup::Attach(const TIDString& objectAttachment, const TIDString& pickUpAttachment)
// {
//   TGMAttachment* pAtt;
//   TGMAttachment* grabAttachment;

























// }

// UNWRITTEN: void IPickup::Attach(const TIDString& boneName, const TMatrix4& offSet)
// {
//   ICharacter* pOwner;
//   short boneIndex;
//   TIDString idPickupAttachment;
//   signed char @35353;










// }

// UNWRITTEN: void IPickup::PlaceInWorld(const TMatrix4& tm)
// {







// }

// UNWRITTEN: void IPickup::Pack()
// {
















// }

// UNWRITTEN: void IPickup::SetVisible(bool bState)
// {
//   ICharacter* pOwner;














// }
// UNWRITTEN: void IPickup::SetGravity()
// {













// }

// UNWRITTEN: unsigned char IPickup::TrajectoryValid(const TVector& trajectory, const TVector& target)
// {
//   TVector start;
//   TVector end;
//   TVector mid;
//   float a;
//   float time;
//   float dist;
//   TCollision coll;


























// }


































































































































// UNWRITTEN: unsigned char IPickup::Throw(bool, IObject*, const TVector*, float) { }




// UNWRITTEN: void IPickup::Launch(const TVector& inTarget, bool bNoTarget, bool bAdjustForGeometry, float speedPortion)
// {
//   TWeaponProperties* pWeaponProps;
//   TVector target;
//   ICharacter* pOwner;
//   float LaunchSpeed;
//   TVector trajectory;
//   TVector original;
//   float speed;
//   int count;
















































































// }

// UNWRITTEN: void IPickup::AddMotion(const TVector& wsVel)
// {



























// }











































// UNWRITTEN: unsigned char IPickup::CanPack(ICharacter*) const
// {




// }

// UNWRITTEN: void IPickup::GetSafePosition()
// {
//   ICharacter* pOwner;
//   float fPotentialDelta;
//   TVector vBoundTargetPosition;
//   TVector vCurrentBoundPosition;
//   TMatrix4 tmNew;
//   TMatrix4 tm;























// }

// UNWRITTEN: void IPickup::AddSpin(float spin)
// {
//   TWeaponProperties* pWeaponProps;
//   TVector rand;













// }

// UNWRITTEN: unsigned char IPickup::Ignores(const IObject* pObject) const
// {
//   int i;
//   IObject* pIgnore;
//   int i;
//   IObject* pIgnore;






























// }

// UNWRITTEN: void IPickup::GetAsTarget(TGTargetProspect& aProspect, const IObject* pTriggerer, const TGTargeterTransform& aTransform) const
// {
//   IPickup* pHackThis;













// }

// UNWRITTEN: void IPickup::Position()
// {
//   TIDString* name1;
//   TIDString* name2;
//   TGMAttachment* grabAttachment;
//   TIDString idAttAux2;
//   signed char @35639;
//   TIDString idAttAux1;
//   signed char @35635;
//   TIDString idAttLH;
//   TIDString idAttRH;
//   signed char @35621;
//   signed char @35618;



































































// }

// UNWRITTEN: float IPickup::GetInitialHealth()
// {




// }

// UNWRITTEN: unsigned char IPickup::SerializeSaveGame(TArchive& archive)
// {
















// }





























































// UNWRITTEN: /* static */ void IPickup::ApplyAccuracy(TVector& vDir, float fAccuracy)
// {
//   TVector v;









// }




// UNWRITTEN: void IPickup::PlayDamageSound(const TEventParams_Bump&) { }
