#include "IFXGroup.h"
// ResourceFree calls the group template destructor out of line.
// flags: -inline auto,deferred,level=8,bottomup
#define FX_IMPLEMENT_SCRIPT(Type, Parent) \
	TScriptDefTemplate<Type> __s_##Type##ScriptDef(#Type, #Parent); \
	TScriptDef* Type::GetScriptDef() { return &__s_##Type##ScriptDef; } \
	unsigned int Type::GetScriptSize() { return sizeof(Type); } \
	const char* Type::GetScriptName() const { return #Type; }

#include "StdSimple.h"
#include "EGInterface.h"
#include "GO.h"
#include "TFXParticleInstance.h"

static inline TCrashDataContext SetFXCrashContext(const TCrashDataContext& context)
{
	TEInterface* pIF = IStandard->base.pIF;
	TCrashDataContext save = pIF->context;
	pIF->context = context;
	return save;
}





























































void TFXGroupTemplate::Clear()
{
	for (int ii = 0; ii < m_dEventArray.Length(); ++ii)
	{
		if (m_dEventArray[ii])
			delete m_dEventArray[ii];
	}
	m_dEventArray.Clear();
}



TFXGroupTemplate::~TFXGroupTemplate()
{
	Clear();
}





















TFXEventMapper* TFXGroupTemplate::GetEventMapper(int nIndex)
{
	TFXEventMapper* pReturn = 0;
	if (nIndex >= 0 && nIndex < m_dEventArray.Length())
	{
		pReturn = m_dEventArray[nIndex];
	}

	return pReturn;
}




int TFXGroupTemplate::GetEventMapperCount() { return m_dEventArray.Length(); }













































int TFXGroupTemplate::FindParentMesh(const TString& name) const
{
	for (int ii = 0; ii < m_dEventArray.Length(); ++ii)
	{
		if (m_dEventArray[ii]->m_aTemplateType == FX_MESH && !StrICmp(*name, *m_dEventArray[ii]->m_strTemplateName))
			return ii;
	}
	return -1;
}


void TFXGroupTemplate::BindMappersToParents() // NONMATCHING: parent search register allocation differs
{
	for (int ii = 0, count = m_dEventArray.Length(); ii < count; ++ii)
	{
		int parent = FindParentMesh(m_dEventArray[ii]->m_strParentMesh);
		if (parent >= 0)
		{
			m_dEventArray[ii]->m_nParentIndex = parent;
		}
		else
		{
			m_dEventArray[ii]->m_nParentIndex = -1;
		}
	}
}













































































































































// UNWRITTEN: unsigned char TFXGroupTemplate::Serialize(TArchive& aArchive, TString& strError)
// {
//   unsigned char bReturn;
//   int nVer;
//   int nFade;
//   int nEventMapCount;
//   TFXEventMapper* pfxMapper;
//   int ii;
//   TString msg;
//   int nEventMapCount;
//   TFXEventMapper* pfxMapper;
//   int ii;
//   int nVer;
//   int nFade;
//   int nEventMapCount;
//   int ii;









































































































































// }

void* TFXGroupTemplate::ResourceSerialize(TArchive& aArchive, int, const TFileName&)
{
	TFXGroupTemplate* pTemplate = new TFXGroupTemplate;
	TString strError;



	pTemplate->Serialize(aArchive, strError);










	return pTemplate;
}

void TFXGroupTemplate::ResourceFree(void* pData)
{
	delete static_cast<TFXGroupTemplate*>(pData);
}



// UNWRITTEN: /* static */ void TFXGroupTemplate::Setup() { }




inline void IFXGroup::ClearInstances()
{
	Reset();
	for (int ii = 0, iTotal = m_dInstanceArray.Length(); ii < iTotal; ++ii)
	{
		if (m_dInstanceArray[ii])
		{
			TFXEffectsInstanceManager::FreeDynamicInstance(m_dInstanceArray[ii]);
			m_dInstanceArray[ii] = 0;
		}
	}
	m_dInstanceArray.Clear();
}




FX_IMPLEMENT_SCRIPT(IFXGroup, IGroupEntity)
IFXGroup::IFXGroup() // NONMATCHING: m_dChunkArray and m_dEmissionArray element types unresolved
	: m_boundWarningIssued(false), m_pMatrixSeries(0), m_numMatrices(0),
	  m_bRenderAlways(false), m_fGroupAlphaMultiplier(1.0f), m_fGroupAlphaAdd(0.0f),
	  m_alwaysTickOffscreen(false), m_nRenderGroupOverride(6)
{

	managerFlags |= 0x400089;



	managerSortOrder = 4;
	m_renderClassify = 12;
	m_timerGroup = 11;
	m_paGroup = 0;
	m_bEnabled = false;

	m_nBoneIndex = -1;
	m_aAttachmentType = PARTICLE_ATTACH_WORLD;
	m_bDebugSphere = false;
	m_pInternalAttachmentPtr = 0;
	m_attachmentObjectId = 0;
	m_pAttachmentSafetyMesh = 0;
	m_pMesh = 0;

	m_aState = PARTICLE_EVENT_RESET;

	m_useTickVelocities = false;



	m_bAxisRender = false;
	m_fAxisSize = 100.0f;

	m_fGroupScale = 1.0f;

	m_bPlaced = false;
	m_bHasLivingParticles = false;

	m_seriesCallback = 0;
	m_skipMatrixSeriesCallback = false;

	m_bitInstanceState = 0;


	Ghost();

	Reset();




}

IFXGroup::~IFXGroup() // NONMATCHING: m_dChunkArray and m_dEmissionArray element types unresolved
{




	ClearInstances();
}















void IFXGroup::Reset() // NONMATCHING: program modifier loop rows collapse to line 645
{

	m_aState = PARTICLE_EVENT_RESET;

	for (int ii = 0; ii < m_dInstanceArray.Length(); ++ii)
	{
		if (m_dInstanceArray[ii])
		{
			m_dInstanceArray[ii]->Reset();
		}
	}



	for (int ii = 0; ii < 4; ii++)
		m_fProgramMod[ii] = 1.0f;

	m_Age = 0.0f;
	m_OldAge = 0.0f;
	m_tmRotation.Identity();
	m_vOffsetPos.Zero();
}

// UNWRITTEN: unsigned char IFXGroup::Init()
// {
//   unsigned char bReturn;
//   TFXGroupTemplate* pGroupAsset;


























































// }















// UNWRITTEN: void IFXGroup::Tick(const TGTickParams& params)
// {
//   int ii;
//   int iTotal;
//   unsigned char bIsActive;









































// }









void IFXGroup::Ghost()
{
	if (!Ghosted())
	{
		IObject::Ghost();
		Instance_Release();
	}

}

void IFXGroup::UnGhost()
{
	if (Ghosted())
	{
		IObject::UnGhost();

		Instance_Restore();
	}

}

void IFXGroup::Event_Sleep()
{
	Instance_Release();
}


void IFXGroup::Event_Wake()
{
	Instance_Restore();
}


void IFXGroup::Instance_Release() // NONMATCHING: crash context temporary and register allocation differ
{

	int id = GetID();
	TCrashDataContext save = SetFXCrashContext(TCrashDataContext(TCrashArea(5), id, "IFXGroup::Instance_Release 1"));
	m_bitInstanceState = 0;
	for (int ii = 0, iTotal = m_dInstanceArray.Length(); ii < iTotal; ++ii)
	{
		if (m_dInstanceArray[ii])
		{
			IStandard->base.pIF->context = TCrashDataContext(TCrashArea(5), id, "IFXGroup::Instance_Release Loop");
			m_bitInstanceState |= 1 << ii;
			m_dInstanceArray[ii]->Reset();
			TFXEffectsInstanceManager::FreeDynamicInstance(m_dInstanceArray[ii]);
			m_dInstanceArray[ii] = 0;
		}
	}
	IStandard->base.pIF->context = save;

}

void IFXGroup::Instance_Restore() // NONMATCHING: crash context temporary and register allocation differ
{
	int id = GetID();
	TCrashDataContext save = SetFXCrashContext(TCrashDataContext(TCrashArea(5), id, "IFXGroup::Instance_Restore 1"));

	for (int ii = 0, iTotal = m_dInstanceArray.Length(); ii < iTotal; ++ii)
	{
		if (!m_dInstanceArray[ii] && (m_bitInstanceState & (1 << ii)))
		{
			IStandard->base.pIF->context = TCrashDataContext(TCrashArea(5), id, "IFXGroup::Instance_Restore Loop");
			TFXEventMapper* pMapper = m_paGroup->GetEventMapper(ii);
			if (pMapper && pMapper->m_pTemplate)
			{
				IStandard->base.pIF->context = TCrashDataContext(TCrashArea(5), id, "IFXGroup::Instance_Restore Loop 2");
				m_dInstanceArray[ii] = TFXEffectsInstanceManager::AllocDynamicInstance(pMapper->m_pTemplate);
				Update_DynamicInstance(m_dInstanceArray[ii], pMapper);
			}
		}
	}

	m_bitInstanceState = 0;
	UpdateGroupPosition();
	UpdateLastPosition();

	IStandard->base.pIF->context = save;

}

void IFXGroup::SetSleeper(bool bCanSleep)
{
	m_sleepData.neverSleep = !bCanSleep;
}






























void IFXGroup::PostRender(const TGRenderParams&) {}




















void IFXGroup::SetMatrixSeries(TMatrix4* pMatrixList, int numMatrices)
{
	m_pMatrixSeries = pMatrixList;
	m_numMatrices = numMatrices;
}







// UNWRITTEN: void IFXGroup::Render(const TGRenderParams& params)
// {
//   TMatrix4 tmPosition;
//   TParticleRenderAttributes aRenderAttribs;
//   TMatrix4& tmCamera;
//   TMatrix4 tmObject;
//   TVector vCamObjVector;
//   float fFade;
//   float fAngledFade;
//   float fFadeNear;
//   float fFadeFar;
//   unsigned char bFade;
//   float fDist;
//   float fRange;
//   float fPos;
//   float fTheta;
//   float fMappedAngle;
//   unsigned char bRenderAxis;
//   TMatrix4 tmAxis;
//   int ii;
































































































































// }

// UNWRITTEN: unsigned char IFXGroup::SetupMatrixSeries(const TGRenderParams& params)
// {
//   TMatrix4* tempSeries;
//   int numMatrices;

























// }

// UNWRITTEN: unsigned char IFXGroup::Render_Init(TRenderGameData* pData)
// {

































































// }

void IFXGroup::Mtx_SetWorld(const TMatrix4& input)
{
	IObject::Mtx_SetWorld(input);

	m_boundSphere.m_currentCenter = Mtx_GetPosition();
}

// UNWRITTEN: void IFXGroup::Render_UpdateAttachmentBoundSphere()
// {
//   IObject* pAttachedTo;
//   TGMMesh* pMesh;



































// }



































































































































// UNWRITTEN: void IFXGroup::Prop_Serialize()
// {



// }

int IFXGroup::DoTick(float fElapsed)
{
	if (fElapsed == 0.0f) return 0;


	int nParticlesLiving = 0;

	m_Age += fElapsed;

	UpdateGroupPosition();

	Tick_PreProcess();

	for (int ii = 0; ii < 4; ++ii)
	{
		TModulatorManager::SetProgrammableModulator(ii, m_fProgramMod[ii]);
	}

	for (int ii = 0; ii < m_dInstanceArray.Length(); ++ii)
	{
		if (m_dInstanceArray[ii])
		{
			nParticlesLiving += m_dInstanceArray[ii]->Tick(fElapsed, this);
		}
	}

	if (nParticlesLiving > 0) m_bHasLivingParticles = true;
	else m_bHasLivingParticles = false;

	Tick_PostProcess();



	return 1;
}

// UNWRITTEN: /* static */ IFXGroup* IFXGroup::Alloc(const char* pszFilename, const TIDString& pID)
// {
//   IFXGroup* pNewGroup;













// }





























// UNWRITTEN: /* static */ unsigned char IFXGroup::PreCache(const char* pszFilename, const TIDString&)
// {
//   unsigned char bReturn;
//   TFXGroupTemplate* pGroup;
//   int nTemplateCount;
//   int ii;












































// }






// UNWRITTEN: void IFXGroup::SendEvent(const TFXEvent& aEvent)
// {
//   unsigned char bCreation;
//   TCrashDataContext save;
//   int ii;
//   TCrashDataContext save;
//   int ii;
//   TCrashDataContext save;
//   int ii;
//   TCrashDataContext save;
//   unsigned char bActive;














































































































































































































































// }



























bool IFXGroup::IsActive() // NONMATCHING: crash context temporary and register allocation differ
{

	if (!m_paGroup)



		return false;


	TCrashDataContext save = SetFXCrashContext(TCrashDataContext(TCrashArea(5), id, "IFXGroup 1"));
	bool bActive = false;

	if (IStandard->base.pIF->pStaticParams)
	{


		for (int ii = 0, iTotal = m_dInstanceArray.Length(); ii < iTotal; ++ii)
		{
			IStandard->base.pIF->context = TCrashDataContext(TCrashArea(5), id, "IFXGroup 2");
			if (m_dInstanceArray[ii])
			{
				IStandard->base.pIF->context = TCrashDataContext(TCrashArea(5), id, "IFXGroup 3");
				if (m_dInstanceArray[ii]->IsActive())
				{

					bActive = true;
				}
				else
				{
					IStandard->base.pIF->context = TCrashDataContext(TCrashArea(5), id, "IFXGroup 4");
					if (m_dInstanceArray[ii]->GetType() != FX_STRIP)
					{
						IStandard->base.pIF->context = TCrashDataContext(TCrashArea(5), id, "IFXGroup 5");
						TFXEffectsInstanceManager::FreeDynamicInstance(m_dInstanceArray[ii]);
						m_dInstanceArray[ii] = 0;
					}
				}
			}
		}
	}
	else
	{














		for (int ii = 0, iTotal = m_dInstanceArray.Length(); ii < iTotal; ++ii)
		{
			if (m_dInstanceArray[ii])
			{
				if (m_dInstanceArray[ii]->IsActive())
				{
					if (m_dInstanceArray[ii]->GetTemplate())
					{




						bActive = true;
					}
				}
				else if (m_dInstanceArray[ii]->GetType() != FX_STRIP)
				{
					TFXEffectsInstanceManager::FreeDynamicInstance(m_dInstanceArray[ii]);
					m_dInstanceArray[ii] = 0;
				}
			}

		}
	}










	IStandard->base.pIF->context = save;
	return bActive;
}

void IFXGroup::UpdatePosition(const TVector& pos)
{

	TMatrix4 mat = Mtx_GetWorld();
	mat.rl = pos;
	Mtx_SetWorld(mat);
	m_bPositionDirty = true;
	if (!m_bPlaced)
	{
		UpdateLastPosition();
		m_bPlaced = true;
	}
}

void IFXGroup::UpdatePosition(const TMatrix4& mat)
{

	Mtx_SetWorld(mat);
	m_bPositionDirty = true;
	if (!m_bPlaced)
	{
		UpdateLastPosition();
		m_bPlaced = true;
	}
}

// UNWRITTEN: void IFXGroup::UpdateGroupPosition()
// {
//   IObject* pAttachedTo;
//   TMatrix4 tmObject;
//   TMatrix4 tmObject;
//   TMatrix4 tmRot;
//   TMatrix4 tmCharacter;
//   TMatrix4 tmRot;
//   TMatrix4 tmAttachment;
//   TMatrix4 tmRot;

























































































































// }

void IFXGroup::SetAbsPosition(const TVector& pos)
{

	UpdatePosition(pos);
}

void IFXGroup::SetAbsPosition(const TMatrix4& pos)
{

	UpdatePosition(pos);
}


bool IFXGroup::SetGroupTemplate(TFXGroupTemplate* pGroup) // NONMATCHING: BindMappersToParents inlines into this call
{
	m_paGroup = pGroup;
	if (!m_paGroup) return false;


	m_paGroup->BindMappersToParents();


	return CacheTemplatesAndInstantiateInstances();
}

// UNWRITTEN: unsigned char IFXGroup::CacheTemplatesAndInstantiateInstances()
// {
//   TFXTemplate* pTemplate;
//   int ii;
//   TFXInstance* pInst;














































// }













































































































































// UNWRITTEN: void IFXGroup::RenderConstraints(EParticleRenderConstraint aConstraint)
// {



























// }


void IFXGroup::EnableGlow(bool bGlow)
{
	if (bGlow)
	{
		RenderConstraints(PARTICLE_RENDER_GLOW);
	}
	else
	{
		RenderConstraints(PARTICLE_RENDER_DEFAULT);
	}
}

void IFXGroup::EnableOverlay(bool bOverlay)
{
	if (bOverlay)
	{
		RenderConstraints(PARTICLE_RENDER_OVERLAY);
	}
	else
	{
		RenderConstraints(PARTICLE_RENDER_DEFAULT);
	}
}



























































void IFXGroup::Attach_Bone(int nObjectID, short nBoneIndex, bool bBoneOrientation)
{
	m_nObjectID = nObjectID;
	m_aAttachmentType = PARTICLE_ATTACH_BONE;

	m_nBoneIndex = nBoneIndex;
	m_bBoneOrientation = bBoneOrientation;
}






















// UNWRITTEN: void IFXGroup::Attach_Attachment(int nObjectID, const TIDString& strAttachmentName)
// {













// }
































































































bool IFXGroup::Update_DynamicInstance(TFXInstance* pInstance, TFXEventMapper* pMapper) // NONMATCHING: attachment switch uses branches instead of the seven-entry table, needs TFXMeshInstance.h for the mesh cast
{
	if (!pInstance)
	{

		return false;
	}
	if (!pMapper)
	{

		return false;
	}


	pInstance->Init(pMapper->m_pTemplate);
	pInstance->SetScale(pMapper->m_fScale * m_fGroupScale);
	pInstance->SetOffset(pMapper->m_bHasOffset ? &pMapper->m_tmOffset : 0);
	pInstance->SetParent(this);


	if (pMapper->m_aTemplateType == FX_PARTICLE)
	{
		TFXParticleInstance* pParticleInstance = static_cast<TFXParticleInstance*>(pInstance);


		switch (m_aAttachmentType)
		{
		case PARTICLE_ATTACH_WORLD:
		{

			if (pMapper->m_nParentIndex != -1)
			{
				pParticleInstance->SetMesh((TFXMeshInstance*)m_dInstanceArray[pMapper->m_nParentIndex]);
				m_nObjectID = GetID();
			}
			break;
		}
		case PARTICLE_ATTACH_MESH:
		{
			IObject* pAttachedTo = TGO::GetObject(m_nObjectID);
			if (pAttachedTo)
			{
				TGMMesh* pMesh = pAttachedTo->Mesh();
				if (pMesh)
					pParticleInstance->SetMesh(pMesh);
			}
			break;
		}
		}
	}









	return true;
}


















void IFXGroup::SetOffset(const TMatrix4& tmOffset)
{
	m_tmRotation = tmOffset;
	m_vOffsetPos = tmOffset.rl;
	m_tmRotation.rl.Zero();
}
