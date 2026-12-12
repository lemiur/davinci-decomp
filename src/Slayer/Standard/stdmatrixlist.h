#ifndef STDMATRIXLIST_H
#define STDMATRIXLIST_H

#include "StdMathMatrix.h"

template <class T> class TParticlePool;

class TMatrix4List
{
public:
	class TMatrix4Data
	{
	public:
		TMatrix4 m_tmMatrix;
		int m_nNextIndex;
	};

	static TMatrix4Data* s_pFixedMatrix4Pool;
	static int s_nFixedMatrix4Count;
	static int s_nPeakUsed;
	static TParticlePool<TMatrix4Data> s_FixedMatrix4PoolMgr;

	// The instance layout is not reconstructed yet.
};

#endif
