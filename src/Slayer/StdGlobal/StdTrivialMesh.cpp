#include "StdTrivialMesh.h"
#include "stdMemory.h"
#include "StdString.h"




































TString TTrivialMesh::PathNameFromMeshFilename(const TFileName& file)
{
	char strPath[128];

	const char* prefix = "\0";
	const char* cFilePath = file.GetFilePath();


	if (StrNICmp(cFilePath, "Meshes", 6))
		prefix = (*cFilePath == '\\' || *cFilePath == '/') ? "meshes" : "meshes\\";


	StrCpy(strPath, prefix);
	StrCat(strPath, cFilePath);
	return TString(static_cast<const char*>(strPath));
}







void TTrivialMeshRenderList::SetRenderList(int nMatrix, TMatrix4* dMatrix, TVector2* dBiasUV, bool bAddMode)
{
	m_nMatrix = nMatrix;
	m_dMatrix = dMatrix;
	m_dBiasUV = dBiasUV;
	m_bAddMode = bAddMode;
}




void TTrivialMeshRenderList::SetLighting_SingleAmbient(TRGBA* ambient)
{
	m_dAmbient = ambient;
	m_lightingMethod &= ~PerMatrixAmbient;
}



void TTrivialMeshRenderList::SetLighting_PerMatrixAmbient(TRGBA* dAmbient)
{
	m_dAmbient = dAmbient;
	m_lightingMethod |= PerMatrixAmbient;
}



void TTrivialMeshRenderList::SetLighting_StaticLightingHandles(int* dStaticLightingHandles)
{
	m_lightingMethod |= StaticLighting;
	m_dStaticLightingHandles = dStaticLightingHandles;
}














void TTrivialMeshRenderList::BuildSubList(const TTrivialMeshRenderList& srcList, int offset, int numToRender)
{
	m_dMatrix = srcList.m_dMatrix + offset;


	if (srcList.m_dBiasUV)
		m_dBiasUV = srcList.m_dBiasUV + offset;


	if (srcList.m_lightingMethod & PerMatrixAmbient)
		m_dAmbient = srcList.m_dAmbient + offset;
	else
		m_dAmbient = srcList.m_dAmbient;

	if (srcList.m_lightingMethod & StaticLighting)
		m_dStaticLightingHandles = srcList.m_dStaticLightingHandles + offset;


	m_nMatrix = numToRender;
	m_bAddMode = srcList.m_bAddMode;
	m_lightingMethod = srcList.m_lightingMethod;
}



TTrivialMeshRenderManagedList::TTrivialMeshRenderManagedList(int numToAllocate, unsigned int lightingFlags, bool bAddMode, bool bUsesBias) // NONMATCHING: the identity temporary is copied through row pointers instead of stack offsets
{

	m_numAllocated = m_nMatrix = numToAllocate;
	m_lightingMethod = lightingFlags;
	m_bAddMode = bAddMode;

	m_dMatrix = new TMatrix4[m_nMatrix];
	m_dClip = new unsigned char[m_nMatrix];
	m_projectorMaskList = new unsigned int[m_nMatrix];

	for (int i = 0; i < m_nMatrix; ++i)
	{
		m_dMatrix[i] = TMatrix4(true);
		m_dClip[i] = true;
		m_projectorMaskList[i] = 0;
	}

	if (bUsesBias)
	{
		m_dBiasUV = new TVector2[m_nMatrix];
		for (int i = 0; i < m_nMatrix; ++i)
			m_dBiasUV[i] = TVector2(0, 0);
	}

	if (m_lightingMethod & PerMatrixAmbient)
	{
		m_dAmbient = new TRGBA[m_nMatrix];
		for (int i = 0; i < m_nMatrix; ++i)
			m_dAmbient[i].Set(1.0f, 0.0f, 0.0f, 0.0f);
	}
	else
	{
		m_dAmbient = new TRGBA[1];
		m_dAmbient->Set(1.0f, 0.0f, 0.0f, 0.0f);
	}

	if (m_lightingMethod & StaticLighting)
	{
		m_dStaticLightingHandles = new int[m_nMatrix];
		for (int i = 0; i < m_nMatrix; ++i)
			m_dStaticLightingHandles[i] = 0;
	}
}




TTrivialMeshRenderManagedList::~TTrivialMeshRenderManagedList()
{
	if (m_dAmbient)
	{
		delete[] m_dAmbient;
		m_dAmbient = 0;
	}

	if (m_dStaticLightingHandles)
	{
		delete[] m_dStaticLightingHandles;
		m_dStaticLightingHandles = 0;
	}

	if (m_dMatrix)
	{
		delete[] m_dMatrix;
		m_dMatrix = 0;
	}

	if (m_dBiasUV)
	{
		delete[] m_dBiasUV;
		m_dBiasUV = 0;
	}

	if (m_dClip)
	{
		delete[] m_dClip;
		m_dClip = 0;
	}

	if (m_projectorMaskList)
	{
		delete[] m_projectorMaskList;
		m_projectorMaskList = 0;
	}

}




void TTrivialMeshRenderManagedList::SetLighting_SingleAmbient(TRGBA* ambient)
{
	*m_dAmbient = *ambient;
	m_lightingMethod &= ~PerMatrixAmbient;
}



void TTrivialMeshRenderManagedList::SetLighting_PerMatrixAmbient(TRGBA* dAmbient)
{

	MemCpy(m_dAmbient, dAmbient, m_nMatrix * sizeof(TRGBA));
	m_lightingMethod |= PerMatrixAmbient;
}



void TTrivialMeshRenderManagedList::SetLighting_StaticLightingHandles(int* dStaticLightingHandles)
{

	MemCpy(m_dStaticLightingHandles, dStaticLightingHandles, m_nMatrix * sizeof(int));
	m_lightingMethod |= StaticLighting;
}
