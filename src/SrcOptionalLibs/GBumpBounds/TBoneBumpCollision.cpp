#include "TBoneBumpCollision.h"














































// UNWRITTEN: TBoneBumpCollision::TBoneBumpCollision(ICharacter* pCharacterHandled, short idx, float radius, HANDLING_MODE mode, float pushBackStrength, const TVector& offset, OFFSET_HANDLING offsetHandlingMode, int sphereID, const TIDString&) // NONMATCHING: needs ICharacter::m_bCollideWithStatics in ICharacter.h
// {
























// }




TBoneBumpCollision::~TBoneBumpCollision()
{
}





// UNWRITTEN: unsigned char TBoneBumpCollision::UpdateBound() // NONMATCHING: needs ICharacter::GetPrimaryBound in ICharacter.h and TGO collision queries
// {
//   TVector bonePos;
//   TCollisionParams* pBound;
//   unsigned char bCollisionTrace;


























































// }






// UNWRITTEN: unsigned char TBoneBumpCollision::ShouldCharacterBeBlockedByObject(IObject* pObjectCollided) const // NONMATCHING: needs IObject in IObject.h and TAI::Floating in game core
// {
//   TEventParams_Bump bump;



























// }





// UNWRITTEN: unsigned char TBoneBumpCollision::BumpBoundTrackAssignedBone() // NONMATCHING: needs ICharacter::m_pMesh in ICharacter.h and pBoneAnim in EGInterface.h
// {
//   unsigned char bRetVal;













// }





// UNWRITTEN: void TBoneBumpCollision::ApplyOffsetVector(TVector& outVec) const // NONMATCHING: needs ICharacter::m_pMesh in ICharacter.h and pBoneAnim in EGInterface.h
// {
//   TMatrix4* pOffsetMatrix;
//   TMatrix4& offsetMatrix;
//   TVector offsetVector;















// }





bool TBoneBumpCollision::AttachBoundToBone()
{
	if (!m_alignWithBone)
	{
		m_alignWithBone = true;
		return true;
	}
	return false;
}



















bool TBoneBumpCollision::TickBumpAlignment(const TGTickParams&) // NONMATCHING: needs inline TVector subtraction and LengthSquared in StdMathVector.h
{
	bool retVal = false;
	if (m_alignWithBone)
	{

		if (BumpBoundTrackAssignedBone())
		{
			if (UpdateBound())
			{
				float distanceFromLastBump = (m_lastBumpPosition - m_bumpPosition).LengthSquared();
				if (!m_bCollidingLastTick || distanceFromLastBump > 101.0f)
				{

					m_lastBumpPosition = m_bumpPosition;
					m_bCollidingLastTick = true;
				}

				retVal = true;
			}
			else
			{
				m_bCollidingLastTick = false;
				m_lastBumpPosition = m_bumpPosition;
			}
		}
	}
	return retVal;
}
