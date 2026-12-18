#ifndef ISTREAMEDCINEMATICMANAGER_H
#define ISTREAMEDCINEMATICMANAGER_H
#include "IEntity.h"
#include "StdDynArray.h"

// The members up to m_autoLoadUnfoundObjects and ReserveMeshInstance are declared; the rest of the
// layout is a span named by comment, and the virtuals and inline functions are not reconstructed yet.
class IStreamedCinematicManager : public IEntity
{
public:
	static TArray<int> s_dpMeshesToDelete;
	bool ReserveMeshInstance(const TIDString& meshName);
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
