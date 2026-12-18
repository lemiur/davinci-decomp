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



// Dead-stripped from the link. SHH has it here, and retail's object emits THashString<int, 101>'s destructor (through the vtable this constructor references) at this point; the initialisers are SHH's, unchecked by any bytes.
TFunctionProfiler::TFunctionProfiler() : m_active(false), m_frozen(false), m_beginMs(0), m_totalTime(0.0f), m_curFrame(0), m_maxTimedFrames(0), m_nextEntry(0)
{
}

























void TFunctionProfiler::Start(int) { }
