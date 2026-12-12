#ifndef STDPLACEMENTNEW_H
#define STDPLACEMENTNEW_H

#include <new>














template <class T, class A1>
inline T* placement_new(void* where, const A1& a1) { return new (where) T(a1); }

#endif
