#ifndef PS2EXCEPTIONS_H
#define PS2EXCEPTIONS_H

void InitDebugExceptionHandler(unsigned int setStackTop);
void DebugAbortHandler(const char* msg);












asm int GetSP() // ORIGINAL-ASM
{
	add v0, sp, zero
	jr ra
}

#endif
