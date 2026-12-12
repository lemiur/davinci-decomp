// IFXHandleManager.cpp -- effect handles and FX name lookup.

#include "IFXHandleManager.h"
#include "StdSimple.h"
#include "EGInterface.h"
#include "StdGlobalIDStringTable.h"

TFXIDStringTable* IFXHandleManager::m_pIDTable;













































































































































inline TFXIDStringTable::TFXIDStringTable() : m_stringTableID(1)
{
	if (!IStandard->base.pIF->pStringTable)
		TStringTable::Init();

	m_stringTableID = IStandard->base.pIF->pStringTable->LoadNameTable("fx_strings", m_stringTableID);
	if (m_stringTableID < 0)
		IStandard->base.pAbort(*TString("Could not load FX string table, check your GameInfo\\strings directory for the fx_strings file."));
}











const char* TFXIDStringTable::GetGroupFilePath(const TIDString& fxID) const
{
	return IStandard->base.pIF->pStringTable->GetName(fxID, m_stringTableID);
}







TFXHandle::TFXHandle()
	: m_active(false), m_ghosted(false), m_persistent(false), m_ownerID(0), m_fxGroupID(0), m_pFXGroup(0), m_pVerificationNode(0)
{ m_state = 0;
}



// UNWRITTEN: TFXHandle::~TFXHandle()
// {

// }



// UNWRITTEN: unsigned char TFXHandle::Init(const TIDString& fxID, const char* groupFile, IObject* pOwner, bool persistent)
// {


































// }
















































































// UNWRITTEN: void TFXHandle::SetGhosted(bool ghosted)
// {









// }


// UNWRITTEN: void TFXHandle::ProcEvent(const TFXEvent& event)
// {



// }

// UNWRITTEN: void TFXHandle::SetPosition(const TVector& pos) { }

// UNWRITTEN: void TFXHandle::SetPosition(const TMatrix4& pos) { }

// UNWRITTEN: void TFXHandle::UpdatePosition(const TVector& pos) { }

// UNWRITTEN: void TFXHandle::UpdatePosition(const TMatrix4& pos) { }



// UNWRITTEN: unsigned char TFXHandle::IsEffectActive() const { }





IMPLEMENT_SINGLETON(IFXHandleManager, IEntity)
// UNWRITTEN: IFXHandleManager::IFXHandleManager()
// {








// }



// UNWRITTEN: IFXHandleManager::~IFXHandleManager()
// {

// }



// UNWRITTEN: unsigned char IFXHandleManager::Init()
// {








// }



// UNWRITTEN: void IFXHandleManager::Tick(const TGTickParams&)
// {
//   int i;
//   TFXHandle* fx;






















// }



TFXHandle* IFXHandleManager::SpawnTransientEffect(const TIDString& fxID) // NONMATCHING: GetStringTable remains out of line
{
	if (!fxID.m_CRC)
		return 0;
	return static_cast<IFXHandleManager*>(GetSingleton())->SpawnTransientEffectImpl(fxID, GetStringTable()->GetGroupFilePath(fxID));
}










TFXHandle* IFXHandleManager::SpawnHandle(const TIDString& fxID, IObject* pOwner) // NONMATCHING: GetStringTable remains out of line
{
	if (!fxID.m_CRC)
		return 0;
	return static_cast<IFXHandleManager*>(GetSingleton())->SpawnHandleImpl(fxID, GetStringTable()->GetGroupFilePath(fxID), pOwner);
}



TFXHandle* IFXHandleManager::SpawnHandle(IFXGroup* pGroup, IObject* pOwner)
{
	if (!pGroup)
		return 0;
	return static_cast<IFXHandleManager*>(GetSingleton())->SpawnHandleImpl(pGroup, pOwner);
}










void IFXHandleManager::ReleaseHandle(TFXHandle*& pFX, bool forceRelease)
{
	static_cast<IFXHandleManager*>(GetSingleton())->ReleaseHandleImpl(pFX, forceRelease);
}



void IFXHandleManager::ReleaseOwnedHandles(int ownerId)
{
	static_cast<IFXHandleManager*>(GetSingleton())->ReleaseOwnedHandlesImpl(ownerId);
}



TFXHandle* IFXHandleManager::GetHandle(unsigned int id)
{
	return static_cast<IFXHandleManager*>(GetSingleton())->m_activeFXTable.Find(id);





}



// UNWRITTEN: TFXHandle* IFXHandleManager::SpawnTransientEffectImpl(const TIDString& fxID, const char* groupName)
// {
//   TFXHandle* pHandle;















// }



// UNWRITTEN: TFXHandle* IFXHandleManager::SpawnHandleImpl(const TIDString& fxID, const char* groupName, IObject* pOwner)
// {
//   TFXHandle* pHandle;














// }



// UNWRITTEN: TFXHandle* IFXHandleManager::SpawnHandleImpl(IFXGroup* pGroup, IObject* pOwner)
// {
//   TFXHandle* pHandle;












// }



// UNWRITTEN: void IFXHandleManager::ReleaseHandleImpl(TFXHandle*& pFX, bool forceRelease)
// {















// }



void IFXHandleManager::ReleaseOwnedHandlesImpl(int ownerId)
{
	if (!ownerId)
		return;

	for (int i = m_activeFX.Length() - 1; i >= 0; --i)
	{
		TFXHandle* fx = m_activeFX[i];
		if (fx->m_ownerID == ownerId)
		{
			FreeHandle(fx);
			m_activeFX.Remove(i);
		}
	}
}



















// UNWRITTEN: void IFXHandleManager::FreeHandle(TFXHandle* pHandle)
// {







// }



// UNWRITTEN: /* static */ unsigned char IFXHandleManager::PreCacheEffect(const TIDString& fxID)
// {
//   unsigned char status;












// }












inline TFXIDStringTable* IFXHandleManager::GetStringTable()
{
	if (!m_pIDTable) m_pIDTable = new TFXIDStringTable;
	return m_pIDTable;
}



void IFXHandleManager::LoadStringTable()
{
	if (!m_pIDTable)
	{
		m_pIDTable = new TFXIDStringTable;
	}
}
