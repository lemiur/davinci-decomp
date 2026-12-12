#ifndef STDMATHINTERPOLATOR_H
#define STDMATHINTERPOLATOR_H

#include "StdDynArray.h"
#include "StdMathVector.h"

class TTrajectory
{
public:
	TTrajectory();
	~TTrajectory();

	TArray<TVector> points;
	bool m_active;
	TArray<float> m_dDeltas;
};

#endif
