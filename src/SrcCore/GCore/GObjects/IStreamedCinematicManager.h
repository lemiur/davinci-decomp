#ifndef ISTREAMEDCINEMATICMANAGER_H
#define ISTREAMEDCINEMATICMANAGER_H
#include "IEntity.h"
#include "StdDynArray.h"
#include "StdColor.h"
#include "IFXGroup.h"

class TCinEvent_AttachToBone;
class TCinEventManager;
class TCinMeshRenderLink;
class TCinematic2DItemManager;
class TFXHandle;
class TGMAnimMesh;
class TAnimKeyData;

// TStreamedCinematicObject -- One object a streamed cinematic animates: its mesh, the level object linked to it and its fx.
class TStreamedCinematicObject
{
public:
	ICharacter* m_pCharacter;
	IObject* m_pObject;
	TGMAnimMesh* m_pAnimMesh;
	short m_idxAnim;
	TAnimKeyData* m_pKeyData;
	TCinEvent_AttachToBone* m_boneAttach;
	void* m_hAnim;
	TArray<TFXHandle*> m_fxList;
	TColor m_savedColor;
	TIDString m_name;
	float m_savedScale;
	int m_headerIndex;
	bool m_startGhosted;
	bool m_startAnimGhosted;
	bool m_endGhosted;
	bool m_renderDisabled;
};























































// The members up to m_autoLoadUnfoundObjects, the virtuals to slot 143 and the calls the cinematic events make are declared;
// the rest of the layout is a span named by comment, and later virtuals and inline functions are not yet.
class IStreamedCinematicManager : public IEntity
{
public:
	ENTITY_RTTI(IStreamedCinematicManager, IEntity)
	static TArray<int> s_dpMeshesToDelete;
	bool ReserveMeshInstance(const TIDString& meshName);
	bool AssignMeshInstance(const TIDString& meshName, IObject* pInstance, bool endGhosted);
	bool LoadMesh(const TIDString& meshName, const char* pPath, const char* pSubMesh, const char* pTextureSuffix, const TString& dialogueId, bool bFromFile, const TArray<TCinMeshRenderLink>& renderLinks, bool startGhosted, bool startAnimGhosted, bool endGhosted, bool disableFromStreaming);
	void LoadFX(const TIDString& meshName, TFXHandle* pFX, const char* pRefID, const TVector& offset, const TVector& rotation, const TIDString& attachmentName);
	void TriggerFX(const TIDString& meshName, const char* pRefID, EParticleEventMsg event);
	void HideObject(const TIDString& meshName, bool hide);
	TStreamedCinematicObject* FindObject(const TIDString& meshName) const;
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
	virtual void ModifyElapsedTime(TGTickParams& params); // slot 140
	virtual void UpdateStreamCheck(float elapsed);
	virtual void OnStreamsBegin();
	virtual void OnStreamsStop(); // slot 143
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
	unsigned char unk248[0x3f8 - 0x248]; // m_fracTick (+0x248) through m_subtitleInstance (+0x344)
	TCinematic2DItemManager* m_p2DItemManager; // +0x3f8
	unsigned char unk3fc[0x520 - 0x3fc]; // m_dUnfoundObjects (+0x3fc) onward
	TCinEventManager* m_pEventManager; // +0x520
	bool m_isPlaying; // +0x524
	unsigned char unk525[0x540 - 0x525]; // padding, then m_assetData (+0x528) through m_cameraControlledCine (+0x53c)
};

#endif
