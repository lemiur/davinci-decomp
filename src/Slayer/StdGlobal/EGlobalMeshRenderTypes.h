#ifndef EGLOBALMESHRENDERTYPES_H
#define EGLOBALMESHRENDERTYPES_H

#include "StdIDString.h"
#include "StdDynArray.h"

class TFileName;
class TCMeshStats;
class TColor;
class TMatrix4;
class TVector;
class TBoundBox;
class TMaterial;
class TLightDescriptor;
class TRGB;
class TRLight;
class TRGBA;
class TBoneSnapshot;
class TVector4;
enum EMaterialType
{
	R_MATERIAL_CUSTOM = -1,
	R_MATERIAL_OPAQUE_SINGLETEXTURE = 0,
	R_MATERIAL_BLEND_SINGLETEXTURE,
	R_MATERIAL_ADD_SINGLETEXTURE,
	R_MATERIAL_SPECULAR_REFLECTIVE_TEXTURE,
	R_MATERIAL_OPAQUE_DUALTEXTURE,
	R_MATERIAL_SCALE_DUALTEXTURE,
	R_MATERIAL_COLORLIGHTMAP,
	R_MATERIAL_MONOLIGHTMAP,
	R_MATERIAL_PROJECTIVE,
	R_MATERIAL_BUMPMAP,
	R_MATERIAL_COLORLIGHTMAP_DUALTEXTURE,
	R_MATERIAL_ALPHA_GLOW,
	R_MATERIAL_ENVIRONMENTAL_REFLECTIVE_TEXTURE,
	R_MATERIAL_OPAQUE_SINGLETEXTURE_UNLIT,
	R_MATERIAL_BLEND_SINGLETEXTURE_UNLIT,
	R_MATERIAL_ADD_SINGLETEXTURE_UNLIT,
	R_MATERIAL_SPECULAR_REFLECTIVE_TRANSLUCENT_TEXTURE,
	R_MATERIAL_ENVIRONMENTAL_REFLECTIVE_TRANSLUCENT_TEXTURE,
	R_MATERIAL_SCREEN_DISTORT_UVS,
	R_MATERIAL_SCREEN_DISTORT_NORMALS,
	R_MATERIAL_SCREEN_DISTORT_HEATHAZE,
	R_MATERIAL_BLEND_OPAQUE_SINGLETEXTURE,
	R_MATERIAL_BLEND_OPAQUE_SINGLETEXTURE_UNLIT,
	R_MATERIAL_SPECIAL_CLEARZ,
	R_MATERIAL_SPECIAL_CLEARZ_ALPHA,
	R_MATERIAL_SPECIAL_CLEARZ_ATTENUATED,
	R_MATERIAL_NUMNORMALTYPES,
	R_MATERIAL_ALPHAFADE = R_MATERIAL_NUMNORMALTYPES,
	R_MATERIAL_ALPHAFADE_OPAQUE_SINGLETEXTURE = R_MATERIAL_NUMNORMALTYPES,
	R_MATERIAL_ALPHAFADE_BLEND_SINGLETEXTURE,
	R_MATERIAL_ALPHAFADE_ADD_SINGLETEXTURE,
	R_MATERIAL_ALPHAFADE_SPECULAR_REFLECTIVE_TEXTURE,
	R_MATERIAL_ALPHAFADE_OPAQUE_DUALTEXTURE,
	R_MATERIAL_ALPHAFADE_SCALE_DUALTEXTURE,
	R_MATERIAL_ALPHAFADE_COLORLIGHTMAP,
	R_MATERIAL_ALPHAFADE_MONOLIGHTMAP,
	R_MATERIAL_ALPHAFADE_PROJECTIVE,
	R_MATERIAL_ALPHAFADE_BUMPMAP,
	R_MATERIAL_ALPHAFADE_COLORLIGHTMAP_DUALTEXTURE,
	R_MATERIAL_ALPHAFADE_ALPHA_GLOW,
	R_MATERIAL_ALPHAFADE_ENVIRONMENTAL_REFLECTIVE_TEXTURE,
	R_MATERIAL_ALPHAFADE_OPAQUE_SINGLETEXTURE_UNLIT,
	R_MATERIAL_ALPHAFADE_BLEND_SINGLETEXTURE_UNLIT,
	R_MATERIAL_ALPHAFADE_ADD_SINGLETEXTURE_UNLIT,
	R_MATERIAL_ALPHAFADE_SPECULAR_REFLECTIVE_TRANSLUCENT_TEXTURE,
	R_MATERIAL_ALPHAFADE_ENVIRONMENTAL_REFLECTIVE_TRANSLUCENT_TEXTURE,
	R_MATERIAL_ALPHAFADE_SCREEN_DISTORT_UVS,
	R_MATERIAL_ALPHAFADE_SCREEN_DISTORT_NORMALS,
	R_MATERIAL_ALPHAFADE_SCREEN_DISTORT_HEATHAZE,
	R_MATERIAL_ALPHAFADE_BLEND_OPAQUE_SINGLETEXTURE,
	R_MATERIAL_ALPHAFADE_BLEND_OPAQUE_SINGLETEXTURE_UNLIT,
	R_MATERIAL_ALPHAFADE_SPECIAL_CLEARZ,
	R_MATERIAL_ALPHAFADE_SPECIAL_CLEARZ_ALPHA,
	R_MATERIAL_ALPHAFADE_SPECIAL_CLEARZ_ATTENUATED,
	R_MATERIAL_NUMTOTALTYPES_NOPROJECTOR = 52,
	R_MATERIAL_NUMTOTALTYPES
};
enum TCBoneRotType
{
	CBR_NONE = 0,
	CBR_RELATIVE,
	CBR_MODEL,
	CBR_WORLD,
	CBR_PREMULTIPLY,
	CBR_FULLWORLDTM,
	CBR_OVERWRITE,
	CBR_BONELOCAL
};

class TCMeshEntry
{
public:
	signed char meshIndex;
	unsigned char pad[3]; // DWARF: pad at +0x1, name follows at +0x4
	TIDString name;
};






















































































































































class TMeshModelInterface
{
public:
	void* m_pEngineInstance;
	TMeshModelInterface() : m_pEngineInstance(0) {}
	virtual ~TMeshModelInterface() {}
	virtual TFileName GetFilename() = 0;
	virtual bool GetStats(signed char mesh, TCMeshStats& stats) = 0;
	virtual bool Lightmapped() = 0;
	virtual bool StreamLoaded() = 0;
	virtual void MeshModel_TrashBones() = 0;
	virtual void MeshModel_AllocateBones() = 0;
	virtual bool MeshModel_BonesAllocated() const = 0;
	virtual bool SetStaticLightingHandle(signed char, int handle) = 0;
	virtual bool BindToStaticLighting(signed char, int handle, TColor& ambient) = 0;
	virtual bool HasValidAlphaChannel() = 0;
	virtual bool HasAlphaDescriptors() = 0;
	virtual bool QueryMatrix(TMatrix4& output, unsigned int whichMatrix) = 0;
	virtual bool GetRandomEmission(signed char mesh, bool weightByArea, TVector& vWorldSpacePosition, TVector& vWorldSpaceNormal) = 0;
	virtual bool CanMeshEmitParticles(signed char index) = 0;
	virtual bool IsSkinned(signed char) = 0;
	virtual bool GetEntries(TArray<TCMeshEntry>& dListOut) = 0;
	virtual bool GetLocalBounds(signed char aMesh, TBoundBox& bbLocal) = 0;
	virtual bool GetLocalSphereBounds(signed char aMesh, TVector& center, float& radius) = 0;
	virtual bool GetRelativeTranslation(signed char idx, TMatrix4& local) = 0;
	virtual bool GetBaseMesh(signed char& meshOut) = 0;
	virtual bool GetShadowMesh(signed char& meshOut) = 0;
	virtual bool GetEmitterMesh(signed char& meshOut) = 0;
	virtual bool GetRenderableMeshes(signed char base, TArray<signed char>& dOut) = 0;
	virtual bool GetMesh(const TIDString& name, signed char& meshOut) = 0;
	virtual const char* GetMeshFileNameFromIndex(signed char&) = 0;
	virtual TIDString GetMeshNameFromIndex(signed char& meshIndex) = 0;
	virtual int Material_GetNumMaterials(signed char mesh) = 0;
	virtual TMaterial* Material_GetMaterial(signed char mesh, short material) = 0;
	virtual TMaterial* Material_GetCustomizedMaterial(signed char mesh, short material) = 0;
	virtual bool Material_SetDescriptor(signed char mesh, short material, EMaterialType type) = 0;
	virtual bool Material_SetDescriptor_Default(signed char mesh, short material) = 0;
	virtual bool Material_SetTexture(signed char mesh, short material, void* newTexture) = 0;
	virtual bool Material_SetTexture_Default(signed char mesh, short material) = 0;
	virtual EMaterialType Material_GetDescriptor(signed char mesh, short material) = 0;
	virtual bool Material_ContainsDistortionDescriptor(signed char mesh) = 0;
	virtual bool Material_SetAllToDescriptor(signed char mesh, EMaterialType type) = 0;
	virtual bool Material_SetAllToDescriptor_ZClear(signed char mesh) = 0;
	virtual bool Material_SetAllToDescriptor_Blendable(signed char mesh, bool modifyTemplate) = 0;
	virtual bool Material_SetAllToDescriptor_Default(signed char mesh) = 0;
	virtual bool Material_SaveAllDescriptor(signed char mesh, void* pOutput, int) = 0;
	virtual bool Material_RestoreAllDescriptor(signed char mesh, void* pOutput) = 0;
	virtual bool MaterialSetVis(const char* materialName, bool vis) = 0;
	virtual bool Update(const TMatrix4& model2World, float elapsed) = 0;
	virtual bool LightMesh(signed char mesh, int nLights, TLightDescriptor** pLights) = 0;
	virtual bool LightMesh_ApplyFixedDirectionLight(const TVector& direction, const TRGB&) = 0;
	virtual TRLight* QueryRenderLighting(int& nLight, TRGBA& ambient) = 0;
	virtual bool Render(signed char mesh, const TRGBA& ambient, unsigned int flags, TColor* _overWriteColor) = 0;
	virtual int GetMeshCount() = 0;














	virtual void UpdateCapeMesh() {}
	virtual void* Bone_GetAnimHdl() = 0;
	virtual bool Bone_GetOwnedVertexIndices(short bone, signed char mesh, TArray<int>& indexArrayOut) = 0;
	virtual bool Bone_SetScaleFactor(float scaleFactor) = 0;
	virtual float Bone_GetScaleFactor() = 0;
	virtual bool BoneAnim_SetBoneRotation(const TIDString& boneName, TCBoneRotType rotType, const TMatrix4& rotTM, float tweenVal) = 0;
	virtual bool BoneAnim_SetBoneRotation(short boneIndex, TCBoneRotType rotType, const TMatrix4& rotTM, float tweenVal) = 0;
	virtual bool BoneAnim_GetBoneRotation(const TIDString& strBone, TMatrix4* lpmRot, TCBoneRotType* lpeRotType) = 0;
	virtual bool BoneAnim_GetBoneRotation(short idxBone, TMatrix4* lpmRot, TCBoneRotType* lpeRotType) = 0;
	virtual void BoneAnim_GetBoneSnapShot(TBoneSnapshot* boneSnapshots) = 0;
	virtual void BoneAnim_SetBoneSnapShot(TBoneSnapshot* boneSnapshots) = 0;
	virtual TMatrix4& Mesh_GetModel2World() const = 0;
	virtual void Mesh_SetModel2World(const TMatrix4& Model2World) = 0;
	virtual TColor& Mesh_GetAveragedStaticLighting(signed char MeshIndex) const = 0;
	virtual void Mesh_GetCurrentBoundSphere(TVector& center, float& radius, signed char MeshIndex) const = 0;
	virtual bool Mesh_RenderUnlinkAll() = 0;
	virtual bool Mesh_RenderLink(signed char base, signed char& linkTo) = 0;
	virtual bool Mesh_RenderLink(signed char base, TMeshModelInterface* otherInterface, signed char& linkTo) = 0;
	virtual bool Mesh_RenderUnlink(signed char base, signed char& linkTo) = 0;
	virtual void SetVertexStaining(const TRGBA& color, int count, const TVector4* pArrayOf_Position_and_radius) = 0;
	virtual void SetVertexStainingOff() = 0;
};

#endif
