#include "stdmatrixlist.h"

TMatrix4List::TMatrix4Data* TMatrix4List::s_pFixedMatrix4Pool;
int TMatrix4List::s_nFixedMatrix4Count;
int TMatrix4List::s_nPeakUsed;

TParticlePool<TMatrix4List::TMatrix4Data> TMatrix4List::s_FixedMatrix4PoolMgr;
