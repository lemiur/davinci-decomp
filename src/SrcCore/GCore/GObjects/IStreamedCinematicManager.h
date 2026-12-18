#ifndef ISTREAMEDCINEMATICMANAGER_H
#define ISTREAMEDCINEMATICMANAGER_H
#include "IEntity.h"
#include "StdDynArray.h"

// The members up to m_autoLoadUnfoundObjects, the virtuals to slot 134 and two mesh calls are declared;
// the rest of the layout is a span named by comment, and later virtuals and inline functions are not yet.
class IStreamedCinematicManager : public IEntity
{
public:
	static TArray<int> s_dpMeshesToDelete;
	bool ReserveMeshInstance(const TIDString& meshName);
	bool AssignMeshInstance(const TIDString& meshName, IObject* pInstance, bool endGhosted);
	virtual bool HasCinAnimData() const; // slot 129
	virtual void Pre_ElapseDirector();
	virtual void ClearStreamedCinematic();
	virtual bool LoadStreamedCinematic();
	virtual void InitStreamedCinematic();
	virtual bool PlayStreamedCinematic(); // slot 134
	TString m_strCinematicStream; // +0x1e0
	bool m_bMuteMusicBus;
	bool m_bMuteAmbianceBus;
	bool m_bMuteExplosionsBus;
	bool m_bMuteImpactsBus;
	bool m_bMuteAllOtherBusses;
	bool m_bMuteGameAudio;
	bool m_streamLevelDataWhilePlaying;
	bool m_skipStream;
	bool m_attemptToLoadUnspecifiedMeshes;
	bool m_bMoveCharactersDuringTick;
	bool m_autoStopCinematicAtEnd;
	bool m_useOptionalTransform; // +0x1ef
	TMatrix4 m_optionalTransform; // +0x1f0
	bool m_tickedByOtherObject; // +0x230
	TString m_xmlFilePath; // +0x234
	IStreamedCinematicManager* m_pStreamingCinToSkipIfSkipped; // +0x238
	bool m_abortedCinematicByPredecessor; // +0x23c
	bool m_autoLoadUnfoundObjects; // +0x23d
	unsigned char unk23e[0x540 - 0x23e]; // padding, then m_iTick (+0x240) through m_cameraControlledCine (+0x53c)
};

#endif
