#include "StdFuncProfiler.h"

// Stand in for the profiler's missing hash table callers.
template class THashNode<int>;
template class THashAllocator<int>;
template class THashString<int, 101>;



























TFunctionProfilers::TFunctionProfilers(const TTimerManager*) { }



TFunctionProfilers::~TFunctionProfilers() // NONMATCHING: bytes exact, missing destructor row 45 at +0x18
{






}











void TFunctionProfilers::AdvanceFrame() { }
































void TFunctionProfiler::Start(int) { }
