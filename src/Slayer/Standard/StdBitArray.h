#ifndef STDBITARRAY_H
#define STDBITARRAY_H

unsigned int GetBits(const unsigned char* pBits, int bitOffs, int bitLength);
void SetBits(unsigned char* pBits, int bitOffs, int bitLength, unsigned int value);

#endif
