#ifndef ISTREAMEDCINEMATICMANAGER_H
#define ISTREAMEDCINEMATICMANAGER_H
#include "IEntity.h"
#include "StdDynArray.h"

// The members up to m_autoLoadUnfoundObjects, the virtuals to slot 139 and three calls are declared;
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
	virtual void StopStreamedCinematic(bool allowLoop, bool);
	virtual void SetCameraTransformOffset(const TMatrix4& offset);
	virtual int GetStreamedCinematicLength();
	virtual bool Played();
	virtual void RenderAllObjects(TObjectLightingState* pLightState, const TGRenderParams& params); // slot 139
	void HideAll(bool hide);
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
	unsigned char unk23e[0x240 - 0x23e]; // padding
	int m_iTick; // +0x240
	float m_iTime; // +0x244
	unsigned char unk248[0x524 - 0x248]; // m_fracTick (+0x248) through m_pEventManager (+0x520)
	bool m_isPlaying; // +0x524
	unsigned char unk525[0x540 - 0x525]; // padding, then m_assetData (+0x528) through m_cameraControlledCine (+0x53c)
};

#endif
