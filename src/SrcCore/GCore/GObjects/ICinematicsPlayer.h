#ifndef ICINEMATICSPLAYER_H
#define ICINEMATICSPLAYER_H

#include "IEntity.h"
#include "AnimPreview.h"
#include "ICharacter.h"

class TSequenceUsageTracker;

struct ICinematicsPlayer : public IEntity
{
	ENTITY_RTTI(ICinematicsPlayer, IEntity)
	virtual TScriptDef* GetScriptDef();
	virtual unsigned int GetScriptSize();
	virtual const char* GetScriptName() const;

	ICinematicsPlayer();
	virtual ~ICinematicsPlayer();
	virtual bool Init();

	virtual bool Cine_IsEventTypeSupported(int nType);
	virtual CINESTATE Cine_Play(CINESTATE nNewState, bool bRelative);
	virtual void Tick(const TGTickParams& params);
	virtual void Cine_Tick(float fElapsed);

	virtual bool Cine_IsPlaying() { return m_pPlayer ? m_pPlayer->Cine_IsPlaying() : 0; }
	virtual void GatherSequences(TSequenceUsageTracker* pSequences);
	virtual void Prop_Serialize();

	virtual void Render(const TGRenderParams&) {}

	// The player's animation preview, for the editor.

	virtual TAnimPreview* GetAnimPreview() { return &m_animPreview; }

protected:
	ICharacter* m_pPlayer;
	TAnimPreview m_animPreview;
	bool m_applyAutoMinTween;
	bool m_saveMinTween;
};

#endif
