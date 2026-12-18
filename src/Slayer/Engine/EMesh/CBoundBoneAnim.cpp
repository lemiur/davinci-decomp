// Line table: StdDynArray.hpp, Std3DGeneric.h, CBoneAnim.h, StdSequenceOptimizers.hpp
#include "CBoneAnim.h"

// Stands in for TCBoundBoneAnim::BindAnim, which uses a CValKeyframeManager and is not reconstructed yet.
template class CKeyframeManager<float>;

















































































































// UNWRITTEN: TVector TCBoundBoneAnim::GetOriginTranFast(float time, TBoneTranKeyFrameSearch& originTranKeySearch, TBoundHeightKeyFrameSearch& boundKeySearch)
// {
//   unsigned short tick;
//   TVector res_origin;
//   TVector res_root;
//   TVector sum;
//   TVector res;


















// }

// UNWRITTEN: /* static */ TQuat TCBoundBoneAnim::GetOriginRotFast(float time, TBoneRotKeyFrameSearch& originRotKeySearch)
// {
//   TQuat res;

// }

// UNWRITTEN: TVector TCBoundBoneAnim::GetRootTranFast(float time, TBoneTranKeyFrameSearch& rootTranKeySearch, TBoundHeightKeyFrameSearch& boundKeySearch)
// {
//   TVector res;






























































// }


// UNWRITTEN: /* static */ TQuat TCBoundBoneAnim::GetRootRotFast(float time, TBoneRotKeyFrameSearch& rootRotKeySearch)
// {

// }



























// UNWRITTEN: /* static */ TCBoundBoneAnim* TCBoundBoneAnim::BindAnim(short animIndex, TCBoneAnim* pAnimation, TMeshModel& mesh, bool bCinematic, float verticalOffset, bool forceZeroBinding)
// {
//   float minYAbs;
//   TArray bonesToCheck;
//   TArray minYPerTick;
//   int numMeshBones;
//   unsigned short nTicks;
//   int b;
//   short bi;
//   int i;
//   TArray dRotSearch;
//   TArray dTranSearch;
//   int i;
//   TCBoneNodeAnim* pBone;
//   TArray boneTMs;
//   short key;
//   float minY;
//   int i;
//   float y;
//   TValPrecision valPrecision;
//   TCompValKey* pCompressedYVals;
//   unsigned short numCompressedYVals;
//   float tranErrorThreshold;
//   float rotErrorThreshold;
//   TArray newMinYPerTick;
//   unsigned char quality;
//   float difEps;
//   float maxEps;
//   CValKeyframeManager valManager;
//   unsigned short i;
//   unsigned short i;
//   unsigned short i;
//   unsigned short i;
//   TString animName;
//   int i;
//   unsigned short boneIndex;
//   TIDString& pMeshBoneName;



























































































































































































// }

// UNWRITTEN: /* static */ TCBanFile* TCBanFile::Create(TArray<TCBoundBoneAnim*>& boundAnims)
// {
//   int size;
//   TArray boundAnimSizes;
//   int i;
//   int animSize;
//   unsigned char* pBuffer;
//   TCBanFile* pBan;
//   int offset;
//   int i;








































// }
