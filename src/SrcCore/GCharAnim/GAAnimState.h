#ifndef GAANIMSTATE_H
#define GAANIMSTATE_H

class TCharAnimStateTree;
class TCAnimTime;
class TMatrix4;

// TGAAnimState -- A mesh's bone-animation state: the tree of playing animations over the model's bones.
class TGAAnimState
{
public:
	TGAAnimState();
	~TGAAnimState();
	void Init(short anim, int dstTick);
	void SetModel(void* model);
	void SetTickRate(float tps, float tickTime);
	void PriTransition(short anim, int dstTick, float tweenTicks, float tweenWeight);
	void PriTweenTo(const TCAnimTime& dstTime, float tweenTicks, unsigned int mode);
	void Interp(float tickFrac);
	bool AttachedGet(int anim, TMatrix4& attachOut, bool bConsiderLayeredAnims);

	TCharAnimStateTree* m_anims; // +0x0
	void* m_model; // +0x4
	int m_nBones; // +0x8
	float m_secondsPerTick; // +0xc
	float m_ticksPerSecond; // +0x10
};

#endif // GAANIMSTATE_H
