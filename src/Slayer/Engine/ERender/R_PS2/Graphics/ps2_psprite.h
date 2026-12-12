#ifndef PS2_PSPRITE_H
#define PS2_PSPRITE_H

#include "StdMathVector.h"
#include "ps2_vu0.h"

class TMaterialParticleAttribute
{
public:
	unsigned short m_nMatrixSeries;
	unsigned short m_AlignMode;
	unsigned short m_ParticleCount;
	unsigned short m_nTexFrameCount;
	TVector m_Vector;
	unsigned int m_Clip;
	qwd128** m_pShaderData;
};

void RenderParticleGroup(int alignMode, void* pParticleStream, const TMaterialParticleAttribute* pAttributes);

#endif
