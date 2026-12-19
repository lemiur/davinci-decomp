#ifndef CHARANIMSTATE_H
#define CHARANIMSTATE_H
#include "GAAnimState.h"
#include "CharAnimStateTree.h"

// TCharAnimState -- A character's animation state: the primary animation and up to five secondary ones,
// each playing on the bones it owns.
class TCharAnimState : public TGAAnimState
{
public:
	TCharAnimStateTree* m_anims; // +0x14 one tree per slot; slot 0 is the primary animation
	unsigned char m_slotTimeEmulatesBaseanimTime[6]; // +0x18 0 own time, 1 the primary's, 2 the primary's reversed
	unsigned char* m_boneOwners; // +0x20 the slot that owns each bone
	bool m_isSaved; // +0x24
	TCharAnimStateTree* m_saveAnims; // +0x28
	unsigned char* m_saveBoneOwners; // +0x2c

	TCharAnimState();
	~TCharAnimState();
	void SetModel(void* model);
	void Init(short anim, int dstTick);
	void Interp(float tickFrac);
	void PriTransition(short anim, int dstTick, float tweenTicks, float tweenWeight);
	void PriTweenTo(const TCAnimTime& dstTime, float tweenTicks, unsigned int mode);
	void MovGetDelta(float tickFraction, TCharTMUpdate& charUpdate, bool& bUpdateRenderLag, bool bAddTweenVelocity);
	bool SaveState(short anim, int tickInit);
	void RestoreState();
	void SecPlay(short anim, const char* pszName, const TCBoneAnimTarget& targetBones, bool bLoop, float speed, int tweenInTicks, int tweenOutTicks, int startTick, int priority, unsigned char slot);
	void UpdateBones(unsigned char slot, const TCBoneAnimTarget& target);
	void SecTweenTo(unsigned char slot, const TCAnimTime& dst, float tweenTicks);
	void SecUpdateAll();
	bool SecIsPlaying(unsigned char slot, bool bIgnoreTweeningOut, const char* pOptionalRequiredAnimMatch, int optionalFrameMatch, float optionalSpeedMatch);
	int SecGetTick(unsigned char slot);
	void SecStop(unsigned char slot, int tweenTicks);
	void StopAnim(unsigned char slot);
	int PriGetNumTicks();
};

#endif // CHARANIMSTATE_H
