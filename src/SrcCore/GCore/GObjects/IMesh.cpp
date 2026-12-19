// Line table: IMesh.h, InstanceManager.h
#include "IMesh.h"
#include "InstanceManager.h"
#include "IObject.h"
#include "StdFileName.h"
#include "stdMemory.h"
#include "GO.h"
#include "GMMesh.h"
#include "MeshProperties.h"
#include "TGCoreInterface.h"
#include "IStreamedCinematicManager.h"
#include "EGInterface.h"
#include "EngineMain.h"
#include "ObjectLightingState.h"





























IMPLEMENT_INSTANCE(IMesh, "IEntity")




















// UNWRITTEN: unsigned char L_ModifyTextureNameOverride(const TString& filePath, TString& textureName, const char*)
// {
//   TString fullPath;









// }

// UNWRITTEN: unsigned char L_ModifyTextureName(const TString& filePath, TString& textureName, const char*)
// {
//   TString fullPath;







// }

























































// UNWRITTEN: IMesh::IMesh()
// {

































































































// }


// UNWRITTEN: IMesh::~IMesh()
// {




// }




TGMMesh* IMesh::Mesh() { return (TGMMesh*)m_pMesh; } // cast for the missing TGMAnimMesh definition

TVector IMesh::GetMagnetPosition()
{
	TVector pos(0.0f, 0.0f, 0.0f);


















	return pos;
}




















unsigned char IMesh::IsMeshNamed(const char* pName)
{

	return !StrICmp(mesh.m_file.GetFile(REMOVE_EXT), pName);


}




























IMagnet* IMesh::GetMagnet_CanCreateMagnet() { return 0; }












void IMesh::Event_Delete()
{



	UnloadMeshFX();

	IObject::Event_Delete();
}

void IMesh::Object_Remove()
{
	if (IStandard->base.pIF->pStaticParams->dumpData && m_pMesh)
	{
		if (!m_fPlayingCinematic)
		{
			delete m_pMesh;
		}
		else
			IStreamedCinematicManager::s_dpMeshesToDelete.Add((int)m_pMesh);

		m_pMesh = 0;
	}

	IObject::Object_Remove();
}

// UNWRITTEN: void IMesh::InitProperties()
// {














// }




float IMesh::GetInitialHealth() { return m_health.max; }

void IMesh::GetMeshBound(TArray<const TMeshBoundInfo::TBound*>& dBound)
{
	if (m_pMesh)
	{
		TArray<const TMeshBoundInfo::TBound*>& meshBounds = m_pMesh->m_meshBounds;
		for (int i = 0; i < meshBounds.Length(); i++)
			dBound.Add(meshBounds[i]);
	}
}
// UNWRITTEN: void IMesh::InitBounds()
// {
//   TArray dBound;
//   unsigned int physicsFlags;








// }

// UNWRITTEN: void IMesh::GetCapsulesExtents(TBoundBox& box, TArray<TVector>& vects)
// {
//   TGMMesh* pMesh;
//   TMatrix4 m;
//   TArray& meshBounds;
//   int i;
//   TBound* pBound;
//   TCapsule* pCap;












// }

// UNWRITTEN: /* static */ void IMesh::InitBounds(IObject* pObject, TGMMesh* pMesh, TArray<const TMeshBoundInfo::TBound*>* pCustomBound, unsigned int physicsFlags, unsigned int testAgainstFlags, unsigned int collisionMode, bool bAlwaysAllowResize)
// {
//   TArray* pdBounds;
//   TArray dBound;
//   TArray& meshBounds;
//   int i;
//   int i;
//   TBound* pBound;
//   TSphere* pSphere;
//   TCollisionParams_Sphere params;
//   TCylinder* pCylinder;
//   TCollisionParams_Cylinder params;
//   TVector src[8];
//   TVector dst[8];
//   TCollisionParams_OBB obb;
//   int i;
//   TCapsule* pCapsule;
//   TCollisionParams_Capsules params;


















































































// }

// UNWRITTEN: void IMesh::LoadBreakProperties()
// {








































































































// }





























void IMesh::LoadMeshFX() { }

// UNWRITTEN: void IMesh::UnloadMeshFX()
// {
//   int i;








// }

// UNWRITTEN: void IMesh::UpdateMeshFX(const TMatrix4&)
// {
//   int i;




// }

// UNWRITTEN: void IMesh::SetTextureSuffix()
// {














// }

// UNWRITTEN: unsigned char IMesh::LoadMesh()
// {
//   unsigned char status;
//   TString msg;





















































// }



void IMesh::PostLoadMesh() { }

// UNWRITTEN: unsigned char IMesh::GetBoneWorldMatrixByName(const TIDString& boneName, TMatrix4& m)
// {
//   short n;





// }

// UNWRITTEN: unsigned char IMesh::GetBoneWorldMatrixByIndex(short index, TMatrix4& m)
// {
//   int nBones;

















// }


// UNWRITTEN: void IMesh::GetAsTarget(TGTargetProspect& aProspect, const IObject* pTriggerer, const TGTargeterTransform& aTransform) const
// {







// }































// UNWRITTEN: unsigned char IMesh::Init()
// {
//   int i;
//   int count;
//   int i;
//   signed char PartIndex;
//   TIDString MeshIDString;



































// }

















































// UNWRITTEN: void IMesh::Prop_Serialize()
// {
//   TArray dTypes;





















































// }



































































































// UNWRITTEN: unsigned char IMesh::Render_Init(TRenderGameData* pData)
// {















// }

// UNWRITTEN: void IMesh::Render(const TGRenderParams& params)
// {
//   float targetAlpha;
//   TMatrix4& CameraWorld;
//   TMatrix4& MeshWorld;
//   TMatrix4 WorldMatrix;
//   TMatrix4 m;






































































































// }













































// UNWRITTEN: void IMesh::RenderMesh(TGMMesh* pMesh, const TMatrix4& World, const TGRenderParams& params)
// {
//   TRGBA ambient;






















// }





// UNWRITTEN: void IMesh::RenderMesh(TGMAnimMesh* pMesh, const TMatrix4& World, const TGRenderParams& params)
// {
//   TRGBA ambient;































// }

// TGenericObjectLightingState -- A plain mesh's lighting: gathered again as the mesh moves. Only its vtable
// and implicit destructor name it; the destructor is emitted here.
class TGenericObjectLightingState : public TDynamicObjectLightingState
{ public: TGenericObjectLightingState(IObject* pObject) : TDynamicObjectLightingState(pObject) {} };
void IMesh::LightState_Init()
{
	pLightingState = new TGenericObjectLightingState(this);
}













// UNWRITTEN: void IMesh::Event_TakeDamage(TEventParams_TakeDamage& params)
// {






























// }

void IMesh::Event_Die(TEventParams_Die& params)
{






























	if (m_bAllowBreak)
	{
		m_breakController.Break(*params.m_pDamage);
	}

	if (!m_keepCollisionAfterDeath)
		TGO::Collision_EnableAll(this, false);


	HandleExplosion();
	IObject::Event_Die(params);

	TGCoreInterface::GetGCoreInterface()->Event_MeshDestroyed(this);
}

void IMesh::HandleExplosion()
{
	if (m_eExplosion != (unsigned int)-1)
		SpawnExplosion(m_eExplosion);
}

bool IMesh::Cine_IsEventTypeSupported(int nType)
{
	return IObject::Cine_IsEventTypeSupported(nType) || nType == 0x3ef;
}
// UNWRITTEN: void IMesh::SpawnExplosion(unsigned int eExplosion)
// {





// }

unsigned char IMesh::Breakable() // NONMATCHING: retail builds the short-circuit result through s0/s1 branches; this spelling materialises the bool conversions with sltu (same 144 bytes, lines ok)
{
	bool breakable = m_aBreakController.CanBreak() || (m_breakController.m_pData != 0 && m_breakController.m_pData->Breakable() != 0); return breakable && m_bAllowBreak;
}

// UNWRITTEN: void IMesh::Trigger()
// {
//   TGDamage aGDamage;
//   TGDamage damage;



























// }








// UNWRITTEN: void IMesh::Mtx_SetWorld(const TMatrix4& input)
// {







// }

// UNWRITTEN: unsigned char IMesh::ModifiesPath(const unsigned char& flags, const TVector& v1, const TVector& v2)
// {
//   TCollision coll;
//   TVector& p;
//   TCollision ground1;
//   TCollision ground2;













































// }

float IMesh::GetGridPathRadius()
{
	TCollisionParams_Cylinder* pCylinder = rtti_cast<TCollisionParams_Cylinder>(TGO::Collision_Get(this, 0));
	return pCylinder ? pCylinder->m_radius : 0.0f;
}

TTextureMaterialType IMesh::GetTextureMaterialType(int)
{
	if (m_pMesh && m_pMesh->m_pProperties)
	{
		switch (m_pMesh->m_pProperties->m_soundMaterial)
		{
		case 1: return MATERIAL_WOOD;
		case 2: return MATERIAL_METALSOLID;
		case 3: return MATERIAL_CONCRETE;
		}
	}

	return MATERIAL_DEFAULT;
}

// UNWRITTEN: void IMesh::MirroredRender(const TMatrix4& reflectMtx, const TGRenderParams& params)
// {
//   TMatrix4 save;
//   TMatrix4* saveOverride;












// }
