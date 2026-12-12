#include "IStreamSegment.h"
#include "InstanceManager.h"


IMPLEMENT_OBJECT(IStreamSegment, IEntity)

bool IStreamSegment::s_mapContainsSegment = false;


IStreamSegment::IStreamSegment()
	: m_IsLoaded(false)
{


	m_pNextInList = 0;
	m_isFirstSegment = false;
	m_sequentialIndex = -1;
	m_largeSegment = false;
	m_triggered = false;
	m_lastSegmentLoopingToFirst = false;
}



IStreamSegment::~IStreamSegment() // NONMATCHING: needs out-of-line IEntity destructor in IEntity.h and matching base inlining
{
}




bool IStreamSegment::Init()
{
	if (!IEntity::Init())
		return false;



	if (m_dTriggerList.Length() > 0)
		SetManagerFlags(managerFlags | 0x8);

	return true;
}




// UNWRITTEN: void IStreamSegment::Tick(const TGTickParams&)
// {
//   int i;
//   int Count;













// }







bool IStreamSegment::DoesMapContainSegments() { return s_mapContainsSegment; }



void IStreamSegment::Trigger()
{
	IEntity::Trigger();

	m_triggered = true;
}



// UNWRITTEN: void IStreamSegment::Prop_Serialize()
// {










// }



// UNWRITTEN: unsigned char IStreamSegment::IsLoaded()
// {
//   float dummyTime;




// }




















// UNWRITTEN: /* static */ unsigned char IStreamSegment::SortAndAnalyze(TArray<IStreamSegment*>& dSegment, TArray<TString>& dError)
// {
//   TArray dSectorInfo;
//   TArray dSorted;
//   int i;
//   int j;
//   int i;
//   int j;
//   IStreamSegment* pNext;
//   TArray dClaimedSector;
//   int i;
//   IStreamSegment* pSegment;
//   int j;
//   int idx;
//   int i;







































































































// }
