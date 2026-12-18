#ifndef ESMMODELANIMINST_H
#define ESMMODELANIMINST_H


















class TMeshAnimModelInstance : public TMeshModelFullInstance
{
public:
	static TTypeInfoPrim GetRTTI() { return TTypeInfoPrim((unsigned int)GetRTTI); }
	int nBones;
	class TCIBone* bones;
	TMatrix4* boneMats;
	int* boneParents;
	TArray<TCIBoneRootAnim*> rootAnim;
	int rRelTweenOldAttachSlot;
	float rRelTweenTime;
	TMatrix4 rRelOldAttTM;
	bool m_bonesStatic;
	bool m_noRootKeys;
	TArray<TMatrix4> m_dTransformRender;
	TArray<TMatrix4>* m_pAlternateTransformRender;
	TMatrix4 m_renderToWorld;
	unsigned int m_frameUpdated;
	unsigned int m_UpdateCount;
	class TFacialAnimation* m_pFacialAnimation;
	TArray<TMatrix4*> m_pRotationTMs;
	TMeshAnimModelInstance(TMeshModel* pTemplate);
	void AllocateBones();
	void TrashBones();
	bool GetOwnedVertexIndices(short bone, signed char mesh, TArray<int>& indexArrayOut);
};

#endif
