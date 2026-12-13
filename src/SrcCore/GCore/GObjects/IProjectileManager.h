#ifndef IPROJECTILEMANAGER_H
#define IPROJECTILEMANAGER_H
#include "projectilemacro.h"
#include "StdMathVector.h"
#include "StdMathMatrix.h"
#include "EGlobalTextureProperties.h"

class TReactionTable;
class TGMAttachment;

// Where a projectile starts or ends: an offset from an object, optionally
// attached to a bone, or a direction to fire along.
class TProjectileInfo
{
public:
	TProjectileInfo();
	TVector offset; // +0x0
	float pan; // +0x10
	float tilt; // +0x14
	TIDString boneName; // +0x18
	unsigned char bAngledShot; // +0x1c
	TVector vDirection; // +0x20
	TGMAttachment* m_pAttach; // +0x30
	unsigned char bUseDirection; // +0x34
	unsigned char m_bWorldDirection; // +0x35
	unsigned int m_specialFlags; // +0x38
};
class TEventParams_ProjImpact
{
public:
	TEventParams_ProjImpact() : impactMaterialType((TTextureMaterialType)-1) { } // MATERIAL_IGNORE: EGlobalTextureProperties.h still declares the enum empty
	unsigned int typeId; // +0x0
	TTextureMaterialType impactMaterialType; // +0x4
	TVector impactLocation; // +0x10
	TVector impactNormal; // +0x20
};

class TProjectileManager
{
public:
	TArray<TProjectile*> m_dpProjectiles; // +0x0
	TArray<TProjectileTemplate*> m_dpTemplates; // +0xc
	TArray<TMeshPrecache> m_daMeshPrecache; // +0x18
	TArray<TProjectileMaterialImpactFXMap> m_dWhiz; // +0x24
	TArray<TProjectileWhiz> m_dMaterialImpactFXMap; // +0x30
	TArray<char*> m_dpszTemplates; // +0x3c
	TReactionTable* m_pReactionTable; // +0x48
	TProjectileTemplate* m_CollidingProjectileTemplate; // +0x4c
	IObject* m_CollidingObject; // +0x50

	virtual void LoadTemplates(); // +0x8
	virtual ~TProjectileManager(); // +0xc
	virtual void LoadProjectileXML(); // +0x10
	virtual void AddTemplate(unsigned int ulTemplate, TProjectileTemplate* pData); // +0x14
	virtual void AddProjectile(TProjectile* pProjectile); // +0x18
	virtual unsigned int GetTemplateId(TString& strName); // +0x1c
	virtual void Tick(float rElapsed); // +0x20
	virtual unsigned char Init(); // +0x24
	virtual void Render(); // +0x28
	virtual void Render_Debug(); // +0x2c
	virtual void PreCacheAll(); // +0x30
	virtual unsigned char PreCache(unsigned int ulTemplate); // +0x34
	virtual IObject* Spawn(unsigned int ulTemplate, IObject* pobjOrigin, const TProjectileInfo& origin, IObject* pobjTarget, const TProjectileInfo& target, int lFXType, IObject* pobjOwner, IProjectileFX* pExplosion); // +0x38
	virtual IObject* Spawn(TProjectileTemplate* pTemplate, IObject* pobjOrigin, const TProjectileInfo& origin, IObject* pobjTarget, const TProjectileInfo& target, int lFXType, IObject* pobjOwner, IProjectileFX* pExplosion); // +0x3c
	virtual void AddPrecachedMesh(TMeshPrecache& aMeshPrecache); // +0x40
	virtual void Event_Impact(const TEventParams_ProjImpact& params); // +0x44

	unsigned char m_precache; // +0x58

	static TProjectileManager* s_pInstance;
	static void Term();
	static void Set(TProjectileManager* pInstance);
	static void GetAxis(TVector* pvAxis, const TMatrix4& mOrigin, IObject* pobjTarget, const TProjectileInfo& target);
	static void GetOrigin(TMatrix4* pmOrigin, IObject* pobjOrigin, const TProjectileInfo& origin);
	static void GetPosFromBone(TVector* pvPos, IObject* pObject, const TIDString& strBone);

	TProjectileManager();
};

inline TProjectileInfo::TProjectileInfo()
{
	offset.Set(0.0f, 0.0f, 0.0f);
	pan = 0.0f;
	tilt = 0.0f;
	bAngledShot = false;
	vDirection.Set(0.0f, 0.0f, 1.0f);
	m_pAttach = 0;
	bUseDirection = false;
	m_bWorldDirection = false;
	m_specialFlags = 0;
}

#endif
