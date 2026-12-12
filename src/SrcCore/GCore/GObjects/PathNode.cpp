#include "PathNode.h"
#include "stdMemory.h"

static unsigned short s_lastStepHeight;
static bool s_bLastStepWasLedgeGrabbable;
static bool s_bLastStepWasPrecludeStepUp;

static TPathSystem s_dummyPathSystem;
static bool s_dummyInitialized;





























unsigned short TPathSystem::GetLastStepHeight() { return s_lastStepHeight; }

bool TPathSystem::GetIsLastLedgeGrabbable() { return s_bLastStepWasLedgeGrabbable; }
bool TPathSystem::GetIsLastPrecludeStepUp() { return s_bLastStepWasPrecludeStepUp; }






































































































































































































































































void TPathSystem::Debug_Render() { }


// UNWRITTEN: /* static */ TPathSystem* TPathSystem::GetGlobal()
// {

// }


TPathSystem* TPathSystem::GetDummy()
{
	if (!s_dummyInitialized)
	{
		s_dummyInitialized = true;
		MemSet(&s_dummyPathSystem, 0, sizeof(s_dummyPathSystem));
	}
	return &s_dummyPathSystem;
}


// UNWRITTEN: int TPathSystem::QueryNearestToPoint(const TVector& v, ICharacter* pCharacter, bool bTowardsNode, bool* pbCompleted)
// {
//   TPathNode* pNodes;
//   float maxRange;
//   float minRange;
//   float maxStep;
//   float maxDrop;
//   int bestIndex;
//   float maxRangeSquared;
//   float minRangeSquared;
//   float bestDist;
//   int i;
//   TPathNode& node;
//   TVector nodePos;
//   float dist;
//   int failSafe;
//   TVector& closestNodePos;
//   int i;
//   TVector nodePos;
//   float dist;














































































































































// }




// UNWRITTEN: int TPathSystem::QueryNearestToPoint(const TVector& v, bool bTowardsNode, bool* pbCompleted, float maxStep, float maxDrop)
// {
//   TPathNode* pNodes;
//   float maxRange;
//   float minRange;
//   int bestIndex;
//   float maxRangeSquared;
//   float minRangeSquared;
//   float bestDist;
//   int i;
//   TPathNode& node;
//   TVector nodePos;
//   float dist;
//   int failSafe;
//   TVector closestNodePos;
//   int i;
//   TVector nodePos;
//   float dist;






























































































// }




// UNWRITTEN: int TPathSystem::QueryNearestInNodeList(ICharacter* pCharacter, bool bWalkToNode, ICharacter* pDifferentWalker, bool* pbCompleted)
// {
//   TAI* pAI;
//   int bestIndex;
//   float bestDistSq;
//   int n;
//   unsigned int nodeIndex;
//   TPathNode& node;
//   TVector* pPosition;
//   int i;
//   TPathNode& node;





















































// }


// UNWRITTEN: void TPathSystem::QueryAllInRange(TArray<int>& nodeIndexes, const TVector& v, float minRange, float maxRange)
// {
//   TPathNode* pNodes;
//   float maxRangeSquared;
//   float minRangeSquared;
//   int i;
//   TPathNode& node;
//   float dist;














// }






























// UNWRITTEN: /* static */ unsigned char TPathSystem::DetectPoint(TCollision* pOutput, const TVector& v1, const TVector& v2, TCollisionInterface* pPrimary, TArray<TCollisionInterface*>* dSecondaryCollision, bool (*cbfn)(TCollision*,const TVector&,const TVector&,float,float), bool bSurfaceIDs)
// {
//   TCollision temp;
//   int i;






































// }




// UNWRITTEN: /* static */ unsigned char TPathSystem::DetectCylinder(TCollision* pOutput, const TVector& v1, const TVector& v2, float radius, float height, TCollisionInterface* pPrimary, TArray<TCollisionInterface*>* dSecondaryCollision, bool (*cbfn)(TCollision*,const TVector&,const TVector&,float,float))
// {
//   TCollision temp;
//   int i;







































// }





// UNWRITTEN: /* static */ unsigned char TPathSystem::DetectSphere(TCollision* pOutput, const TVector& v1, const TVector& v2, float radius, TCollisionInterface* pPrimary, TArray<TCollisionInterface*>* dSecondaryCollision, bool (*cbfn)(TCollision*,const TVector&,const TVector&,float,float), TSurfaceMini* pSurface, IObject* pIgnoreObject, bool bFloaterTest)
// {
//   unsigned int aiCollision;
//   TArray dIgnore;
//   TCollision temp;
//   int i;










































// }



// UNWRITTEN: /* static */ unsigned char TPathSystem::GroundVector(TVector& result, const TVector& pos, TCollisionInterface* pCollision, TArray<TCollisionInterface*>* dSecondaryCollision, bool (*cbfn)(TCollision*,const TVector&,const TVector&,float,float), bool bConsiderGroundNormal)
// {
//   TVector test;
//   IObject* pHitObject;
//   TCollision coll;
























































// }













// UNWRITTEN: /* static */ unsigned char TPathSystem::IsWalkable(const TVector& v1, const TVector& v2, TCollisionInterface* pCollision, TArray<TCollisionInterface*>* dSecondaryCollision, TArray<TDebugCylinder>* pdDebugCylinders, bool (*)(TCollision*,const TVector&,const TVector&,float,float), float cbfn, float maxStep, bool maxDrop, float bSphereTest, float height, IObject* pIgnoreObject)
// {
//   float cRadius;
//   float vertShift;
//   float cHeight;
//   TVector delta;
//   float iterations;
//   TVector b1;
//   TVector b2;
//   TVector g1;
//   TVector g2;
//   TVector next;
//   TVector shift;
//   unsigned char bRenderWalkable;
//   TCollision coll;
//   TVector t1;
//   TVector t2;
//   unsigned char bHit;
//   TSurfaceMini surface;
//   unsigned char bDidExtraIteration;
//   TVector final;
//   TVector prev;
//   unsigned short flags;
//   float stepHeight;
//   float dropDistance;
//   TVector ground;
//   TVector path;
//   IObject* pHitObject;
//   TCollision collStatic;















































































































































































































































































































// }















// UNWRITTEN: /* static */ unsigned char TPathSystem::IsFloatable(const TVector& v1, const TVector& v2, TCollisionInterface* pCollision, TArray<TCollisionInterface*>* dSecondaryCollision, TArray<TDebugCylinder>*, bool (*cbfn)(TCollision*,const TVector&,const TVector&,float,float), bool bSphereTest, float radius, float height)
// {
//   float cRadius;
//   float cHeight;
//   TCollision coll;
//   unsigned char bHit;
//   float vertShift;
//   float min;
//   TVector shift;
//   TVector shift;



















// }






TArray<TPathConnectionUtility::TPathConnectionUtilitySet> TPathConnectionUtility::s_dObjectSets;

void TPathConnectionUtility::ResetStatics() // NONMATCHING: needs matching Reset and Destroy inlining in StdDynArray.hpp and StdSequenceOptimizers.h
{
	s_dObjectSets.Reset();
}

void TPathConnectionUtility::AddObject(unsigned int* pUtilityID, unsigned int addObjectID)
{
	// Utility ID zero denotes an unassigned connection.



	if (!*pUtilityID)
	{

		if (!s_dObjectSets.Length())
			s_dObjectSets.Add(TPathConnectionUtilitySet());


		*pUtilityID = s_dObjectSets.Length();
		s_dObjectSets.Add(TPathConnectionUtilitySet());
	}

	TArray<unsigned int>& dObjects = s_dObjectSets[*pUtilityID].m_dObjects;

	bool bFind = false;
	for (int n = 0; n < dObjects.Length(); n++)
	{
		if (addObjectID == dObjects[n])
		{
			bFind = true;
			break;
		}
	}

	if (!bFind)
		dObjects.Add(addObjectID);
}



TArray<unsigned int>& TPathConnectionUtility::GetObjects(unsigned int utilityID)
{
	return s_dObjectSets[utilityID].m_dObjects;
}
