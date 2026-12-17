#ifndef PROJECTILEMACRO_H
#define PROJECTILEMACRO_H

#include "StdString.h"
#include "StdDynArray.h"
#include "StdIDString.h"
#include "TXMLPropertyFormatter.h"

class TSound;
class TMeshModelInterface;
class IObject;
class TProjectileInfo;
class IProjectileFX;

// Impact effect and whiz-sound tables are indexed by TTextureMaterialType.
enum { PROJECTILE_MATERIAL_TYPES = 25 };

class TProjectileMaterialImpactFX
{
public:
	TSound* m_pSoundImpact; // +0x0
	TSound* m_pSoundRicochet; // +0x4
	TIDString m_idsFX; // +0x8
};

class TProjectileMaterialImpactFXMap
{
public:
	TProjectileMaterialImpactFX m_material[PROJECTILE_MATERIAL_TYPES]; // +0x0
};

class TProjectileWhiz
{
public:
	TSound* m_pSoundWhiz1; // +0x0
	TSound* m_pSoundWhiz2; // +0x4
	TSound* m_pSoundWhiz3; // +0x8
};

class TMeshPrecache
{
public:
	void* resource; // +0x0
	TMeshModelInterface* pInterface; // +0x4
	TMeshPrecache(void* pResource, TMeshModelInterface* pInterfaceValue) : resource(pResource), pInterface(pInterfaceValue) {}
};

// One impact-effect name set, serialized as XML attributes.
class TProjectileMaterialImpactFXTemplate
{
public:
	TString m_materialName; // +0x0
	TString m_strSoundImpact; // +0x4
	TString m_strSoundRicochet; // +0x8
	TString m_strFX; // +0xc


























	virtual void XML_Serialize(TXMLPropertyFormatter& formatter)
	{
		formatter.XML_Attr("MaterialName", m_materialName);
		formatter.XML_Attr("SoundImpact", m_strSoundImpact);
		formatter.XML_Attr("SoundRicochet", m_strSoundRicochet);
		formatter.XML_Attr("VisualFX", m_strFX);
	}
};

class TProjectileTemplate
{
public:
	unsigned int m_TypeId; // +0x0
	TString m_strName; // +0x4
	TString m_strSoundWhiz1; // +0x8
	TString m_strSoundWhiz2; // +0xc
	TString m_strSoundWhiz3; // +0x10
	TArray<TProjectileMaterialImpactFXTemplate> m_dMaterialImpactFX; // +0x14

	// One entry per texture material; an entry is empty until it is found in
	// the XML template.













	TProjectileTemplate()
	{
		m_dMaterialImpactFX.SetLength(PROJECTILE_MATERIAL_TYPES, TProjectileMaterialImpactFXTemplate());
	}

	// UNWRITTEN: TProjectileTemplate::XML_Serialize -- needs XML_ElementList in TXMLPropertyFormatter.h
	//
	//
	//
	//
	//
	//
	//
	//
	//

	virtual unsigned char PreCache() { return 1; } // +0xc

	virtual IObject* Spawn(IObject* pobjOrigin, const TProjectileInfo& origin, IObject* pobjTarget, const TProjectileInfo& target, int lFXType, IObject* pobjOwner, IProjectileFX* pExplosion) = 0; // +0x10
};

class TProjectile
{
public:
	bool m_fDeleteMe; // +0x0

	TProjectile() : m_fDeleteMe(false) { }

	// Each projectile ticks, renders and draws its debug overlay through these
	// virtuals; m_fDeleteMe precedes them, so the vtable pointer sits at +0x4.
	virtual ~TProjectile()
	{
	}
	virtual unsigned char Tick(float rElapsed) = 0;

	virtual void Render() { }
	virtual void Render_Debug() { }
};

#endif
