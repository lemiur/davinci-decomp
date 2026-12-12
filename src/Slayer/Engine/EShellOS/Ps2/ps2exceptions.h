#ifndef PS2EXCEPTIONS_H
#define PS2EXCEPTIONS_H

void InitDebugExceptionHandler(unsigned int setStackTop);
void DebugAbortHandler(const char* msg);











// GetSP -- Read the stack pointer before scanning for return addresses.
asm int GetSP() // ORIGINAL-ASM
{
	add v0, sp, zero
	jr ra
}

#endif
