#ifndef GAMEAPIMESH_H
#define GAMEAPIMESH_H

#include "EGlobalMeshRenderTypes.h"

extern TMatrix4 m4Identity;
class TMeshModelInstance;
class TMeshModelImplementation : public TMeshModelInterface
{
public:
	virtual ~TMeshModelImplementation();
	virtual TFileName GetFilename();
	virtual bool GetStats(signed char mesh, TCMeshStats& stats);
	virtual bool Lightmapped();
	virtual bool StreamLoaded();
	virtual void MeshModel_TrashBones();
	virtual void MeshModel_AllocateBones();
	virtual bool MeshModel_BonesAllocated() const;
	virtual bool SetStaticLightingHandle(signed char, int handle);
	virtual bool BindToStaticLighting(signed char, int handle, TColor& ambient);
	virtual bool HasValidAlphaChannel();
	virtual bool HasAlphaDescriptors();
	virtual bool QueryMatrix(TMatrix4& output, unsigned int whichMatrix);
	virtual bool GetRandomEmission(signed char mesh, bool weightByArea, TVector& vWorldSpacePosition, TVector& vWorldSpaceNormal);
	virtual bool CanMeshEmitParticles(signed char index);
	virtual bool IsSkinned(signed char);
	virtual bool GetEntries(TArray<TCMeshEntry>& dListOut);
	virtual bool GetLocalBounds(signed char aMesh, TBoundBox& bbLocal);
	virtual bool GetLocalSphereBounds(signed char aMesh, TVector& center, float& radius);
	virtual bool GetRelativeTranslation(signed char idx, TMatrix4& local);
	virtual bool GetBaseMesh(signed char& meshOut);
	virtual bool GetShadowMesh(signed char& meshOut);
	virtual bool GetEmitterMesh(signed char& meshOut);
	virtual bool GetRenderableMeshes(signed char base, TArray<signed char>& dOut);
	virtual bool GetMesh(const TIDString& name, signed char& meshOut);
	virtual const char* GetMeshFileNameFromIndex(signed char&);
	virtual TIDString GetMeshNameFromIndex(signed char& meshIndex);
	virtual int Material_GetNumMaterials(signed char mesh);
	virtual TMaterial* Material_GetMaterial(signed char mesh, short material);
	virtual TMaterial* Material_GetCustomizedMaterial(signed char mesh, short material);
	virtual bool Material_SetDescriptor(signed char mesh, short material, EMaterialType type);
	virtual bool Material_SetDescriptor_Default(signed char mesh, short material);
	virtual bool Material_SetTexture(signed char mesh, short material, void* newTexture);
	virtual bool Material_SetTexture_Default(signed char mesh, short material);
	virtual EMaterialType Material_GetDescriptor(signed char mesh, short material);
	virtual bool Material_ContainsDistortionDescriptor(signed char mesh);
	virtual bool Material_SetAllToDescriptor(signed char mesh, EMaterialType type);
	virtual bool Material_SetAllToDescriptor_ZClear(signed char mesh);
	virtual bool Material_SetAllToDescriptor_Blendable(signed char mesh, bool modifyTemplate);
	virtual bool Material_SetAllToDescriptor_Default(signed char mesh);
	virtual bool Material_SaveAllDescriptor(signed char mesh, void* pOutput, int);
	virtual bool Material_RestoreAllDescriptor(signed char mesh, void* pOutput);
	virtual bool MaterialSetVis(const char* materialName, bool vis);
	virtual bool Update(const TMatrix4& model2World, float elapsed);
	virtual bool LightMesh(signed char mesh, int nLights, TLightDescriptor** pLights);
	virtual bool LightMesh_ApplyFixedDirectionLight(const TVector& direction, const TRGB&);
	virtual TRLight* QueryRenderLighting(int& nLight, TRGBA& ambient);
	virtual bool Render(signed char mesh, const TRGBA& ambient, unsigned int flags, TColor* _overWriteColor);
	virtual int GetMeshCount();
	virtual void UpdateCapeMesh();
	virtual void* Bone_GetAnimHdl();
	virtual bool Bone_GetOwnedVertexIndices(short bone, signed char mesh, TArray<int>& indexArrayOut);
	virtual bool Bone_SetScaleFactor(float scaleFactor);
	virtual float Bone_GetScaleFactor();
	virtual bool BoneAnim_SetBoneRotation(const TIDString& boneName, TCBoneRotType rotType, const TMatrix4& rotTM, float tweenVal);
	virtual bool BoneAnim_SetBoneRotation(short boneIndex, TCBoneRotType rotType, const TMatrix4& rotTM, float tweenVal);
	virtual bool BoneAnim_GetBoneRotation(const TIDString& strBone, TMatrix4* lpmRot, TCBoneRotType* lpeRotType);
	virtual bool BoneAnim_GetBoneRotation(short idxBone, TMatrix4* lpmRot, TCBoneRotType* lpeRotType);
	virtual void BoneAnim_GetBoneSnapShot(TBoneSnapshot* boneSnapshots);
	virtual void BoneAnim_SetBoneSnapShot(TBoneSnapshot* boneSnapshots);
	virtual TMatrix4& Mesh_GetModel2World() const;
	virtual void Mesh_SetModel2World(const TMatrix4& Model2World);
	virtual TColor& Mesh_GetAveragedStaticLighting(signed char MeshIndex) const;
	virtual void Mesh_GetCurrentBoundSphere(TVector& center, float& radius, signed char MeshIndex) const;
	virtual bool Mesh_RenderUnlinkAll();
	virtual bool Mesh_RenderLink(signed char base, signed char& linkTo);
	virtual bool Mesh_RenderLink(signed char base, TMeshModelInterface* otherInterface, signed char& linkTo);
	virtual bool Mesh_RenderUnlink(signed char base, signed char& linkTo);
	virtual void SetVertexStaining(const TRGBA& color, int count, const TVector4* pArrayOf_Position_and_radius);
	virtual void SetVertexStainingOff();

	TMeshModelInstance* GetInstance() const { return static_cast<TMeshModelInstance*>(m_pEngineInstance); }
};

#endif
