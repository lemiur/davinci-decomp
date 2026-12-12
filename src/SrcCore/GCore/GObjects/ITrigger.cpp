#include "ITrigger.h"
#include "InstanceManager.h"
#include "stdlib.h"

enum
{
	TRIGGER_STANDARD,
	TRIGGER_SEQUENTIAL,
	TRIGGER_RANDOM,
	TRIGGER_PINGPONG,
	TRIGGER_SPORADIC,
	TRIGGER_CONSTANT
};

enum { TRIGGER_UNTRIGGER = 0x08 };

















































IMPLEMENT_INSTANCE(ITrigger, "IEntity")

ITrigger::ITrigger()
{
	m_triggerOnlyOnce = true;
	m_hasBeenTriggered = false;
	m_autoCheckpointSave = true;

	m_TriggerBehavior = TRIGGER_STANDARD;
	m_TriggerAction = 0;

	m_MaxInterval = m_MinInterval = 0.0f;

	m_numAttachedObjects = 0;
	m_curAttachedObject = 0;

	m_triggerDelay = 0.0f;
	m_waitTriggerDelay = 0.0f;

	m_Elapsed = 0.0f;
	m_Time = 0.0f;
	m_MinTime = 0.0f;
	m_bTimedTriggerActive = false;

	m_nDamageAmount = 0;




}
ITrigger::~ITrigger() // NONMATCHING: needs out-of-line IEntity destructor in IEntity.h and matching base inlining
{
}
// UNWRITTEN: unsigned char ITrigger::Init()
// {
//   int i;





















// }




















// UNWRITTEN: void ITrigger::Prop_Serialize()
// {
//   char* pDescTBehavior[7];
//   char* pDescTAction[6];









































// }

// UNWRITTEN: void ITrigger::Tick(const TGTickParams& params)
// {
//   int i;
//   int i;
//   int i;






















































// }





void ITrigger::AddToTriggeredByList(IObject* pObject)
{
	m_triggeredBy.m_dSpecificObjects.Add(pObject);
}





void ITrigger::RemoveFromTriggeredByList(IObject* pObject)
{
	int Index = 0;
	if (m_triggeredBy.m_dSpecificObjects.FindItem(pObject, Index))
		m_triggeredBy.m_dSpecificObjects.Remove(Index);
}


void ITrigger::HandleEditorGrouping()
{


	TTriggerGroup triggeredBy;


	saveGroup = m_triggeredBy;
	m_triggeredBy = triggeredBy;

	m_hasBeenTriggered = true;

}
















bool ITrigger::HandleConstantTrigger(TArray<IObject*>& dList)
{
	m_bTimedTriggerActive = true;

	m_pTriggerList = &dList;
	HandleEditorGrouping();

	m_triggeredBy = saveGroup;
	return true;
}
















bool ITrigger::HandleSporadicTrigger(TArray<IObject*>& dList)
{
	m_bTimedTriggerActive = true;

	m_pTriggerList = &dList;
	HandleEditorGrouping();

	m_triggeredBy = saveGroup;
	return true;
}

















bool ITrigger::HandleSequentialTrigger(TArray<IObject*>& dList)
{
	HandleEditorGrouping();

	if (dList.Length() <= 0)
		return true;

	if (m_bUnTrigger)
		UnTriggerObject(dList[m_curAttachedObject]);
	else
		TriggerObject(dList[m_curAttachedObject]);


	m_curAttachedObject++;

	if (m_curAttachedObject >= m_numAttachedObjects)
		m_curAttachedObject = 0;


	m_triggeredBy = saveGroup;

	return true;
}
















bool ITrigger::HandlePingPongTrigger(TArray<IObject*>& dList)
{

	if (!m_hasBeenTriggered)
		m_numAttachedObjects = dList.Length();

	HandleEditorGrouping();


	if (m_bUnTrigger)
		UnTriggerObject(dList[m_curAttachedObject]);
	else
		TriggerObject(dList[m_curAttachedObject]);


	if (m_reverse)
	{
		if (--m_curAttachedObject < 0)
			m_curAttachedObject = m_numAttachedObjects - 1;
	}
	else
	{
		if (++m_curAttachedObject == m_numAttachedObjects)
			m_curAttachedObject = 0;
	}


	if (m_curAttachedObject >= m_numAttachedObjects)
		m_reverse = true;
	if (m_curAttachedObject == 0)
		m_reverse = false;


	m_triggeredBy = saveGroup;

	return true;
}

bool ITrigger::HandleRandomTrigger(TArray<IObject*>& dList)
{
	HandleEditorGrouping();


	int randChoice = rand() % m_numAttachedObjects;


	if (m_bUnTrigger)
		UnTriggerObject(dList[randChoice]);
	else
		TriggerObject(dList[randChoice]);


	m_triggeredBy = saveGroup;

	return true;
}

bool ITrigger::HandleStandardTrigger(TArray<IObject*>& dList)
{
	HandleEditorGrouping();

	for (int i = 0; i < dList.Length(); i++)
	{

		if (m_bUnTrigger)
			UnTriggerObject(dList[i]);
		else
			TriggerObject(dList[i]);
	}


	m_triggeredBy = saveGroup;

	return true;
}





void ITrigger::HandleSequentialUnTrigger(TArray<IObject*>& dList) { HandleSequentialTrigger(dList); }





void ITrigger::HandleRandomUnTrigger(TArray<IObject*>& dList) { HandleRandomTrigger(dList); }





void ITrigger::HandlePingPongUnTrigger(TArray<IObject*>& dList) { HandlePingPongTrigger(dList); }


void ITrigger::HandleSporadicUnTrigger(TArray<IObject*>& dList)
{
	m_bTimedTriggerActive = false;

	m_pTriggerList = &dList;
	HandleEditorGrouping();

	m_triggeredBy = saveGroup;
}

void ITrigger::HandleConstantUnTrigger(TArray<IObject*>& dList)
{
	m_bTimedTriggerActive = false;

	m_pTriggerList = &dList;
	HandleEditorGrouping();

	m_triggeredBy = saveGroup;
}



void ITrigger::HandleStandardUnTrigger(TArray<IObject*>& dList) { HandleStandardTrigger(dList); }




// UNWRITTEN: unsigned char ITrigger::ShouldObjectRespondToTrigger()
// {
//   IObject* pScan;











// }




bool ITrigger::CanObjectCauseTrigger(IObject*) { return true; }

// UNWRITTEN: unsigned char ITrigger::SerializeSaveGame(TArchive& aArchive)
// {
//   unsigned char flags;






















// }








bool ITrigger::CanTrigger() const
{
	if (m_hasBeenTriggered && m_triggerOnlyOnce)
		return false;
	return true;
}

void ITrigger::Trigger()
{
	if (!ShouldObjectRespondToTrigger())
		return;

	if (!CanTrigger())
		return;

	if (m_waitTriggerDelay > 0.0f)
		return;





	if (m_triggerDelay > 0.0f)
		m_waitTriggerDelay = m_triggerDelay;

	m_hasBeenTriggered = true;
	m_bUnTrigger = (m_triggerFlags & TRIGGER_UNTRIGGER) != 0;

	if (m_TriggerBehavior == TRIGGER_SEQUENTIAL)
		HandleSequentialTrigger(dTriggerInstance);
	else if (m_TriggerBehavior == TRIGGER_RANDOM)
		HandleRandomTrigger(dTriggerInstance);
	else if (m_TriggerBehavior == TRIGGER_PINGPONG)
		HandlePingPongTrigger(dTriggerInstance);
	else if (m_TriggerBehavior == TRIGGER_SPORADIC)
		HandleSporadicTrigger(dTriggerInstance);
	else if (m_TriggerBehavior == TRIGGER_CONSTANT)
		HandleConstantTrigger(dTriggerInstance);
	else
		HandleStandardTrigger(dTriggerInstance);
}

void ITrigger::UnTrigger()
{
	if (!ShouldObjectRespondToTrigger())
		return;

	m_bUnTrigger = true;

	if (m_TriggerBehavior == TRIGGER_SEQUENTIAL)
		HandleSequentialUnTrigger(dTriggerInstance);
	else if (m_TriggerBehavior == TRIGGER_RANDOM)
		HandleRandomUnTrigger(dTriggerInstance);
	else if (m_TriggerBehavior == TRIGGER_PINGPONG)
		HandlePingPongUnTrigger(dTriggerInstance);
	else if (m_TriggerBehavior == TRIGGER_SPORADIC)
		HandleSporadicUnTrigger(dTriggerInstance);
	else if (m_TriggerBehavior == TRIGGER_CONSTANT)
		HandleConstantUnTrigger(dTriggerInstance);
	else
		HandleStandardUnTrigger(dTriggerInstance);
}





void ITrigger::UnTriggerObject(IObject* pObj)
{
	SendTrigger(pObj, true);
}

// UNWRITTEN: void ITrigger::TriggerObject(IObject* pObj)
// {
//   TGDamage aDamage;



















































// }


void ITrigger::CallStatus(bool)
{
	m_triggeredBy = saveGroup;
}



























void ITrigger::SlayEd_QueryDrawInfo(TArray<TInstRenderData*>&) { }


















IMPLEMENT_INSTANCE(ITriggerMulti, "ITrigger")


void ITriggerMulti::Trigger()
{
	ITrigger::Trigger();
}


















IMPLEMENT_INSTANCE(ITriggerBound, "ITrigger")


ITriggerBound::ITriggerBound()
{
	managerFlags |= 0x48;
	m_radius = 16.0f;
	m_height = 64.0f;
	m_width = 64.0f;
	m_length = 64.0f;
	m_boundOffset.Set(0.0f, 0.0f, 0.0f);
	m_triggerUponExit = false;
	m_untriggerUponExit = false;
	m_bCollideWithObjects = false;
	m_boundType = 0;
	m_testAgainst = 0x29c;
	m_bRetestAfterWait = false;

	m_OccupantId = 0;
	m_NoTriggerWhenOccupied = false;
}


ITriggerBound::~ITriggerBound() // NONMATCHING: needs out-of-line IEntity destructor in IEntity.h and matching base inlining
{
}


// UNWRITTEN: void ITriggerBound::CreateBounds()
// {
//   TMatrix4 mtx;
//   TCollisionParams_Cylinder cylinder;
//   TCollisionParams_Sphere sphere;
//   TCollisionParams_OBB box;
//   int i;


































// }

bool ITriggerBound::Init()
{
	m_bCollideWithObjects = false;
	m_enableGravity = false;

	if (!ITrigger::Init())
		return false;
	CreateBounds();

	return true;
}











































































































































































// UNWRITTEN: void ITriggerBound::Prop_Serialize()
// {
//   char* pDescBounds[5];






















// }

// UNWRITTEN: void ITriggerBound::Tick(const TGTickParams& params)
// {
//   IObject* pOccupant;
//   unsigned char Untrigger;
//   int i;




































// }



// UNWRITTEN: void ITriggerBound::Event_Touch(const TEventParams_Touch& params) { }







// UNWRITTEN: void ITriggerBound::HandleTouch(IObject* pObject)
// {














// }


// UNWRITTEN: void ITriggerBound::Event_UnTouch(const TEventParams_UnTouch& params)
// {
//   unsigned char DoNotUntrigger;
//   int i;
















































// }


// UNWRITTEN: void ITriggerBound::WaitTriggerDelayEnded()
// {
//   int ii;






// }


// UNWRITTEN: unsigned char ITriggerBound::CanObjectCauseTrigger(IObject* pObject)
// {
//   int i;
















// }

// UNWRITTEN: TVector ITriggerBound::GetPointInBound()
// {
//   TVector center;













// }


// UNWRITTEN: float ITriggerBound::GetPointInBoundWeight(const TVector& point)
// {
//   TVector center;
//   TVector offset;
//   float radiusWeight;
//   float heightWeight;
//   TVector offset;
//   float weight;
//   TVector offset;
//   float xWeight;
//   float zWeight;
//   float yWeight;


















// }

const char* ITriggerBound::GetIconName()
{
	return "TriggerBound";
}


// UNWRITTEN: unsigned char ITriggerBound::InBound(const TVector& point) const
// {
//   float HalfWidth;
//   float HalfLength;
//   TMatrix4& BoundMatrix;
//   TVector delta;
//   TPlane PlaneX;
//   TPlane PlaneY;
//   TPlane PlaneZ;
//   float Distance;

































// }




// UNWRITTEN: TVector ITriggerBound::GetRandomPointInBound() const
// {
//   TMatrix4& mat;
//   TVector output;
//   TVector2 circle;



































// }











































































































































































































































































































IMPLEMENT_INSTANCE(IFilterCounter, "ITrigger")

IFilterCounter::IFilterCounter()
{
	managerFlags |= 0x80;
	filterCounter = 2;
	m_allowRepeatedSources = false;
	m_bLogCount = false;
	m_bNumericMode = true;
}
IFilterCounter::~IFilterCounter() // NONMATCHING: needs out-of-line IEntity destructor in IEntity.h and matching base inlining
{
}
// UNWRITTEN: void IFilterCounter::Prop_Serialize()
// {






// }
void IFilterCounter::Trigger() // NONMATCHING: needs integer MathMax in the shared math headers
{
	IObject* pObject = m_pPreviousTrigger;
	if (m_bNumericMode)
	{
		if (filterCounter > 0)
		{
			filterCounter = filterCounter > 1 ? filterCounter - 1 : 0;
			if (filterCounter == 0)
				ITrigger::Trigger();
		}









	}
	else if (m_allowRepeatedSources || !dListTriggeredBy.Contains(pObject->GetID()))
	{
		dListTriggeredBy.Add(pObject->GetID());


		if (dListTriggeredBy.Length() == filterCounter)
		{
			ITrigger::Trigger();
		}
	}








}
void IFilterCounter::UnTrigger()
{
	if (m_bNumericMode)
	{
		++filterCounter;









	}
	else if (dListTriggeredBy.Length() != 0)
	{
		dListTriggeredBy.Remove(dListTriggeredBy.Length() - 1);
	}









}































bool IFilterCounter::SerializeSaveGame(TArchive& aArchive)
{
	if (!ITrigger::SerializeSaveGame(aArchive))
		return false;
	aArchive << filterCounter;
	aArchive << dListTriggeredBy;

	return true;
}































































































































































































// UNWRITTEN: void TTriggerGroup::Prop_Serialize(TScriptDef* pScriptDef)
// {




// }

















































































TCinematicTriggerData::TCinematicTriggerData()
{
	m_pObject = 0;
	m_nTriggerFlags = 0x15;
	m_bStartAtFirstEventTime = false;
	m_fCineStartTime = 0.0f;
	m_fCineTimeScale = 1.0f;
	m_bLoop = false;
}

// UNWRITTEN: void TCinematicTriggerData::Prop_Serialize(TScriptDef* pScriptDef)
// {
















// }




IMPLEMENT_INSTANCE(ITriggerCinematics, "IEntity")

ITriggerCinematics::ITriggerCinematics()
{

}

ITriggerCinematics::~ITriggerCinematics() // NONMATCHING: needs out-of-line IEntity destructor in IEntity.h and matching base inlining
{
}

// UNWRITTEN: void ITriggerCinematics::Prop_Serialize()
// {



// }

// UNWRITTEN: void ITriggerCinematics::Serialize(TArchive& aArchive)
// {
//   int ii;




















// }



















// UNWRITTEN: void ITriggerCinematics::Trigger()
// {
//   int ii;
//   int jj;





// }

// UNWRITTEN: void ITriggerCinematics::DoTrigger(const TCinematicTriggerData& aData, int nObjectIndex)
// {
//   IObject* pObject;
//   float m_fOriginalTime;
//   float fStartTime;
//   TCinematics* pCinematics;
//   TCinematic* pCinematic;






































// }


















































































































IMPLEMENT_INSTANCE(ITriggerShadowCaster, "ITrigger")




ITriggerShadowCaster::ITriggerShadowCaster()
{
}





// UNWRITTEN: void ITriggerShadowCaster::Prop_Serialize()
// {





// }





// UNWRITTEN: void ITriggerShadowCaster::Trigger()
// {
//   int i;
//   int Count;
//   IObject* pObject;
//   ICharacter* pCharacter;
//   int i;
//   int Count;
//   ICharacter* pCharacter;
//   int i;
//   int Count;
//   IMesh* pMesh;



































// }





// UNWRITTEN: void ITriggerShadowCaster::UnTrigger()
// {
//   int i;
//   int Count;
//   IObject* pObject;
//   ICharacter* pCharacter;
//   int i;
//   int Count;
//   ICharacter* pCharacter;
//   int i;
//   int Count;
//   IMesh* pMesh;





























// }
