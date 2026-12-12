#ifndef STDASSERT_H
#define STDASSERT_H

#include "StdSimple.h"
#include "StdString.h"




























inline bool Abort(const TString& string)
{




	return IStandard->base.pAbort(*string);
}

#ifndef _DEBUG
inline void _Warning() { }
#define Warning(category, message) _Warning()
#else
#define Warning(category, message) IStandard->base.pWarning(category, *(message))
#endif









#ifndef _DEBUG
inline void _Log() { }
#define Log(message) _Log()
#else
#define Log(message) IStandard->base.pLog(*(message))
#endif

#endif
