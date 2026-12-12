#include "StdDynArray.h"
#include "StdMathVector.h"
#include "StdString.h"

// The search list and controller info normally emit these instances.
template class TArray<TVector>;
template void detail::TArrayImpl<TVector>::Add<const TVector*>(const TVector*, const TVector*);
template void detail::TArrayImpl<TString>::Add<const TString*>(const TString*, const TString*);

















// UNWRITTEN: TAIInvestigateArea::TAIInvestigateArea(TAI* pAI, TAIBaseControllerInfo* pInfo) // NONMATCHING: needs TAIController in Controller.h
// {














// }





// UNWRITTEN: unsigned char TAIInvestigateArea::Allowed() // NONMATCHING: needs TAIController in Controller.h
// {






















// }



// UNWRITTEN: void TAIInvestigateArea::SetAgitatedObject(int) { } // NONMATCHING: needs TAIController in Controller.h

// UNWRITTEN: void TAIInvestigateArea::SetAgitatedPosition(const TVector& position) // NONMATCHING: needs TAIController in Controller.h
// {
//   float distanceSq;




























// }




// UNWRITTEN: void TAIInvestigateArea::Enter() // NONMATCHING: needs TAIController in Controller.h
// {









// }





// UNWRITTEN: void TAIInvestigateArea::Exit() // NONMATCHING: needs TAIController in Controller.h
// {
//   TAIGoto* pGoto;















// }




// UNWRITTEN: unsigned char TAIInvestigateArea::CloseTo(const TVector& v, float range) // NONMATCHING: needs TAIController in Controller.h
// {
//   TVector delta;














// }




// UNWRITTEN: void TAIInvestigateArea::Tick(float deltaTime) // NONMATCHING: needs TAIController in Controller.h
// {






























// }

// UNWRITTEN: void TAIInvestigateArea::InvestigateLocation(const TVector& targetLocation) // NONMATCHING: needs TAIController in Controller.h
// {























// }

// UNWRITTEN: TVector TAIInvestigateArea::GetInitialLocation() // NONMATCHING: needs TAIController in Controller.h
// {
//   ICharacter* target;
//   float proximity;
//   TVector objectPos;
//   TVector radiusSlop;



















// }

// UNWRITTEN: void TAIInvestigateArea::BuildInvestigateList() // NONMATCHING: needs TAIController in Controller.h
// {
//   TVector initialLocation;


















// }

// UNWRITTEN: void TAIInvestigateArea::BuildDegenerateInvestigateList(const TVector& location) // NONMATCHING: needs TAIController in Controller.h
// {
//   TVector up;
//   TVector facing;
//   TVector perp;
//   TVector tempLocation;
















// }

// UNWRITTEN: unsigned char TAIInvestigateArea::GetDegenerateSearchPoint(const TVector& direction, const TVector& start, TVector& out) // NONMATCHING: needs TAIController in Controller.h
// {
//   TVector fromPoint;
//   float radius;
//   TCollision output;















// }










// UNWRITTEN: void TAIInvestigateArea::SortPathNodeList(const TVector& start) // NONMATCHING: needs TAIController in Controller.h
// {
//   TPathNode* nodes;
//   int i;
//   int j;
//   TVector delta1;
//   TVector delta2;
//   int tempIndex;














// }

// UNWRITTEN: TPathNode* TAIInvestigateArea::GetBestStartNode(const TVector& location, const TVector& facing) // NONMATCHING: needs TAIController in Controller.h
// {
//   TPathNode* nodes;
//   TPathNode* best;
//   TCollision output;
//   int i;















// }

// UNWRITTEN: TPathNode* TAIInvestigateArea::GetBestConnectionNode(const TPathNode* node, const TVector& facing) // NONMATCHING: needs TAIController in Controller.h
// {
//   TPathNode* nodes;
//   TPathNodeConnection* connections;
//   TPathNode* favoredNode;
//   float closestAngle;
//   int i;
//   TPathNodeConnection& connect;
//   TPathNode& destination;
//   TVector pathDir;
//   float pathLengthSq;
//   float angle;





















// }

// UNWRITTEN: /* static */ unsigned char TAIInvestigateArea::FindIntersectionPoint(const TVector& center, float radius, const TVector& start, const TVector& end, TVector& out) // NONMATCHING: needs TAIController in Controller.h
// {
//   TVector offset;
//   float dot;
//   TVector direction;
//   float dirDot;
//   float root;













// }

// UNWRITTEN: TVector TAIInvestigateArea::GetNearestSearchVector(TPathNode* start, const TVector& center, TPathNode* search, const TVector& direction) // NONMATCHING: needs TAIController in Controller.h
// {
//   TVector targetVector;
//   TPathNode* nextFavored;
//   TVector out;
//   TVector delta;
































// }

// UNWRITTEN: void TAIInvestigateArea::BuildInvestigateListFromNodes(const TVector& location) // NONMATCHING: needs TAIController in Controller.h
// {
//   TVector up;
//   TVector startFacing;
//   TPathNode* start;
//   TVector connectFacing;
//   TVector perpFacing;
//   TPathNode* favoredNode;
























// }






// UNWRITTEN: void TAIInvestigateArea::Event_NoPath() // NONMATCHING: needs TAIController in Controller.h
// {






// }






// UNWRITTEN: void TAIInvestigateArea::FinishedMove(bool bSuccess) // NONMATCHING: needs TAIController in Controller.h
// {


// }









// UNWRITTEN: float TAIInvestigateArea::MovementSpeed() // NONMATCHING: needs TAIController in Controller.h
// {




// }







// UNWRITTEN: unsigned char TAIInvestigateArea::KeepAwake() const { } // NONMATCHING: needs TAIController in Controller.h



















































// UNWRITTEN: TAIInvestigateAreaControllerInfo::TAIInvestigateAreaControllerInfo() // NONMATCHING: needs TAIBaseControllerInfo and TControllerItemInterface in Controller.h
// {





// }





// UNWRITTEN: void TAIInvestigateAreaControllerInfo::Prop_Serialize(TScriptDef* pScriptDef) // NONMATCHING: needs TAIBaseControllerInfo and TControllerItemInterface in Controller.h
// {





// }
