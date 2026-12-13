// Line table: EGlobalMeshRenderTypes.h, StdDynArray.hpp, StdDynArray.h, StdHashString.h
#include "GMMesh.h"
#include "EGlobalMeshRenderTypes.h"




















































// UNWRITTEN: TMeshBoundInfo* TResourceCache<TMeshBoundInfo, 34, 4>::Lock(const char* fileName)
// {
//   TMeshBoundInfo* entry;
//   TString file;
//   void* res;














// }





// UNWRITTEN: void TGMMeshSpec::GetResourceLockName(TFileName& name) const
// {
//   char* pPath;




























// }




// UNWRITTEN: TGMMesh::TGMMesh()
// {







































// }

// UNWRITTEN: TGMMesh::~TGMMesh()
// {

// }










void TGMMesh::TrashBones() { m_IF->MeshModel_TrashBones(); }





void TGMMesh::AllocateBones() { m_IF->MeshModel_AllocateBones(); }


// UNWRITTEN: unsigned char TGMMesh::Load(const TGMMeshSpec& spec, bool, bool, bool)
// {
//   TFileName resName;
//   unsigned int flags;
//   unsigned char alreadyLoaded;
//   TFileName fileName;
//   char filePath[256];






































































// }
























// UNWRITTEN: void TGMMesh::InitProperties()
// {
//   int totalBounds;
//   int i;
//   int i;
//   int i;
//   int i;
//   TMatrix4* base;
//   int j;
//   TMatrix4 offset;
//   short bone;
//   TGMAttachment* pAtt;
//   int caps;
//   int i;
//   int i;
//   int j;




































// }

TVector TGMMesh::GetMeshOrigin()
{
	return m_IF->Mesh_GetModel2World().rl;
}

// UNWRITTEN: unsigned char TGMMesh::GetLightList(TArray<unsigned int>& dList)
// {
//   int i;





// }




void TGMMesh::SetLightVerificationRoutine(TLightDescriptor* (*verify)(unsigned int)) { s_verifyLight = verify; }



void TGMMesh::SetCollisionTraceRoutine(bool (*trace)(const TVector&, const TVector&)) { s_collisionTrace = trace; }



void TGMMesh::SetCollisionTraceDelay(float delayBetweenTraces) { s_collisionTraceDelay = delayBetweenTraces; }

// UNWRITTEN: void TGMMesh::VerifyFaders()
// {
//   int i;
//   int j;







// }
// UNWRITTEN: unsigned char TGMMesh::Unload()
// {
//   int i;
//   int n;









































// }

// UNWRITTEN: void TGMMesh::CoreLight(signed char mesh, int nLight, const unsigned int* dLight)
// {
//   TLightDescriptor* pArray[16];
//   int count;
//   int i;
//   TLightDescriptor* pDesc;










// }
// UNWRITTEN: void TGMMesh::CoreLight(signed char mesh, TArray<unsigned int>& dLight, bool removeDeleted)
// {
//   TLightDescriptor* pArray[16];
//   int count;
//   int i;
//   TLightDescriptor* pDesc;

















// }


// UNWRITTEN: void TGMMesh::Update_Base(const TMatrix4& modelToWorld, float elapsed, float scale)
// {
//   int nCount;
//   int ii;
//   TVector center;
































// }

// UNWRITTEN: void TGMMesh::Update_BoundSphereOnly(const TMatrix4& modelToWorld, float scale)
// {
//   TVector center;
//   float radius;



// }













// UNWRITTEN: /* static */ unsigned char TGMMesh::OccludeFromCollisions(TLightDescriptor* pDesc, const TVector& point, TArray<TGMMesh::TTraceEntry>& dTraceEntry)
// {
//   unsigned char performTrace;
//   TVector tracePointA;
//   TVector tracePointB;
//   TPlane ppl;
//   float dist;
//   TVector tLoc;
//   int i;
//   unsigned char moved;
//   TTraceEntry entry;
//   int lightCounter;













































// }

// UNWRITTEN: void TGMMesh::UpdateFaders(int nSrcLight, unsigned int* _dSrcLight, float rElapsed)
// {
//   int i;
//   float dScore[64];
//   TLightDescriptor* dSrcLight[64];
//   int i;
//   int iSrc;
//   int startIndex;
//   int droppedLights;
//   TLightDescriptor* pLight;
//   int j;
//   int j;
//   int i;
//   int i;
//   int j;
//   float tempScore;
//   TLightDescriptor* pLight;
//   int i;
//   int i;
//   int j;
//   int i;
//   int j;
//   TLightDescriptor* pThisLight;
//   unsigned char dynamicLightWaiting;
//   int i;
//   int i;
//   int j;
//   float tempScore;
//   TLightFader tempFader;
//   int nLightsToFadeOut;
//   int i;
//   TLightFader& fader;
//   TLightDescriptor* pThisLight;
//   int n;
//   int j;
//   int i;
//   int i;





































































































































































































































// }

// UNWRITTEN: void TGMMesh::ApplyFaders(bool fApply)
// {
//   int i;
//   TLightDescriptor* pDesc;










// }

// UNWRITTEN: void TGMMesh::Light_Base(int nLights, unsigned int* pLights, float rElapsed)
// {
//   TLightDescriptor* pDesc[16];
//   int nDesc;
//   int i;

















// }

// UNWRITTEN: void TGMMesh::Light_FromDesc(TLightingDesc* pDesc, float rElapsed, bool bRenderedLastFrame)
// {
//   unsigned int dHandle[16];
//   int i;















// }

// UNWRITTEN: void TGMMesh::Render_Base(unsigned int flags, const TRGBA& ambient, bool applyTwoPassAlpha, float scale)
// {





























// }



void TGMMesh::ChangeMesh(const TIDString& name) { m_IF->GetMesh(name, m_baseMesh); }














// UNWRITTEN: void TGMMesh::RenderPass(unsigned int flags, const TRGBA& ambient, bool applyTwoPassAlpha)
// {
//   unsigned char saveData[256];










































// }


// UNWRITTEN: void TGMMesh::RenderPassAdditive(unsigned int flags, const TRGBA& ambient)
// {
//   unsigned char saveData[256];















// }



void TGMMesh::GetLocalBounds(signed char mesh, TBoundBox& bbLocal) { m_IF->GetLocalBounds(mesh, bbLocal); }





void TGMMesh::ResetIntoNewLevel() { m_nFader = 0; }


// UNWRITTEN: /* static */ TMeshPrecache TGMMesh::Precache(const TFileName& fileName, bool (*callback)(const TString&,TString&,const char*))
// {





// }
// UNWRITTEN: /* static */ void TGMMesh::Uncache(TMeshPrecache& data)
// {










// }






void TGMMesh::LightingFlush()
{
	m_nFader = 0;
	m_fFirstLightPass = 1;
}





void TGMMesh::SetHoloGraphColor(unsigned char r, unsigned char g, unsigned char b)
{
	s_holoGraphColor[2] = r;
	s_holoGraphColor[1] = g;

	s_holoGraphColor[0] = b; }
















void TGMMesh::SetGlowParams(const TRGB& color)
{
	m_meshGlowColor = color;
}
