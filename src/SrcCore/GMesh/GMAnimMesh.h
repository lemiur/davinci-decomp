#ifndef GMANIMMESH_H
#define GMANIMMESH_H
// Included at the end of GMMesh.h, after TGMMesh.

class TGAAnimState;












// TGMAnimMesh -- A mesh that plays bone animations.
class TGMAnimMesh : public TGMMesh
{
public: PROPERTY_RTTI(TGMAnimMesh, TGMMesh)
	struct TAnimMeshList
	{
		TArray<TGMAnimMesh*> dMesh;
	};
	static THash<TAnimMeshList*>* g_hAssocAnim;
	static void Term();
	TGMAnimMesh();
	virtual ~TGMAnimMesh();
	virtual bool Unload();
	virtual bool Load(TGMMeshSpec& spec, bool);
	virtual void Rebind(const TArray<const char*>& dPackages, const TArray<const char*>& dAnimNamesIn);
	void RemoveHash();
	virtual bool GetAnimationName(TString& name, bool& isLooping) const;
	virtual TVector GetMeshOrigin();
	virtual void Update_Base(const TMatrix4& modelToWorld, float _elapsed, float scale);
	void BoneAnim_Stop();
	void BoneAnim_Bind(const TArray<const char*>& dPackages, const TArray<const char*>& dAnimNamesIn, float verticalOffset);
	bool BoneAnim_IsAnimating() const;
	void BoneAnim_Set(short anim, bool loop, float speed, short skipTicks, float fTweenTime);
	void BoneAnim_Set(const char* animName, bool loop, float speed, short skipTicks, float fTweenTime);

	TGAAnimState* m_pAnimState; // +0x100
	int m_baseAnimNameLength; // +0x104
	TArray<const void*> m_dAnim_Action; // +0x108 the bone-anim system fills it with the bound animations
	TArray<TString> m_dAnimName_Action; // +0x114 the destructor destroys each element as a TString
	unsigned char m_animBound; // +0x120
	unsigned char m_bAnimLoop; // +0x121
	unsigned char m_fAutoBindAnims; // +0x122
	float m_fAnimTime; // +0x124
	float m_fAnimSpeed; // +0x128
	int m_iAnimLen; // +0x12c
	short m_playingAnim; // +0x130
	float m_lastScale; // +0x134
	float m_stdTween; // +0x138
	float m_fullTween; // +0x13c
	unsigned char m_bSetTweenDestinations; // +0x140
	unsigned char m_bonesLocked; // +0x141
	unsigned char m_abortOnMissingAnims; // +0x142
	unsigned char m_inCinematicSuspendAnim; // +0x143
	void* m_playedAnim; // +0x144
	TString m_playedName; // +0x148
	bool m_playedLooping; // +0x14c
};

#endif // GMANIMMESH_H
