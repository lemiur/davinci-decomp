// EMMesh.cpp -- the mesh-instance texture and customization helpers.
#include "SceneMeshModelInstance.h"




















// UNWRITTEN: TEMMeshInst::TEMMeshInst()
// {




// }













// UNWRITTEN: TEMMeshInst::~TEMMeshInst()
// {


// }


// UNWRITTEN: void TEMMeshInst::Set(const TMeshModel* pModel, short iMesh)
// {
//   TVector center;
//   float radius;






// }

// UNWRITTEN: /* static */ void TEMMeshInst::GenerateTexturePath(TFileName& output, const TString& inputPath, const TFileName& meshFilePath, bool)
// {
//   TString meshPathString;
//   TString inputPathString;
//   TString inputFileString;
//   TArray meshDirs;
//   TArray textureDirs;
//   int numParentDirs;
//   int i;
//   int i;
//   char seperator[2];
//   TString outputString;
//   int i;
//   int i;
//   int i;

















































































// }













// UNWRITTEN: unsigned char TEMMeshInst::TexturesConstruct(bool (*callback_ModifyTextureName)(const TString&,TString&,const char*), TETexture* (*callback_GetTexture)(const TFileName&), TETexture* (*callback_GetDefaultTexture)())
// {
//   char* dLookBackBuffer[128];
//   int nMaterial;
//   int i;
//   TFileName fullName;
//   char* pStored;
//   TFileName meshFilePath;
//   char* path;
//   TETexture* pTexture;
//   unsigned int j;
//   TString mapName;
//   int m;
//   unsigned char saveExempt;
//   TArray dPaths;
//   signed char @17530;
//   TArray dPaths;
//   signed char @17521;
































































































// }


// UNWRITTEN: void TEMMeshInst::TexturesRelease()
// {
//   int i;











// }

// UNWRITTEN: unsigned char TEMMeshInst::IsThereACustomizedMaterial(int index)
// {







// }

// UNWRITTEN: TMaterial* TEMMeshInst::GetCustomizedMaterial(int index)
// {
//   int k;
//   int m;
//   TMaterial* pMaterial;
//   short save;




















// }
// UNWRITTEN: void TEMMeshInst::TemplateWasStreamed()
// {
//   int i;
//   int i;
//   int i;



































// }

TMMesh* TEMMeshInst::Template()
{
	return m_pTemplate->QueryMesh(m_indexMesh);
}
