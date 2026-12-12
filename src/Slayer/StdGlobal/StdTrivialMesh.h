#ifndef STDTRIVIALMESH_H
#define STDTRIVIALMESH_H

#include "GameAPIRender.h"
#include "StdFileName.h"

class TRLight;
class TTrivialMesh
{
public:
	static TString PathNameFromMeshFilename(const TFileName& file);
	// Mesh paths, handles and application data not yet reconstructed.
};












































































class TTrivialMeshRenderList
{
public:
	enum { PerMatrixAmbient = 1, StaticLighting = 2 };

	TRGBA m_singleAmbient;
	int m_nMatrix;
	bool m_bAddMode;
	unsigned int m_lightingMethod;
	TMatrix4* m_dMatrix;
	TRGBA* m_dAmbient;
	int* m_dStaticLightingHandles;
	TVector2* m_dBiasUV;
	unsigned char* m_dClip;
	unsigned int* m_projectorMaskList;
	int m_nStandardLight;
	TRLight* m_dStandardLight;

	TTrivialMeshRenderList()
		: m_nMatrix(0), m_bAddMode(false), m_lightingMethod(0), m_dMatrix(0),
		  m_dAmbient(0), m_dStaticLightingHandles(0), m_dBiasUV(0), m_dClip(0),
		  m_projectorMaskList(0), m_nStandardLight(0), m_dStandardLight(0) {}

	void SetRenderList(int nMatrix, TMatrix4* dMatrix, TVector2* dBiasUV, bool bAddMode);
	void BuildSubList(const TTrivialMeshRenderList& srcList, int offset, int numToRender);






	virtual ~TTrivialMeshRenderList()
	{
	}

	virtual void SetLighting_SingleAmbient(TRGBA* ambient);
	virtual void SetLighting_PerMatrixAmbient(TRGBA* dAmbient);
	virtual void SetLighting_StaticLightingHandles(int* dStaticLightingHandles);
};

class TTrivialMeshRenderManagedList : public TTrivialMeshRenderList
{
public:
	int m_numAllocated;

	TTrivialMeshRenderManagedList(int numToAllocate, unsigned int lightingFlags, bool bAddMode, bool bUsesBias);
	virtual ~TTrivialMeshRenderManagedList();
	virtual void SetLighting_SingleAmbient(TRGBA* ambient);
	virtual void SetLighting_PerMatrixAmbient(TRGBA* dAmbient);
	virtual void SetLighting_StaticLightingHandles(int* dStaticLightingHandles);
};

#endif
