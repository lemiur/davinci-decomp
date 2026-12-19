#ifndef EPARTICLESYNTHIMPLEMENT_H
#define EPARTICLESYNTHIMPLEMENT_H

class TMatrix4;

class TParticleSynthInterface
{
public:
	virtual ~TParticleSynthInterface();
	virtual void* Texture_Precache(const char* pszTextureName, bool bUseDefault) = 0;
	// Remaining virtual methods not yet reconstructed.
};

class TParticleSynthSlayerInterface : public TParticleSynthInterface
{
public:
	TParticleSynthSlayerInterface();
	virtual ~TParticleSynthSlayerInterface();
	virtual void* Texture_Precache(const char* pszTextureName, bool bUseDefault);
	int m_nParticles;
	int m_nLargestVertexSize;
	TMatrix4* m_pMatrixSeries;
	int m_nMatrixSeries;
	TMatrix4* m_pDefaultTransform;
	bool m_bReloadAllRegisters;
	unsigned char unk1C[12]; // THash m_hCachedTemplates
	unsigned char unk28[0x18]; // m_materialDescriptorList
};

#endif
