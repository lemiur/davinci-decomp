#ifndef PS2_IOP_H
#define PS2_IOP_H

bool IOPLoadModules();
int IOP_Setup();
void IopMemory_Init();
void* IopMemory_Alloc(unsigned int nBytes);
void IopMemory_Release(void* pointer);

#endif
