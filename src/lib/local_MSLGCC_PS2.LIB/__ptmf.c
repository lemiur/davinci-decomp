// Member-function pointer ABI.
// flags: -lang=c
typedef struct
{
	int thisDelta;
	int virtualOffset;
	union
	{
		void (*function)(void);
		int tableOffset;
	} target;
} MemberFunction;

int __ptmf_test(const MemberFunction* member)
{
	int bits = member->thisDelta | member->virtualOffset;
	bits |= member->target.tableOffset;
	return bits != 0;
}

// The caller passes the descriptor in t9 and the original arguments in place.
asm void __ptmf_scall(void) // ORIGINAL-ASM
{
	lw at, 0(t9)
	lw t8, 4(t9)
	lw t9, 8(t9)
	bltz t8, dispatch
	addu a0, a0, at
	addu t9, a0, t9
	lw t9, 0(t9)
	nop
	addu t9, t9, t8
	lw t9, 0(t9)
	nop
dispatch:
	jr t9
	nop
}
