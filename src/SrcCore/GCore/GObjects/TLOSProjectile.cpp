#include "TLOSProjectile.h"
#include "IObject.h"
#include "GO.h"
#include "StdMathMatrix.h"
#include "ps2_vu0.h"
#include "IProjectileManager.h"
#include "StdCollide.h"
































TProjectileTemplateLOS::TProjectileTemplateLOS()
	: m_ulLifeTicks(1)
	, m_rLength(0.0f)
	, m_rDamage(0.0f)
	, m_rRadius(0.0f)
	, m_fHitCharacters(false)
	, m_fHitObjects(false)
	, m_fDeleteAfterHits(true)
	, m_ulMaxHits(1)
	, m_lEffectID(-1)
	, m_lPowerLevel(2)
	, m_TextureHandle(0)
	, m_rImpactDepth(0.0f)
	, m_rMeshLife(0.0f)
	, m_rTrailMaxSpacing(20.0f)
	, m_lTrailPsysIndex(-1)
	, m_bHitNoHealthChars(false)
	, m_bHeadShots(false)
{
}































// void TProjectileTemplateLOS::LOSGROUP1::XML_Serialize(TXMLPropertyFormatter& formatter) // NONMATCHING: needs XML_Attr<int> and XML_Attr<bool> in TXMLPropertyTextStream.h
// {









// }


// void TProjectileTemplateLOS::LOSGROUP2::XML_Serialize(TXMLPropertyFormatter& formatter) // NONMATCHING: needs XML_Attr<int> and XML_Attr<bool> in TXMLPropertyTextStream.h
// {








// }

// void TProjectileTemplateLOS::XML_Serialize(TXMLPropertyFormatter& formatter) // NONMATCHING: needs XML_Element in TXMLPropertyFormatter.h
// {
//   LOSGROUP1 group1;
//   LOSGROUP2 group2;























// }




























// unsigned char TProjectileTemplateLOS::PreCache() // NONMATCHING: needs TGMMesh::Precache in GMMesh.h
// {
//   unsigned char bReturn;
//   TMeshPrecache aMeshPrecache;
//   TFileName fn;


















// }

IObject* TProjectileTemplateLOS::Spawn(IObject* pobjOrigin, const TProjectileInfo& origin, IObject* pobjTarget, const TProjectileInfo& target, int lFXType, IObject* pobjOwner, IProjectileFX* pExplosion) // NONMATCHING: the TProjectileLOS constructor is not auto-inlined at this call site (ours 212 bytes, retail 280)
{

	TProjectileLOS* pProjectile = new TProjectileLOS;

	pProjectile->SetData(*this, pobjOrigin, origin, pobjTarget, target, lFXType, pobjOwner);
	TProjectileManager::s_pInstance->AddProjectile(pProjectile);

	return 0;
}
TProjectileLOS::TProjectileLOS()
	: m_vPos(0.0f, 0.0f, 0.0f)
	, m_ownerID(0)
	, m_LifeTicks(0)
	, m_vAxis(0.0f, 0.0f, 0.0f)
	, m_eHitTypes(0)
	, m_pAttackerSequence(0)

{
}

TProjectileLOS::~TProjectileLOS()
{
}

// void TProjectileLOS::SetData(const TProjectileTemplateLOS& data, IObject* pobjOrigin, const TProjectileInfo& origin, IObject* pobjTarget, const TProjectileInfo& target, int lFXType, IObject* pobjOwner) // NONMATCHING: needs the ICharacter attacker-sequence accessor (ICharacter+0x430) in ICharacter.h
// {
//   TMatrix4 mOrigin;
//   TVector vAxis;
//   ICharacter* pCharOwner;
































// }


// void TProjectileLOS::Render() // NONMATCHING: needs TPS2IMMRenderManager and TImmediate3DRenderer primitives in ps2_vu0.h
// {
//   TVector& Start;
//   TVector End;
//   TVector V2;
//   TVector V3;
//   int NumberOfVertices;
//   unsigned int RenderFlags;
//   TRGBA Color;







































// }


void TProjectileLOS::Render_Debug() // NONMATCHING: retail puts the whole body on line 316 and the epilogue on 318; the clamp also takes a different branch layout
{
	float radius = m_data.m_rRadius;
	if (radius < 2.0f)
		radius = 2.0f;
	TRGBA color(0.8f, 0.5f, 0.0f, 1.0f);
	TVector vEnd = m_vPos + m_vAxis * m_data.m_rLength;
	TGORender::PrimLine(m4Identity, m_vPos, vEnd, radius, color, false);
}














































void TProjectileLOS::DoImpactMesh(ICharacter* pChar, ICharacterCapsules* pCapsules, const TVector& vPos, int nIndex) { }

unsigned char TProjectileLOS::LineTrace(TCollision& coll, const TVector& p1, const TVector& p2, float radius, unsigned int physicsClass, IObject** pHitObject, TSurfaceMini* pOutput, TArray<IObject*>* pdpIgnore, int* pSubHandleIndex) // NONMATCHING: TCollision::TCollision() is declared out of line; retail inlines it from stdcollision.h
{
	TCollision coll2;
	IObject* pTestObject;

	if (radius == 0.0f)
	{
		return TGO::TestCollision_LineTrace(coll, p1, p2, radius, physicsClass, pHitObject, pOutput, pdpIgnore, pSubHandleIndex, true);
	}

	if (TGO::TestCollision_LineTrace(coll, p1, p2, radius, physicsClass, pHitObject, pOutput, pdpIgnore, pSubHandleIndex, true))
	{
		if (!*pHitObject)
		{
			pTestObject = 0;

			if (TGO::TestCollision_LineTrace(coll2, p1, p2, 0.0f, physicsClass, &pTestObject, 0, pdpIgnore, 0, false) && pTestObject)
				return TGO::TestCollision_LineTrace(coll, p1, p2, 0.0f, physicsClass, pHitObject, pOutput, pdpIgnore, pSubHandleIndex, true);
		}

		return 1;
	}

	return 0;

}



// void TProjectileLOS::OnHitSomething(TVector& v1, TVector& v2, TCollision& coll, IObject* pObject, TSurfaceMini& surf, int lSubHandleIndex, TArray<IObject*>& dpIgnore, float) // NONMATCHING: needs IBrushManager/IMovingBrush and ICharacterCapsules accessors
// {
//   ICharacter* pChar;
//   ICharacterCapsules* pCaps;
//   IBrushManager* pBrushManager;
//   IMovingBrush* pBrush;
//   IObject* pOwner;
//   TAttackCollision data;
//   ICharacter* pCharOwner;
//   TVector delta;
//   float range;
//   float chance;
//   TMatrix4 headBoneM;
//   TGDamage damage;
//   TTextureProperties* pTextureProperties;
//   TEventParams_ProjImpact params;












































































































































// }




void TProjectileLOS::BroadcastAILineEvent(const TVector& vStart, const TVector& vEnd) { }

// unsigned char TProjectileLOS::Tick(float rElapsed) // NONMATCHING: needs the ICharacter tick/RTTI path and the ICharacterCapsules helpers
// {
//   TCollision coll;
//   IObject* pObject;
//   TSurfaceMini surf;
//   TVector v1;
//   TVector v2;
//   TArray dpIgnore;
//   unsigned char fHit;
//   ICharacter* pChar;
//   IObject* pOwner;
//   int lSubHandleIndex;
//   unsigned char bCollision;












































































// }
