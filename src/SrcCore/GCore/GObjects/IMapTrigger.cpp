#include "IMapTrigger.h"
#include "InstanceManager.h"


bool IMapIndexer::s_mapWasCompleted;
bool IMapIndexer::s_mapWasFailed;





































IMPLEMENT_INSTANCE(IMapIndexer, "IEntity")





IMapIndexer::IMapIndexer()
{
	m_fFadeTime = 1.0f;
	m_fFadeTimeLeft = -1.0f;
	m_targetSpawn = -1;

	m_readyToTransition = false;

	m_bObjectivesMustBeDone = false;

	Sleep_Allow(false);

	m_targetMapIndex = 0;
	m_ignoreSequencer = false;
}

IMapIndexer::~IMapIndexer() // NONMATCHING: needs out-of-line IEntity destructor in IEntity.h and matching base inlining
{
}




bool IMapIndexer::MapWasCompleted() { return s_mapWasCompleted; }














// UNWRITTEN: void IMapIndexer::Trigger()
// {
//   ICharacter* pPlayer;

























































// }

// UNWRITTEN: void IMapIndexer::TriggerForceComplete()
// {



























// }

// UNWRITTEN: void IMapIndexer::TickFade(float fPercent)
// {
//   TRGBA color;
//   int r;
//   int g;














// }

// UNWRITTEN: void IMapIndexer::Prop_Serialize()
// {












// }

// UNWRITTEN: void IMapIndexer::Tick(const TGTickParams& params)
// {








































// }

// UNWRITTEN: void IMapIndexer::DoMapChange()
// {
//   TString curMapName;
//   TString error;
//   TParamsMapSet params;
//   int countNumberChars;
//   char format[6];
//   TString append;
//   TParamsMapSet params;
//   TParamsMapSet params;
//   TParamsMapSet params;






































































// }
