#include "stdmatrixlist.h"

TMatrix4List::TMatrix4Data* TMatrix4List::s_pFixedMatrix4Pool;
int TMatrix4List::s_nFixedMatrix4Count;
int TMatrix4List::s_nPeakUsed;

// NONMATCHING: needs TParticlePool in StdList.h for the pool and its destructor.
// TParticlePool<TMatrix4List::TMatrix4Data> TMatrix4List::s_FixedMatrix4PoolMgr;
