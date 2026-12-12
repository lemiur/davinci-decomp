#include "TBoneBumpCollection.h"

// The constructor adds the scratch entries one at a time. Until StdHash.h is
// available, use the range overload to instantiate Add and its storage helpers.
template void detail::TArrayImpl<TPushBoneData>::Add<const TPushBoneData*>(const TPushBoneData*, const TPushBoneData*);




























// UNWRITTEN: TBoneBumpCollection::TBoneBumpCollection(ICharacter* pHandledChar, float delayTime, TArray<TPushBoneData>* handleBumpScratchPad) // NONMATCHING: needs THash in StdHash.h
// {
//   TPushBoneData addedData;
//   int i;



























// }




// UNWRITTEN: TBoneBumpCollection::~TBoneBumpCollection() // NONMATCHING: needs THash in StdHash.h
// {
//   TArray* pBumpArray;
















// }




// UNWRITTEN: unsigned char TBoneBumpCollection::BoneIsHandled(short idx) const // NONMATCHING: needs THash in StdHash.h
// {

// }










































// UNWRITTEN: unsigned char TBoneBumpCollection::InsertCollisionBump(TBoneBumpCollision* pNewCollision, bool isActive) // NONMATCHING: needs THash in StdHash.h
// {
//   unsigned char retVal;



































// }










bool TBoneBumpCollection::AddCollisionSphere(float radius, short idx, bool isActive, TBoneBumpCollision::HANDLING_MODE mode,
	float pushBackStrength, const TVector& offset, TBoneBumpCollision::OFFSET_HANDLING offsetHandlingMode,
	int sphereID, const TIDString& name)
{
	TBoneBumpCollision* pNewCollision = new TBoneBumpCollision(m_pHandledChar, idx, radius, mode, pushBackStrength, offset, offsetHandlingMode, sphereID, name);
	if (!InsertCollisionBump(pNewCollision, isActive))
	{
		delete pNewCollision;
		return false;
	}
	return true;
}




















































































































































































// UNWRITTEN: void TBoneBumpCollection::Reset(const TGTickParams& params) // NONMATCHING: needs TGTickParams::elapsed in the game core tick header
// {





// }





// UNWRITTEN: unsigned char TBoneBumpCollection::Tick(const TGTickParams& params) // NONMATCHING: needs THash in StdHash.h and character bound access in ICharacter.h
// {
//   int numToCheck;
//   int numCollisionPoints;
//   TVector summedCollisionPoints;
//   TVector collisionSurfaceNormal;
//   iterator iter;
//   TArray* pBumpArray;
//   int i;
//   TBoneBumpCollision* pThisBump;
//   TCollision* thisTCollisionData;
//   TEventParams_Bump params;
//   float distance;
//   TEventOutput_Bump fakeOutput;









































































































// }

void TBoneBumpCollection::GetBumps(TArray<TBoneBumpCollision*>& bumps) const
{
	for (int i = 0; i < m_dBumpedThisTick.Length(); ++i)
		bumps.Add(m_dBumpedThisTick[i]);
}
