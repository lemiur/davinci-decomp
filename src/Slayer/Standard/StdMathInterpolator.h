#ifndef STDMATHINTERPOLATOR_H
#define STDMATHINTERPOLATOR_H

#include "StdDynArray.h"
#include "StdMathVector.h"
// The trajectory keeps its points and time deltas in separate arrays.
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
