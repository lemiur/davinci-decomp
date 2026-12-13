#ifndef TLOSPROJECTILE_H
#define TLOSPROJECTILE_H

#include "projectilemacro.h"
#include "StdMathVector.h"

class TCollision;
class TSurfaceMini;
class ICharacter;
class ICharacterCapsules;
class TScrSequence;

class TProjectileTemplateLOS : public TProjectileTemplate
{
public:
	class LOSGROUP1
	{
	public:
		unsigned int m_ulLifeTicks; // +0x0
		float m_rLength; // +0x4
		float m_rDamage; // +0x8
		float m_rRadius; // +0xc
		bool m_fHitCharacters; // +0x10
		bool m_fHitObjects; // +0x11
		bool m_fDeleteAfterHits; // +0x12
		unsigned int m_ulMaxHits; // +0x14
		int m_lEffectID; // +0x18
		int m_lPowerLevel; // +0x1c

		void XML_Serialize(TXMLPropertyFormatter& formatter);
	};

	class LOSGROUP2
	{
	public:
		TString m_strImpactMesh; // +0x0
		float m_rImpactDepth; // +0x4
		float m_rMeshLife; // +0x8
		float m_rTrailMaxSpacing; // +0xc
		int m_lTrailPsysIndex; // +0x10
		int templateId; // +0x14
		bool m_bHitNoHealthChars; // +0x18
		bool m_bHeadShots; // +0x19

		void XML_Serialize(TXMLPropertyFormatter& formatter);
	};

	virtual void XML_Serialize(TXMLPropertyFormatter& formatter); // +0x8
	virtual unsigned char PreCache(); // +0xc
	virtual IObject* Spawn(IObject* pobjOrigin, const TProjectileInfo& origin, IObject* pobjTarget, const TProjectileInfo& target, int lFXType, IObject* pobjOwner, IProjectileFX* pExplosion); // +0x10

	unsigned int m_ulLifeTicks; // +0x24
	float m_rLength; // +0x28
	float m_rDamage; // +0x2c
	float m_rRadius; // +0x30
	bool m_fHitCharacters; // +0x34
	bool m_fHitObjects; // +0x35
	bool m_fDeleteAfterHits; // +0x36
	unsigned int m_ulMaxHits; // +0x38
	int m_lEffectID; // +0x3c
	int m_lPowerLevel; // +0x40
	TString m_strImpactMesh; // +0x44
	TString m_texture; // +0x48
	void* m_TextureHandle; // +0x4c
	float m_rImpactDepth; // +0x50
	float m_rMeshLife; // +0x54
	float m_rTrailMaxSpacing; // +0x58
	int m_lTrailPsysIndex; // +0x5c
	int templateId; // +0x60
	bool m_bHitNoHealthChars; // +0x64
	bool m_bHeadShots; // +0x65

	TProjectileTemplateLOS();
};

class TProjectileLOS : public TProjectile
{
public:
	virtual ~TProjectileLOS(); // +0x8
	virtual unsigned char Tick(float rElapsed); // +0xc
	virtual void Render(); // +0x10
	virtual void Render_Debug(); // +0x14
	virtual unsigned char LineTrace(TCollision& coll, const TVector& p1, const TVector& p2, float radius, unsigned int physicsClass, IObject** pHitObject, TSurfaceMini* pOutput, TArray<IObject*>* pdpIgnore, int* pSubHandleIndex); // +0x18
	virtual void BroadcastAILineEvent(const TVector&, const TVector&); // +0x1c
	virtual void DoImpactMesh(ICharacter*, ICharacterCapsules*, const TVector&, int); // +0x20
	virtual void OnHitSomething(TVector& v1, TVector& v2, TCollision& coll, IObject* pObject, TSurfaceMini& surf, int lSubHandleIndex, TArray<IObject*>& dpIgnore, float); // +0x24
	virtual void SetData(const TProjectileTemplateLOS& data, IObject* pobjOrigin, const TProjectileInfo& origin, IObject* pobjTarget, const TProjectileInfo& target, int, IObject* pobjOwner); // +0x28

	TProjectileTemplateLOS m_data; // +0x8
	TVector m_vPos; // +0x70
	unsigned int m_ownerID; // +0x80
	unsigned int m_LifeTicks; // +0x84
	TVector m_vAxis; // +0x90
	TVector m_CollisionPoint; // +0xa0
	unsigned int m_eHitTypes; // +0xb0
	TScrSequence* m_pAttackerSequence; // +0xb4
	TString m_attackerLabel; // +0xb8

	inline TProjectileLOS();
};

#endif
