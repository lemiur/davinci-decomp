#ifndef TCINEMATICS_H
#define TCINEMATICS_H

#include "StdDynArray.h"
#include "TCine_EventsDef.h"
#include "AnimPreview.h"

class IObject;
class IInstance;
class TArchive;
class TCinematic;
class TKeyframe;
class TIDLinkHash;
class TSequenceUsageTracker;

// TCinematicList -- The cinematics an object owns.
class TCinematicList : public TArray<TCinematic*>
{
};

// TCinematics -- An object's cinematics, the one playing and the shared event data.
class TCinematics
{
public:
	TCinematics() { m_nCurrentCinematic = 0; m_bPositionLocked = false; m_bOrientationLocked = false; }
	~TCinematics();
	void Init(IObject* pObject);
	void InitInLevel();
	void SetInitialParentPosition(const TVector& vPosition);
	void GatherSequences(TSequenceUsageTracker* pSequences);
	int NewCinematic(const char* pszName);
	int NewCinematic(TKeyframe* pKeyframe);
	void SetCurrentCinematic(int nIndex);
	TCinematic* GetCurrentCinematic();
	bool IsCurrentCinematicValid() const { return IsCinematicValid(m_nCurrentCinematic); }
	bool IsCinematicValid(int nIndex) const;
	TCinematic* GetCinematic(int nIndex);
	int Find(const char* pszItem);
	TCinematicList& GetCinematicList();
	bool IsLocalIdentity() const;
	void Mtx_SetInitial(const TMatrix4& tmInitial) { m_aCineEventData.m_tmInitial = tmInitial; }
	const TMatrix4& Mtx_GetInitial() const;
	TMatrix4 Mtx_GetLocal(float fTime);
	TMatrix4 Mtx_GetKeyframeRelative(float fTime);
	TVector GetPivot();
	void EnableLooping(bool bEnable);
	bool IsLooping();
	bool IsTransformationApplicable();
	void SetTimeScale(float fTimeScale);
	float GetTimeScale() const;
	bool Elapse(float fTime);
	void PausedTick();
	bool SetTime(float fTime);
	float GetTime() const;
	bool IsDone();
	TAnimPreviewData& GetAnimPreviewData();
	void UpdateIDLinks(TIDLinkHash& aIDLinkHash);
	bool IsInstanceRef(IInstance* pInstance);
	void UpdateInstanceRef(IInstance* pInstanceOld, IInstance* pInstanceNew);
	void AccumulateInstanceRef(TArray<IInstance*>& aInstanceArray);
	void Serialize(TArchive& aArchive);
	bool SerializeSaveGame(TArchive& aArchive);

	float m_cinematicSpeed;
	bool m_bPositionLocked;
	bool m_bOrientationLocked;
	TCineEventData m_aCineEventData;
	int m_nCurrentCinematic;
	TCinematicList m_aCinematicList;
	TAnimPreviewData m_aAnimPreviewData;
};

#endif
