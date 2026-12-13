#ifndef IMESH_H
#define IMESH_H
#include "IEntity.h"
#include "BreakProperties.h"
#include "GMMeshSpec.h"
#include "StdGlobalMeshProperties.h"
#include "StdMathMatrix.h"
#include "StdMathBound.h"
#include "StdString.h"
#include "StdDynArray.h"
#include "StdColor.h"
#include "EGlobalTextureProperties.h"
class TShadowInfo;
class TGMMesh;
class IMagnet;
class TGMAnimMesh;
class TGRenderParams;
class TGTargetProspect;
class TGTargeterTransform;
class TRenderGameData;
class TScriptDef;
class TEventParams_TakeDamage;
class TEventParams_Die;

//
#include "TBreakController.h"
// break properties.
//
// The inherited vtable slots are not redeclared; the class's own new virtuals
// are LoadMesh through SetTextureSuffix (slots 129-164), declared in that
// order.  Overrides (Trigger, Render, Mesh_Get, the event handlers) keep their
// inherited slots wherever they are declared.
//
// Recorded rows in this header: 72 for the RTTI and script-method group, then
// the small virtual bodies at 171, 189, 202, 212, 224, 232, 237, 239, 248,
// 250, 251, 267, 289 and 305-308.
//
// Layout (base IEntity at +0, 0x1e0 bytes):
//   +0x1e0  m_aBreakController, m_breakController
//   +0x26c  mesh (TGMMeshSpec)
//   +0x2cc  m_pMesh, texture variation, collision and render flags
//   +0x31c  the mesh-part, material and FX arrays
//   +0x36c  m_debugCounter
//
// The TArray members keep the debug info's element-type omission until code
// that indexes them settles each type; every TArray is 12 bytes, so the layout
// holds.  The data members are split around the virtual declarations; the
// base's vtable pointer at +0 is already in place, so member offsets depend
// only on the order of the members among themselves.

class IMesh : public IEntity
{
public:
	TBreakController m_aBreakController; // +0x1e0
	ChunkSystem::TBreakController m_breakController; // +0x1f4
	TGMMeshSpec mesh; // +0x26c
	TGMAnimMesh* m_pMesh; // +0x2cc
	unsigned int m_textureVariationIndex; // +0x2d0
	TString m_textureVariationOverride; // +0x2d4
	unsigned int m_globalCollisionIgnore; // +0x2d8
	unsigned char m_hasBeenRendered; // +0x2dc
	unsigned char m_IsCameraFacing; // +0x2dd
	unsigned char m_updateBaseWhenPositioned; // +0x2de
	unsigned char m_bApplyOnlyAmbientLighting; // +0x2df
	unsigned char m_bAllowBreak; // +0x2e0
	unsigned char m_enableShadows; // +0x2e1
	TShadowInfo* m_pShadowInfo; // +0x2e4
	unsigned char m_defaultAddBlendMode; // +0x2e8
	unsigned char m_dontChangeSortGroup; // +0x2e9
	TMatrix4* m_pOverrideRenderMatrix; // +0x2ec

	INSTANCE_RTTI(IMesh, IEntity)
	virtual TScriptDef* GetScriptDef(); // +0x40
	virtual unsigned int GetScriptSize(); // +0x44
	virtual const char* GetScriptName() const; // +0x48
	virtual ~IMesh(); // +0x50
	virtual bool Init(); // +0x54
	virtual void Prop_Serialize(); // +0x2c
	virtual void Trigger(); // +0x94
	virtual bool Cine_IsEventTypeSupported(int nType); // +0xc0
	virtual void MirroredRender(const TMatrix4& reflectMtx, const TGRenderParams& params); // +0xf0
	virtual void Render(const TGRenderParams& params); // +0xf4
	virtual TGMMesh* Mesh(); // +0x108
	virtual void GetAsTarget(TGTargetProspect& aProspect, const IObject* pTriggerer, const TGTargeterTransform& aTransform) const; // +0x120
	virtual TTextureMaterialType GetTextureMaterialType(int); // +0x148
	virtual void Event_TakeDamage(TEventParams_TakeDamage& params); // +0x150
	virtual void Event_Die(TEventParams_Die& params); // +0x158
	virtual void Event_Delete(); // +0x190
	virtual void Mtx_SetWorld(const TMatrix4& input); // +0x1a4
	virtual void Object_Remove(); // +0x1b4
	virtual bool Render_Init(TRenderGameData* pData); // +0x1c4
	virtual bool ModifiesPath(const unsigned char& flags, const TVector& v1, const TVector& v2); // +0x1fc
	virtual unsigned char LoadMesh(); // +0x20c
	virtual unsigned char GetBoneWorldMatrixByName(const TIDString& boneName, TMatrix4& m); // +0x210
	virtual unsigned char GetBoneWorldMatrixByIndex(short index, TMatrix4& m); // +0x214
	unsigned char m_shadowLightmaps; // +0x2f0
	unsigned char m_forceRenderInGlobalSector; // +0x2f1
	unsigned char m_bIgnoreDistanceFade; // +0x2f2
	unsigned char m_bHasCollision; // +0x2f3
	unsigned char m_requireGIN; // +0x2f4
	unsigned char m_alphaFadeWhenCharIsNear; // +0x2f5
	unsigned char m_disableFog; // +0x2f6
	unsigned char m_updateBaseInRender; // +0x2f7
	unsigned char m_bAllowMeshShadowing; // +0x2f8
	int m_idBorrowLighting; // +0x2fc
	unsigned int m_customShader; // +0x300
	unsigned char m_bUseMeshPropertiesFile; // +0x304
	unsigned char m_bCanBorrowLighting; // +0x305
	unsigned char m_perVertexAlpha; // +0x306
	unsigned char m_shadowReceiver; // +0x307
	unsigned char m_bAlwaysRenderInAlphaGroup; // +0x308
	unsigned char m_bOpaqueGroupEvenIfAlphaChannel; // +0x309
	float m_thisFrameAlpha; // +0x30c
	float m_defaultMeshAlpha; // +0x310
	unsigned char m_bFlipX; // +0x314
	unsigned char m_bFlipY; // +0x315
	unsigned char m_bFlipZ; // +0x316
	unsigned char m_bAllowLightBloom; // +0x317
	unsigned char m_keepCollisionAfterDeath; // +0x318
	unsigned char m_cameraCollision; // +0x319
	TArray<int> m_dMeshParts; // +0x31c DWARF: element type not recorded
	TArray<int> m_dAllMeshParts; // +0x328 DWARF: element type not recorded
	TArray<int> m_dMaterialNames; // +0x334 DWARF: element type not recorded
	TArray<int> m_dMaterialsToRemove; // +0x340 DWARF: element type not recorded
	TArray<int> m_meshFXGroups; // +0x34c DWARF: element type not recorded
	int m_explosionEffectId; // +0x358
	unsigned int m_eExplosion; // +0x35c
	unsigned int m_testAgainstFlags; // +0x360
	unsigned int m_physicsFlags; // +0x364
	unsigned char m_bCanAIBreak; // +0x368
	int m_debugCounter; // +0x36c
	//
	//
	//
	//
	//
	//
	//
	//
	//
	//
	//
	//
	//
	//
	//
	//
	//
	//
	//
	//
	//
	//
	//
	//
	//
	//
	//
	//
	//
	//
	//
	//
	//
	//
	//
	//
	//
	//
	//
	virtual void Render_GetCustomAmbient(TRGBA&, const TGRenderParams&) { }
	virtual void RenderMesh(TGMAnimMesh* pMesh, const TMatrix4& World, const TGRenderParams& params); // +0x21c
	virtual void RenderMesh(TGMMesh* pMesh, const TMatrix4& World, const TGRenderParams& params); // +0x220
	virtual void LightState_Init(); // +0x224
	virtual void GetMeshBound(TArray<const TMeshBoundInfo::TBound*>& dBound); // +0x228
	virtual void GetCapsulesExtents(TBoundBox& box, TArray<TVector>& vects); // +0x22c
	virtual void InitProperties(); // +0x230
	virtual void LoadBreakProperties(); // +0x234
	virtual unsigned char IsMeshNamed(const char* pName); // +0x238
	//
	//
	//
	//
	//
	//
	//
	//
	//
	virtual bool StaticMeshesCastShadows() { return m_shadowLightmaps; }
	//
	//
	//
	//
	//
	//
	//
	//
	//
	//
	//
	//
	virtual unsigned char AcceptDefaultGIN() const { return 1; } // +0x23c
	virtual void LoadMeshFX(); // +0x240
	virtual void UnloadMeshFX(); // +0x244
	virtual void UpdateMeshFX(const TMatrix4&); // +0x248
	//
	//
	//
	//
	//
	//
	virtual int* GetWeldedHandle() { return 0; } // +0x24c
	virtual void SpawnExplosion(unsigned int eExplosion); // +0x250
	virtual unsigned char Breakable(); // +0x254
	//
	//
	//
	//
	//
	//
	//
	//
	//
	virtual TVector GetMagnetOffset() { return TVector(0.0f, 0.0f, 0.0f); } // +0x258
	virtual TVector GetMagnetPosition(); // +0x25c
	virtual IMagnet* GetMagnet_CanCreateMagnet(); // +0x260
	//
	//
	//
	//
	//
	virtual unsigned char CanHaveMagnet() const { return 0; } // +0x264
	//
	//
	//
	//
	virtual unsigned char AIBustsThrough() const { return m_bCanAIBreak; }
	//
	virtual float GetDistanceFade() { return 1.0f; } // +0x26c
	//
	//
	//
	//
	//
	//
	//
	//
	virtual float GetGridPathBlockRadius() { return 0.0f; } // +0x270
	virtual float GetGridPathRadius(); // +0x274
	virtual float GetGridPathDangerRadius() { return 0.0f; } // +0x278
	virtual unsigned char DangerToFlyers() { return 1; } // +0x27c
	//
	//
	//
	//
	//
	//
	//
	//
	//
	//
	//
	//
	//
	//
	//
	virtual float GetAlphaFadeConvergenceFactor() { return 0.05f; } // +0x280
	virtual float GetInitialHealth(); // +0x284
	virtual void HandleExplosion(); // +0x288
	virtual void InitBounds(); // +0x28c
	virtual void PostLoadMesh(); // +0x290
	//
	//
	//
	//
	//
	//
	//
	//
	//
	//
	//
	//
	//
	//
	//
	//
	//
	virtual void MeshIsLoaded() { } // +0x294
	virtual void SetTextureSuffix(); // +0x298
	//
	//
	//
	//
	//
	//
	//
	//
	//
	//
	//
	//
	//
	virtual bool Mesh_Get(TGMMeshSpec*& _spec, TGMMesh*& _mesh)
	{
		_spec = &mesh;
		_mesh = (TGMMesh*)m_pMesh; // cast for the missing TGMAnimMesh definition
		return true; }
	static void InitBounds(IObject* pObject, TGMMesh* pMesh, TArray<const TMeshBoundInfo::TBound*>* pCustomBound, unsigned int physicsFlags, unsigned int testAgainstFlags, unsigned int collisionMode, bool bAlwaysAllowResize);
	IMesh();
};

#endif
