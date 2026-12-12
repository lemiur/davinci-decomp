#ifndef PS2_LIBSCF_H
#define PS2_LIBSCF_H

#include <libcdvd.h>
extern "C" int sceScfGetLanguage();
extern "C" void sceScfGetLocalTimefromRTC(sceCdCLOCK* clock);

#endif
