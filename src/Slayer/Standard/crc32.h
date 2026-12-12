#ifndef CRC32_H
#define CRC32_H

#ifdef __cplusplus
extern "C" {
#endif

unsigned int stricrc32(const char* s);
unsigned int memcrc32(const void* p, unsigned int l);

#ifdef __cplusplus
}
#endif

#endif
