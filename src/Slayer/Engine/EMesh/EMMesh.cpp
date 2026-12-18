// EMMesh.cpp -- the mesh-instance texture and customization helpers.
#include "SceneMeshModelInstance.h"
#include "EGInterface.h"
#include "GameAPIScene.h"


















TEMMeshInst::TEMMeshInst()
{
	m_pTemplate = 0;
	m_indexMesh = -1;
	m_hasModifiedTexture = false;

	m_pCustomized = 0; }













TEMMeshInst::~TEMMeshInst()
{
	TexturesRelease();
	delete m_pCustomized;
}


void TEMMeshInst::Set(const TMeshModel* pModel, short iMesh)
{
	m_pTemplate = const_cast<TMeshModel*>(pModel);
	m_indexMesh = iMesh;
	TVector center;
	float radius;

	pModel->m_basis.Mesh_BoundSphere(iMesh, center, radius);
	m_boundSphereCenter = center;
	m_boundSphereRadius = radius;
}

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


void TEMMeshInst::TexturesRelease()
{
	if (!m_pCustomized) return;


	if (IStandard->base.pIF->pScene)
	{
		for (int i = 0; i < GetCustomized()->m_dModifiedMaterial.Length(); i++)
		{
			if (GetCustomized()->m_dModifiedMaterial[i])
				IStandard->base.pIF->pScene->UnregisterMaterial(GetCustomized()->m_dModifiedMaterial[i]);
		}
	}
	ClearAndDelete(GetCustomized()->m_dModifiedMaterial);
}

unsigned char TEMMeshInst::IsThereACustomizedMaterial(int index)
{
	if (!m_pCustomized)
		return 0;

	if (!GetCustomized()->m_dModifiedMaterial.Length())
		return 0;

	return GetCustomized()->m_dModifiedMaterial[index] != 0;
}

TMaterial* TEMMeshInst::GetCustomizedMaterial(int index) // NONMATCHING: register allocation from the first statement on, and a MemCpy on line 336 is not yet traced (251/360 words)
{
	if (!GetCustomized()->m_dModifiedMaterial.Length())
	{
		GetCustomized()->m_dModifiedMaterial.SetLength(m_pTemplate->QueryMesh(m_indexMesh)->m_dMaterial.Length(), 0);
		for (int k = 0; k < GetCustomized()->m_dModifiedMaterial.Length(); k++)
			GetCustomized()->m_dModifiedMaterial[k] = 0;

		int m = m_pTemplate->QueryMesh(m_indexMesh)->m_dMaterial.Length(); GetCustomized()->m_dModifiedTexture = new TETexture*[m];
		for (int k = 0; k < m_pTemplate->QueryMesh(m_indexMesh)->m_dMaterial.Length(); k++)
			GetCustomized()->m_dModifiedTexture[k] = 0;
	}

	if (!GetCustomized()->m_dModifiedMaterial[index])
	{
		TMaterial* pMaterial;

		pMaterial = &m_pTemplate->QueryMesh(m_indexMesh)->m_dMaterial[index];
		short save = pMaterial->m_tableAnimated;
		pMaterial->m_tableAnimated = -1;
		GetCustomized()->m_dModifiedMaterial[index] = new TMaterial; // retail also calls MemCpy on this line after the constructor; not yet traced
		pMaterial->m_tableAnimated = save;
		if (IStandard->base.pIF->pScene)
			IStandard->base.pIF->pScene->RegisterMaterial(GetCustomized()->m_dModifiedMaterial[index], 0);
	}
	return GetCustomized()->m_dModifiedMaterial[index];
}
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
