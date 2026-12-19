#ifndef TPERLINNOISE_H
#define TPERLINNOISE_H
#include "StdMathVector.h"
#include "StdMathMatrix.h"

class TScriptDef;

// TPNoiseSpec -- The settings of a Perlin noise source: its type, its octaves and how they combine, and the range
// the result is mapped to.
class TPNoiseSpec
{
public:
	TPNoiseSpec()
	{ m_phaseVector.Set(0.0f, 1.0f, 0.0f); m_iterations = 1; m_noiseType = 0; m_matrix.Identity(); m_scale = 50.0f; m_threshLow = 0.0f; m_threshHigh = 1.0f; m_alpha = 2.0f; m_beta = 2.0f; m_yAspectRatio = 1.0f; }
	virtual void Prop_Serialize(TScriptDef* pDef);

	TVector m_phaseVector;
	int m_iterations;
	unsigned int m_noiseType;
	float m_alpha;
	float m_beta;
	TMatrix4 m_matrix;
	float m_scale;
	float m_yAspectRatio;
	float m_threshLow;
	float m_threshHigh;
};

// TPerlinNoise -- Ken Perlin's gradient noise. The permutation and gradient tables are shared by every instance and
// freed with the last one.
class TPerlinNoise
{
public:
	TPerlinNoise(int dimensions);
	~TPerlinNoise();
	static void ForceCleanup();
	void Init();
	float PerlinNoise1D(float _loc);

	TPNoiseSpec m_noiseSpec;
	int m_dimensions;

	static int* p;
	static float* g1;
	static TVector2* g2;
	static TVector* g3;
	static int m_instanceCount;

private:
	static float Noise1(float arg);
};

#endif
