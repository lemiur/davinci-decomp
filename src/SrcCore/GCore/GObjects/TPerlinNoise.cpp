#include "TPerlinNoise.h"
#include "InstanceManager.h"
#include "GO.h"

#define B 0x100
#define BM 0xff
#define N 0x1000

int* TPerlinNoise::p;
float* TPerlinNoise::g1;
TVector2* TPerlinNoise::g2;
TVector* TPerlinNoise::g3;
int TPerlinNoise::m_instanceCount;
const char* noiseTypeList[] = { "Normal", "Turbulence", "Phase Turbulence", 0 };

void TPNoiseSpec::Prop_Serialize(TScriptDef* pDef)
{
	pDef->Prop_AddDrp("Noise Type", m_noiseType, 0, noiseTypeList);
	pDef->Prop_AddInt("Octaves (Iterations)", m_iterations, 0, 1, 8);
	pDef->Prop_AddFlt("Smoothing Multiplier", m_alpha, 0, 1.0f, 5.0f);
	pDef->Prop_AddFlt("Frequency Multiplier", m_beta, 0, 1.0f, 5.0f);
	pDef->Prop_AddFlt("Scale", m_scale, 0, -10000, 10000);
	pDef->Prop_AddFlt("Y Aspect Ratio", m_yAspectRatio, 0, -50.0f, 50.0f);
	pDef->Prop_AddFlt("Low Threshold", m_threshLow, 0, 0.0f, 100.0f);
	pDef->Prop_AddFlt("High Threshold", m_threshHigh, 0, 0.001f, 100.0f);
}


void TPerlinNoise::ForceCleanup()
{
	delete[] p;
	p = 0;

	delete[] g1;
	g1 = 0;

	delete[] g2;
	g2 = 0;

	delete[] g3;
	g3 = 0;

	m_instanceCount = 0;
}

TPerlinNoise::TPerlinNoise(int dimensions)
{


	m_dimensions = dimensions - 1;

	m_instanceCount++;

	Init();
}

TPerlinNoise::~TPerlinNoise()
{
	if (--m_instanceCount <= 0)
	{
		ForceCleanup();
	}
}
// Noise1 -- Perlin's noise1, the gradient noise at one point of the line. No copy of it was emitted: every use is inlined.
inline float TPerlinNoise::Noise1(float arg)
{
	float t = arg + N;
	int bx0 = ((int)t) & BM;
	int bx1 = (bx0 + 1) & BM;
	float rx0 = t - (int)t;
	float rx1 = rx0 - 1.0f;
	float sx = rx0 * rx0 * (3.0f - 2.0f * rx0);
	float u = rx0 * g1[p[bx0]];
	float v = rx1 * g1[p[bx1]];
	return u + sx * (v - u);
}































































































void TPerlinNoise::Init()
{
	int i, k, j;

	if (!p)
	{
		p = new int[B + B + 2];

		for (i = 0; i < B; i++)
			p[i] = i;


		while (--i)
		{
			j = TGO::RandInt(B);
			k = p[i];
			p[i] = p[j];
			p[j] = k;
		}

		for (i = 0; i < B + 2; i++)
			p[B + i] = p[i];
	}

	switch (m_dimensions)
	{
	case 0:
		if (!g1)
		{
			g1 = new float[B + B + 2];

			for (i = 0; i < B; i++)
				g1[i] = TGO::RandUnit();

			for (i = 0; i < B + 2; i++)
				g1[B + i] = g1[i];
		}
		break;
	case 1:
		if (!g2)
		{
			g2 = new TVector2[B + B + 2];

			for (i = 0; i < B; i++)
				g2[i] = TGO::RandNormal2();

			for (i = 0; i < B + 2; i++)
				g2[B + i] = g2[i];
		}
		break;
	case 2:
		if (!g3)
		{
			g3 = new TVector[B + B + 2];

			for (i = 0; i < B; i++)
				g3[i] = TGO::RandNormal();

			for (i = 0; i < B + 2; i++)
				g3[B + i] = g3[i];
		}
		break;
	}







}


float TPerlinNoise::PerlinNoise1D(float _loc)
{
	int i; float sum = 0.0f;
	float scale = 1.0f;




	float loc = _loc / m_noiseSpec.m_scale;

	if (m_noiseSpec.m_noiseType == 0)
	{
		for (i = 0; i < m_noiseSpec.m_iterations; i++)
		{
			float val = Noise1(loc); // not in the debug info
			sum += val / scale;
			scale *= m_noiseSpec.m_alpha;
			loc *= m_noiseSpec.m_beta;
		}
		sum += 0.5f;
	}
	else
	{
		for (i = 0; i < m_noiseSpec.m_iterations; i++)
		{
			float val = Noise1(loc); // not in the debug info
			sum += val / scale;
			scale *= m_noiseSpec.m_alpha;
			loc *= m_noiseSpec.m_beta;
		}
		sum = 2.0f * MAbs(sum);
	}


	if (sum < 0.0f)
		sum = 0.0f;
	else if (sum > 1.0f)
		sum = 1.0f;


	if (m_noiseSpec.m_threshLow || m_noiseSpec.m_threshHigh != 1.0f)
	{

		sum *= m_noiseSpec.m_threshHigh - m_noiseSpec.m_threshLow;
		sum += m_noiseSpec.m_threshLow;
	}


	return sum;
}
