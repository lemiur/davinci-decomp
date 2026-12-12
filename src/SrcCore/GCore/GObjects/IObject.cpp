#include "IObject.h"
#include "GO.h"
#include "GameExec.h"
#include "Manager_Object.h"
#include "InstanceManager.h"
// flags: -inline deferred
// Sleep_Allow at 005a0e10 expands the later definition of Sleep_Set.
#include "Types_Instance.h"
#include "ICharacter.h"
#include "StdArchive.h"
#include "StdSimple.h"
#include "EGInterface.h"
#include "EngineMain.h"
#include "GMMesh.h"
#include "ILightEffectsManager.h"



































































void TRotVelocity::Prop_Serialize(TScriptDef* pScriptDef) // NONMATCHING: bytes match but the object lacks a line table
{
	pScriptDef->_fl_Prop_Controller_Begin("Rotation Velocity", reinterpret_cast<TControllerInterface<int, void>&>(*this), 0, __FILE__, __LINE__);
	pScriptDef->Prop_Controller_AddNull("None");
	pScriptDef->_fl_Prop_Controller_Add("Use Rotational Velocity", TRotationVelocity(), __FILE__, __LINE__);
	pScriptDef->Prop_Controller_End();
}

void TRotVelocity::SetTrait(unsigned int nTrait)
{
	switch (m_nTrait) {
	case 0: m_pData = 0; break;
	case 1: delete m_pData; m_pData = 0; break;
	default: m_pData = 0; break; }

	m_nTrait = nTrait; switch (m_nTrait) {
	case 0: m_pData = 0; break;
	case 1: m_pData = new TRotationVelocity; break;
	default: m_pData = 0; break; }
}











IMPLEMENT_OBJECT(IObject, IInstance)
// UNWRITTEN: IObject::IObject()
// {



















































































































// }


TObjectTickData::TObjectTickData()
{	m_instantaniousVelocity.Set(0, 0, 0);
	m_averagevelocity.Set(0, 0, 0);
	m_oldLocation.Set(0, 0, 0);
	m_oldLocation.x = 1e38f;
}

// UNWRITTEN: IObject::~IObject()
// {
//   TDialogueEngine* de;



































// }

void IObject::Set_FadeOpacity(float opacity, TArray<IObject*>* pdLinkedObjects)
{
	if (pdLinkedObjects)
	{

		for (unsigned int i = 0, max = m_dLinkedFadingObjects.Length(); i < max; i++)
		{

			IObject* pObject = TGO::GetObject(m_dLinkedFadingObjects[i]);
			if (pObject)
			{
				if (!pdLinkedObjects->Contains(pObject))
				{
					pdLinkedObjects->Add(pObject);
					pObject->Set_FadeOpacity(opacity, pdLinkedObjects);
				}
			}
		}
	}
	m_fadeOpacity = opacity;
}

void IObject::Object_Remove()
{
	GetScriptDef()->Object_Remove(this);

	delete m_pObjectTickData;
	m_pObjectTickData = 0;
}













void IObject::Object_QueryList(TArray<IObject*>& aObjectList, TScriptDef* pDef, bool bIncludeChildren) { pDef->Object_QueryList(aObjectList, bIncludeChildren); }




void IObject::SetManagerFlags(unsigned int newManagerFlags)
{
	managerFlags = newManagerFlags; TGO::Object_UpdateManagerFlags(this);
}

TGMMesh* IObject::Mesh()
{
	TGMMeshSpec* pSpec = 0;
	TGMMesh* pMesh = 0;
	Mesh_Get(pSpec, pMesh);
	return pMesh;
}


TRGBA IObject::GetAmbient() const {
	const TRGBA& ambient = TGO::s_ambientLightAssign[m_ambientLightClass];
	return m_ambient.AddRGB(ambient);
}























void IObject::SlayEd_QueryDrawInfo(TArray<TInstRenderData*>&) {}
















bool IObject::InitRequest()
{
	if (IStandard->base.pIF->pStaticParams->delayInit && m_ghosted && TGO::GetPlayer() != this)
		if (managerFlags & 0x08000000)
			m_bDelayedInit = true;

	return Init();
}

// UNWRITTEN: unsigned char IObject::Init()
// {
//   unsigned int i;
//   unsigned int max;





































































// }


// UNWRITTEN: void IObject::InitInLevel()
// {
//   unsigned int i;
//   unsigned int num;














// }

bool IObject::Render_Init(TRenderGameData* pData)
{
	if (m_defaultRenderGroupPriority < 1) m_defaultRenderGroupPriority = 1;
	if (m_defaultRenderGroupPriority > 255) m_defaultRenderGroupPriority = 255;
	pData->m_drawOrderPriority = m_defaultRenderGroupPriority;

	if (m_defaultRenderAsBackdrop)
		pData->OrFlags(4);

	pData->SetGroup(m_defaultRenderSortGroup);

	TGMMeshSpec* pSpec;
	TGMMesh* pMesh;
	if (Mesh_Get(pSpec, pMesh) && pMesh)
		pData->m_pBoundSphere = &pMesh->m_boundSphere;

	return true;
}



void IObject::PreFirstFrame()
{
	if (m_triggerFlags & 0x20)
		SendTrigger(this);
}


















































































































































// UNWRITTEN: void IObject::Prop_Serialize()
// {




















































































// }



void IObject::GatherSequences(TSequenceUsageTracker*) {}

void IObject::Serialize(TArchive& aArchive)
{
	IInstance::Serialize(aArchive);
	SerializeHierarchy(aArchive);

	if (aArchive.IsReading())
	{
		// Legacy object references are integer IDs until link resolution.

		if ((int)m_pPassthroughTrigger > 0)
		{
			m_dPassthroughTrigger.Add(m_pPassthroughTrigger);
			m_pPassthroughTrigger = 0;
		}
	}
}

// UNWRITTEN: void IObject::SerializeProperties(TArchive& aArchive)
// {
















// }

// UNWRITTEN: void IObject::SerializeHierarchy(TArchive& aArchive)
// {
//   TArray aIDList;
//   int ii;
//   int nTotal;















// }

// UNWRITTEN: void IObject::SerializeClass(TArchive& aArchive)
// {
//   int nID;
//   unsigned char dummy;
//   int nParentID;
//   TArray aChildIDList;
//   TKeyframeList aKeyframeList;
//   int nTotal;
//   int ii;
//   TString strName;
//   int jj;
//   int ii;
//   int ii;
//   TKeyframe& aKeyframe;








































































































// }

void IObject::SerializeCheckpoint(TArchive& aArchive)
{



	unsigned int ulTmp = m_nCineState;
	aArchive << ulTmp;
	m_nCineState = CINESTATE(ulTmp);
}

// UNWRITTEN: void IObject::UpdateObjectLinks()
// {
//   TIDLinkHash* pHash;








// }

// UNWRITTEN: void IObject::UpdateIDLinks(TIDLinkHash& aIDLinkHash, unsigned int nUpdateTypes)
// {
//   TArray aChildList;
//   int ii;
//   int nTotal;

























// }

bool IObject::IsInstanceRef(IInstance* pInstance, unsigned int nUpdateTypes)
{
	bool bReturn = false;

	if (nUpdateTypes & UpdateHierarchy)
	{
		if (m_pParent == pInstance || Hier_IsChild(rtti_cast<IObject>(pInstance)))
		{
			bReturn = true;
		}
	}

	return bReturn || IInstance::IsInstanceRef(pInstance, nUpdateTypes);
}

void IObject::UpdateInstanceRef(IInstance* pInstanceOld, IInstance* pInstanceNew, unsigned int nUpdateTypes)
{
	if (nUpdateTypes & UpdateHierarchy)
	{
		for (int ii = m_dChildren.Length() - 1; ii >= 0; --ii)
		{
			if (m_dChildren[ii] == pInstanceOld)
			{

				rtti_cast<IObject>(pInstanceOld)->Hier_SetParent(0);

				if (pInstanceNew)
				{

					rtti_cast<IObject>(pInstanceNew)->Hier_SetParent(this);
				}
			}
		}

		if (m_pParent == pInstanceOld)
		{
			Hier_SetParent(rtti_cast<IObject>(pInstanceNew));
		}
	}

	IInstance::UpdateInstanceRef(pInstanceOld, pInstanceNew, nUpdateTypes);
}

void IObject::AccumulateInstanceRef(TArray<IInstance*>& aInstanceArray, unsigned int nUpdateTypes)
{
	if (nUpdateTypes & UpdateHierarchy)
	{
		for (int ii = 0, iTotal = m_dChildren.Length(); ii < iTotal; ++ii)
		{
			aInstanceArray.Add(m_dChildren[ii]);
		}

		aInstanceArray.Add(Hier_GetParent());
	}

	IInstance::AccumulateInstanceRef(aInstanceArray, nUpdateTypes);
}

// UNWRITTEN: float IObject::QueryRenderAlpha(bool applyNearFade)
// {
//   float alpha;

















// }
// UNWRITTEN: float IObject::CinematicsAlpha()
// {



// }






















void IObject::Trigger() {}



void IObject::UnTrigger() {}

// UNWRITTEN: CINESTATE IObject::Cine_Play(CINESTATE nNewState, bool bRelative)
// {
//   CINESTATE nReturn;

























































// }
// UNWRITTEN: void IObject::CinematicsTrigger(const TString& strSequence, bool bRelative)
// {
//   int nCinematic;


















// }

void IObject::Ghost()
{
	if (m_ghosted)
		return;



	m_ghosted = true;

	TGO::Collision_EnableAll(this, false);

	m_renderEnabled = false;

	UpdateTickDisabled();

	for (unsigned int i = 0, num = m_dLightEffects.Length(); i < num; ++i)
		m_dLightEffects[i].Ghost();
}




void IObject::DelayedInit() {}

void IObject::CheckDelayedInit()
{
	if (!m_bDelayedInit)
		return;
	m_bDelayedInit = false;
	gGame->m_pManagerObject->Push_Initializing(this);
	DelayedInit();
	gGame->m_pManagerObject->Pop_Initializing();
	TGO::Collision_InitPhysics(this);
}

void IObject::UnGhost()
{
	if (!m_ghosted)
		return;

	m_ghosted = false;

	CheckDelayedInit();



	TGO::Collision_EnableAll(this, true);

	if (IStandard->base.pIF->pStaticParams)
		m_renderEnabled = TGO::RenderEnabled(this);
	else
		m_renderEnabled = true;

	UpdateTickDisabled();

	for (unsigned int i = 0, num = m_dLightEffects.Length(); i < num; ++i)
		m_dLightEffects[i].UnGhost();
}

// UNWRITTEN: /* static */ unsigned char IObject::GlobalSendTrigger(IObject* pObject, bool unTrigger, IObject* pFrom, bool _bCinematicsTrigger, const TString* pCinematicName, bool bRelative)
// {
//   unsigned char bReturn;
//   TTriggerInfo aDummyData;
//   unsigned int nTriggerEventID;
//   unsigned char bResultUntrigger;
//   unsigned char bResultCinematics;
//   unsigned char bCinematicsTrigger;
//   int nTriggerStackDepth;
//   IObject* pScan;
//   TString message;
//   IObject* pScan;
//   unsigned char passThrough;
//   unsigned char passThroughUntrigger;
//   int ii;
//   IObject* pPassThrough;
//   char szStrDest[128];
//   char szStrFrom[128];
//   unsigned int nStrDest;
//   TTriggerInfo aTriggerInfo;


































































































































































































// }
bool IObject::SendTrigger(IObject* pObject, bool unTrigger)
{

	if (pObject) return GlobalSendTrigger(pObject, unTrigger, this, (m_triggerFlags & 0x10) != 0, &m_strTargetCinematicSequence, m_bCinematicTriggerRelative);
	return false;

}
// UNWRITTEN: unsigned char IObject::EnablerEnabled() const
// {

// }





















void IObject::InstantKill(IObject* pKilledBy)
{
	TGO::Object_Destroy(this, pKilledBy, TGDamage());
}



bool IObject::Sleep_AttemptToSleep() { return true; }
void IObject::Sleep_Allow(bool status)
{
	if (status)
		m_sleepData.neverSleep = false;
	else
	{
		m_sleepData.neverSleep = true;
		Sleep_Set(false);
	}
}

void IObject::Sleep_Set(bool state)
{
	if (state == m_sleepData.asleep)
		return;

	m_sleepData.asleep = state;
	if (gGame)
		gGame->m_pManagerObject->AddToDirtySectorList(this);
}

bool IObject::Cine_IsEventTypeSupported(int nType)
{
	switch (nType)
	{
	case 1001:
	case 1008:
	case 1009:
	case 1002:
	case 1005:
	case 20001:
	case 20002:
		return true;
	}

	return false;
}

// bool IObject::Cine_Select(const TString& desc) // NONMATCHING: needs TCinematics::Find in TCinematics.h
// {
// 	bool bReturn = false;

// 	if (m_pCinematics)
// 	{
// 		bReturn = Cine_Select(m_pCinematics->Find(*desc));
// 	}

// 	return bReturn;
// }

// bool IObject::Cine_Select(int nIndex) // NONMATCHING: needs TCinematics::IsCinematicValid and SetCurrentCinematic in TCinematics.h
// {
// 	bool bReturn = false;

// 	if (m_pCinematics)
// 	{
// 		bReturn = m_pCinematics->IsCinematicValid(nIndex);

// 		if (bReturn)
// 		{
// 			m_pCinematics->SetCurrentCinematic(nIndex);
// 		}
// 	}

// 	return bReturn;
// }









// UNWRITTEN: void IObject::Cine_Tick(float fElapsed)
// {
//   float fNextTime;
//   unsigned char bSavedEnableGravityValue;
//   CINE_UPDATEMODE nTranslationMode;
//   CINE_UPDATEMODE nOrientationMode;
//   TMatrix4 tmRelative;
//   TMatrix4 tmBefore;
//   TMatrix4 after;
//   TMatrix4 beforeInverse;
//   TMatrix4 delta;
//   TMatrix4 tmNew;
//   TVector v1;
//   TMatrix4 tmWorld;
//   TMatrix4 tmWorldInv;
//   TMatrix4 tmDelta;
//   TVector v2;






































































































































// }

bool IObject::Cine_IsPlaying()
{
	return m_pCinematics && m_nCineState != CINESTATE_STOP;
}

// bool IObject::Cine_IsOnSpline() // NONMATCHING: needs TCinematics::IsTransformationApplicable in TCinematics.h
// {
// 	return Cine_IsPlaying() && m_pCinematics && m_pCinematics->IsTransformationApplicable();
// }

// bool IObject::Cine_SetTimeScale(float fScale) // NONMATCHING: needs TCinematics::SetTimeScale in TCinematics.h and ICinematicsManager::_LogObjEvent in ICinematicsManager.h
// {
// 	bool bReturn = false;

// 	if (m_pCinematics)
// 	{
// 		char buf[256] = "SetTimeScale ";
// 		char num[64];

// 		strcat(buf, FToA(fScale, num, 2));

// 		ICinematicsManager::GetSingleton()->_LogObjEvent();

// 		m_pCinematics->SetTimeScale(fScale);
// 		bReturn = true;
// 	}

// 	return bReturn;
// }

// float IObject::Cine_GetTimeScale() // NONMATCHING: needs TCinematics::GetTimeScale() in TCinematics.h
// {
// 	float fReturn = 0.0f;

// 	if (m_pCinematics)
// 	{
// 		fReturn = m_pCinematics->GetTimeScale();
// 	}

// 	return fReturn;
// }

// float IObject::Cine_GetTime() // NONMATCHING: needs TCinematics::GetTime in TCinematics.h
// {
// 	return m_pCinematics ? m_pCinematics->GetTime() : 0.0f;
// }

// bool IObject::Cine_SetTime(float fTime) // NONMATCHING: needs TCinematics::SetTime in TCinematics.h and ICinematicsManager::_LogObjEvent in ICinematicsManager.h
// {
// 	bool bReturn = false;

// 	if (m_pCinematics)
// 	{
// 		char buf[256] = "SetTime ";
// 		char num[64];

// 		strcat(buf, FToA(fTime, num, 2));

// 		ICinematicsManager::GetSingleton()->_LogObjEvent();

// 		m_pCinematics->SetTime(fTime);
// 		bReturn = true;
// 	}

// 	return bReturn;
// }

// float IObject::Cine_GetLastEventTime() // NONMATCHING: needs TCinematics::GetCurrentCinematic()->m_lastEventTime in TCinematics.h
// {
// 	float fReturn = 0.0f;

// 	if (m_pCinematics)
// 	{
// 		fReturn = m_pCinematics->GetCurrentCinematic()->m_lastEventTime;
// 	}

// 	return fReturn;
// }

// bool IObject::Cine_IsFinished() // NONMATCHING: needs TCinematics::IsDone in TCinematics.h
// {
// 	bool bReturn = true;

// 	switch (m_nCineState)
// 	{
// 	case CINESTATE_PLAY:
// 		bReturn = m_pCinematics->IsDone();
// 		break;
// 	case CINESTATE_STOP:
// 		bReturn = true;
// 		break;
// 	case CINESTATE_DIRECTOR_PLAYING:
// 		bReturn = false;
// 		break;
// 	}

// 	return bReturn;
// }

TVector IObject::GetVelocityCenterPosition() const
{
	return Mtx_GetPosition();
}




void IObject::TickOrFixedTick(unsigned int managerFlag, const TGTickParams& params)
{




	if (managerFlag & 8)
		Tick(params);
	else if (managerFlag & 4)
		FixedTick(params);


}



void IObject::FixedTick(const TGTickParams&) {}

// UNWRITTEN: void IObject::Tick(const TGTickParams& params)
// {
//   TVector newVelocity;
//   float newVelLen;


















































// }
































































// UNWRITTEN: float IObject::Render_ComputeAlphaFadeDistance(const TMatrix4& cameraMatrix)
// {
//   TVector deltaFromCamera;
//   float l;
//   float minDistance;
//   float maxDistance;
//   ILevelProperties* pLevel;
//   float rel;
























// }












void IObject::Event_Bump(const TEventParams_Bump& params, TEventOutput_Bump& output) { Rsp_Response(params, output); }





void IObject::Event_InitiateDeath(TEventParams_InitiateDeath& params)
{
	m_isDeathInitiated = true;

	if (TGO::GetPrimaryCharacter() == this && TGO::GodMode())
		params.m_disallow = true;
}

void IObject::Event_Die(TEventParams_Die&)
{


	if (m_pTriggerWhenDead)
		SendTrigger(m_pTriggerWhenDead);












	TArray<IObject*> children;
	children.Add(m_dChildren);
	TEventParams_LoseParent loseParentparams;
	loseParentparams.m_pObject = this;
	for (int n = 0; n < children.Length(); ++n)
	{
		children[n]->Event_LoseParent(loseParentparams);
	}
}

// UNWRITTEN: unsigned char IObject::Event_GainParent(const TEventParams_GainParent& params)
// {






// }

// UNWRITTEN: void IObject::Event_LoseParent(const TEventParams_LoseParent&)
// {




// }
























void IObject::Event_LoseChild(const TEventParams_LoseChild&) {}

void IObject::Event_Delete()
{


	if (Cine_IsPlaying())
		Cine_Play(CINESTATE_STOP, false);

	delete m_pPathData;
	m_pPathData = 0;











	if (TGO::GetObject(id))
	{
		TGO::Hier_FreeChildren(this);
		Hier_SetParent(0);
	}


	for (unsigned int i = 0, num = m_dLightEffects.Length(); i < num; ++i)
		m_dLightEffects[i].Event_Delete();
}








// UNWRITTEN: TVector IObject::GetTrajectory(const TVector& destination, float speed)
// {
//   TVector origin;
//   TVector path;
//   float dy;
//   float time;
//   float a;
//   float vy;
//   TVector trajectory;
















// }

























































TMatrix4& IObject::Mtx_GetAbsolute() const { return const_cast<TMatrix4&>(m_matrix); }



TMatrix4& IObject::Mtx_GetWorld() const { return const_cast<TMatrix4&>(m_matrix); }







// UNWRITTEN: TMatrix4 IObject::Mtx_GetKeyframeWorld() const
// {
//   TMatrix4 hier;





























// }






















// UNWRITTEN: TMatrix4 IObject::Mtx_GetKeyframeWorld(float fTime) const
// {









// }

// UNWRITTEN: float IObject::Cine_GetTimeFromClosestPosition(const TVector& pos)
// {
//   TCinematic* pCinematic;
//   TVector p;















// }
















const char* IObject::Cine_GetScriptName()
{
	return "";
}
















// UNWRITTEN: TMatrix4 IObject::Mtx_GetKeyframeLocal(TCinematic* pCinematic) const
// {
//   TMatrix4 tmReturn;















// }

// UNWRITTEN: TMatrix4 IObject::Mtx_GetKeyframeLocal(float fTime, TCinematic* pCinematic) const
// {
//   TMatrix4 tmReturn;















// }

// UNWRITTEN: unsigned char IObject::Mtx_GetKeyframeHierarchyRelative(TMatrix4& output) const
// {















// }
// UNWRITTEN: TMatrix4 IObject::Mtx_GetKeyframeHierarchyRelative(TCinematic* pCinematic) const
// {
//   TMatrix4 tmReturn;



















// }

// UNWRITTEN: TMatrix4 IObject::Mtx_GetKeyframeHierarchyRelative(float fTime, TCinematic* pCinematic) const
// {
//   TMatrix4 tmReturn;
//   TMatrix4x4 tm;






























// }




TMatrix4& IObject::Mtx_GetOriginalWorld() const { return const_cast<TMatrix4&>(m_matrix); }

const TVector& IObject::Mtx_GetAxis(unsigned int axis) const
{
	switch (axis)
	{
	case 0:
		return m_matrix.rx;
	case 1:
		return m_matrix.ry;
	case 2:
		return m_matrix.rz;
	case 3:
		return m_matrix.rl;

	default:
		return m_matrix.rl;
	}
}
void IObject::SetVelocity(const TVector& incoming)
{
	m_velocity = incoming;
}
void IObject::SetAverageVelocity(const TVector& v)
{
	if (!m_pObjectTickData) m_pObjectTickData = new TObjectTickData;
	m_pObjectTickData->m_averagevelocity = v;
}
// UNWRITTEN: void IObject::Mtx_SetRelative(const TMatrix4& relative, bool applyDeltaToChildren)
// {
//   TMatrix4 result;
//   int ii;
//   int nTotal;
//   IObject* pObject;
















// }
// UNWRITTEN: void IObject::Mtx_MeshVersionCorrect()
// {
//   TGMMeshSpec* pSpec;
//   TGMMesh* pMesh;
//   TMatrix4 pre;
//   TMatrix4 newMatrix;















// }
void IObject::MatrixNormalize(TMatrix4& matrix) // NONMATCHING: Cross results copied directly without stack temporaries
{
	matrix.rx.Normalize();
	matrix.rz = Cross(matrix.rx, matrix.ry);
	matrix.rz.Normalize();
	matrix.ry = Cross(matrix.rz, matrix.rx);
}


void IObject::Interpolate(const TGInterpolateParams&) {}

void IObject::Hier_SetParent(IObject* pParent)
{
	TGO::Hier_SetParent(pParent, this);
}







// UNWRITTEN: void IObject::GetAsTarget(TGTargetProspect& aProspect, const IObject*, const TGTargeterTransform& aTransform) const
// {
//   TVector toProspect;
//   TVector relative;
//   float angle;













// }































TGMAttachment* IObject::Attachment_Get(const TIDString& name, bool fCreateIfNotFound)
{
	TGMMesh* pMesh = Mesh();


	if (!pMesh)
		return 0;

	for (int i = 0; i < pMesh->m_dAttachment.Length(); ++i)
	{
		if (pMesh->m_dAttachment[i])
			if (pMesh->m_dAttachment[i]->m_name == name)
				return pMesh->m_dAttachment[i];
	}





	return fCreateIfNotFound ? Attachment_Add(name, m_matrix) : 0;


}
















TGMAttachment* IObject::Attachment_Add(const TIDString& strName, const TMatrix4& worldPosition) // NONMATCHING: vector comparisons branch separately and save an extra register
{
	TMatrix4 offset;

	if (worldPosition == m_matrix)
		offset.Identity();
	else
	{
		TMatrix4 matrix = m_matrix;
		TMatrix4 inverse;
		inverse.Inverse(matrix);
		offset = worldPosition * inverse;
	}


	TGMAttachment* pAttach = new TGMAttachment(strName, offset, &m_matrix, false);

	pAttach->m_bDelete = true;

	bool bEmptySlot = false;

	for (int i = 0; i < Mesh()->m_dAttachment.Length(); ++i)
	{
		if (!Mesh()->m_dAttachment[i])
		{
			Mesh()->m_dAttachment[i] = pAttach;
			bEmptySlot = true;
			break;
		}
	}

	if (!bEmptySlot)
		Mesh()->m_dAttachment.Add(pAttach);

	return pAttach;
}

void IObject::Attachment_Release(TGMAttachment* pAttachment)
{
	if (!pAttachment || !pAttachment->m_bDelete)
		return;


	TGMMesh* pMesh = Mesh();

	for (int i = 0; i < pMesh->m_dAttachment.Length(); ++i)
	{
		if (pMesh->m_dAttachment[i] == pAttachment)
			pMesh->m_dAttachment[i] = 0;
	}

	delete pAttachment;
}



















// UNWRITTEN: void IObject::Mtx_SetWorld(const TMatrix4& _input)
// {
//   TMatrix4 input;










































































// }


















// UNWRITTEN: void IObject::ApplyPathModify()
// {
//   TPathNodeConnection* pConnections;
//   int i;





// }

// UNWRITTEN: void IObject::CalculateNetwork(bool bUpdateAllNetworks)
// {
//   TPathNode* pNodes;
//   TPathNodeConnection* pConnections;
//   int nodeCount;
//   int n;
//   TPathNode& node;
//   TVector v1;
//   int c;
//   TPathNodeConnection& conn;
//   TVector v2;






























// }




// void IObject::ModifyPath(TPathNodeConnection& connection) { connection.flags = 0; } // NONMATCHING: needs TPathNodeConnection::flags in IPathNode.h

// UNWRITTEN: void IObject::SetModifiesPaths(bool bApplyOn, bool bUpdateAllNetworks)
// {
















// }






















TTextureMaterialType IObject::GetTextureMaterialType(int) { return TEXTURE_MATERIAL_DEFAULT; }

// UNWRITTEN: /* static */ TTextureMaterialType IObject::GetTextureMaterialType(const TEventParams_Touch& params)
// {









// }

// UNWRITTEN: /* static */ TTextureMaterialType IObject::GetTextureMaterialType(const TEventParams_Bump& params)
// {































// }
































// bool IObject::SerializeSaveGame(TArchive& aArchive) // NONMATCHING: needs TCinematics::SerializeSaveGame in TCinematics.h
// {

// 	if (aArchive.IsReading())
// 	{
// 		bool bGhosted;
// 		aArchive.Serialize(&bGhosted, sizeof(bGhosted));
// 		if (bGhosted)
// 			Ghost();
// 		else
// 			UnGhost();
// 	}
// 	else
// 	{
// 		bool bGhosted = Ghosted();
// 		aArchive.Serialize(&bGhosted, sizeof(bGhosted));
// 	}


// 	if (m_pCinematics)
// 	{
// 		if (!m_pCinematics->SerializeSaveGame(aArchive))
// 			return false;
// 	}
// 	return true;
// }

void IObject::SetPlayingCinematic(bool status)
{
	m_fPlayingCinematic = status;
	UpdateTickDisabled();
}
void IObject::SetWaitingForDeletion()
{
	m_waitingForDeletion = true;
	UpdateTickDisabled();
}

void IObject::SetDisabled(unsigned char state)
{
	m_disabled = state; if (state)
		m_sleepData.asleep = true;
	UpdateTickDisabled();
}











































// UNWRITTEN: void IObject::MirroredRender(const TMatrix4& reflectMtx, const TGRenderParams& params)
// {
//   TMatrix4 save;
//   unsigned char saveBeingMovedByParent;
//   TGRenderParams reflectParams;

















// }
