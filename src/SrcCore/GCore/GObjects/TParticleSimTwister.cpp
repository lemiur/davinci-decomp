#include "TParticleSimTwister.h"
#include "StdArchive.h"

TParticleSimTwister::TParticleSimTwister()
{
	m_fAge = 0;
	m_fRotationStart = 0;
	m_fRotationStop = 0;

	m_fGravityStart = 0;
	m_fGravityStop = 0;

	m_eAxis = TWISTAXIS_Y;
	m_eMethod = TWISTMETH_SIMPLE;

	m_vPosition.Set(0.0f, 0.0f, 0.0f);
	m_vDelta.Set(0.0f, 0.0f, 0.0f);
	m_bHasDelta = false;
}

TParticleSimTwister::~TParticleSimTwister()
{
}

void TParticleSimTwister::SetPosition(const TVector& vPos) // NONMATCHING: retail takes &m_vDelta for the *= before storing it; a reference local does that but the debug info records none
{
	if (m_bHasDelta)
	{
		m_vDelta = vPos - m_vPosition;
		m_vDelta *= 0.5f;
	}

	m_vPosition = vPos;

	m_bHasDelta = true;
}




void TParticleSimTwister::Tick(float) {}






































































// UNWRITTEN: bool TParticleSimTwister::Simulate(TParticleSynthBasic* pParticle)
// Everything after the null test (line 123) is one inlined helper: it builds a rotation from the
// rotation and gravity ranges over the particle's life, spins the particle about the twist axis
// and adds m_vDelta.
















void TParticleSimTwister::Serialize(TArchive& aArchive)
{
	int nValue;

	aArchive << m_nVersion;

	if (aArchive.IsReading())
	{
		aArchive << nValue;
		m_eAxis = (ETwistAxis)nValue;
		aArchive << nValue;
		m_eMethod = (ETwistMethod)nValue;
	}
	else
	{
		nValue = m_eAxis;
		aArchive << nValue;
		nValue = m_eMethod;
		aArchive << nValue;
	}

	aArchive << m_fRotationStart;
	aArchive << m_fRotationStop;
	aArchive << m_fGravityStart;
	aArchive << m_fGravityStop;








}
