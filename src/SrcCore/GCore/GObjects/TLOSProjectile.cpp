#include "TLOSProjectile.h"
#include "IObject.h"
#include "GO.h"
#include "StdMathMatrix.h"
#include "ps2_vu0.h"


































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































// UNWRITTEN: TProjectileTemplateLOS::LOSGROUP1::XML_Serialize -- needs XML_Attr<int> and XML_Attr<bool> in TXMLPropertyTextStream.h
// {









// }


// UNWRITTEN: TProjectileTemplateLOS::LOSGROUP2::XML_Serialize -- needs XML_Attr<int> and XML_Attr<bool> in TXMLPropertyTextStream.h
// {








// }

// UNWRITTEN: void TProjectileTemplateLOS::XML_Serialize(TXMLPropertyFormatter& formatter)
// {
//   LOSGROUP1 group1;
//   LOSGROUP2 group2;























// }




























// UNWRITTEN: unsigned char TProjectileTemplateLOS::PreCache()
// {
//   unsigned char bReturn;
//   TMeshPrecache aMeshPrecache;
//   TFileName fn;


















// }

// UNWRITTEN: IObject* TProjectileTemplateLOS::Spawn(IObject* pobjOrigin, const TProjectileInfo& origin, IObject* pobjTarget, const TProjectileInfo& target, int lFXType, IObject* pobjOwner, IProjectileFX*)
// {







// }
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

// UNWRITTEN: void TProjectileLOS::SetData(const TProjectileTemplateLOS& data, IObject* pobjOrigin, const TProjectileInfo& origin, IObject* pobjTarget, const TProjectileInfo& target, int, IObject* pobjOwner)
// {
//   TMatrix4 mOrigin;
//   TVector vAxis;
//   ICharacter* pCharOwner;
































// }


// UNWRITTEN: void TProjectileLOS::Render()
// {
//   TVector& Start;
//   TVector End;
//   TVector V2;
//   TVector V3;
//   int NumberOfVertices;
//   unsigned int RenderFlags;
//   TRGBA Color;







































// }


void TProjectileLOS::Render_Debug()
{
	float radius = m_data.m_rRadius; if (radius < 2.0f) radius = 2.0f; TGORender::PrimLine(m4Identity, m_vPos, m_vPos + m_vAxis * m_data.m_rLength, radius, TRGBA(0.8f, 0.5f, 0.0f, 1.0f), false);

}


















































void TProjectileLOS::DoImpactMesh(ICharacter* pChar, ICharacterCapsules* pCapsules, const TVector& vPos, int nIndex) { }

// UNWRITTEN: unsigned char TProjectileLOS::LineTrace(TCollision& coll, const TVector& p1, const TVector& p2, float radius, unsigned int physicsClass, IObject** pHitObject, TSurfaceMini* pOutput, TArray<IObject*>* pdpIgnore, int* pSubHandleIndex)
// {
//   TCollision coll2;
//   IObject* pTestObject;





















// }



// UNWRITTEN: void TProjectileLOS::OnHitSomething(TVector& v1, TVector& v2, TCollision& coll, IObject* pObject, TSurfaceMini& surf, int lSubHandleIndex, TArray<IObject*>& dpIgnore, float)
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

// UNWRITTEN: unsigned char TProjectileLOS::Tick(float rElapsed)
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
