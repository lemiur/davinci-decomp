// EE startup. The kernel enters with no C runtime or stack.
.extern _InitSys
.extern FlushCache
.extern main
.extern Exit

.ent _start
_start:






























	padduw at, zero, zero
	padduw v0, zero, zero
	padduw v1, zero, zero
	padduw a0, zero, zero
	padduw a1, zero, zero
	padduw a2, zero, zero
	padduw a3, zero, zero
	padduw t0, zero, zero
	padduw t1, zero, zero
	padduw t2, zero, zero
	padduw t3, zero, zero
	padduw t4, zero, zero
	padduw t5, zero, zero
	padduw t6, zero, zero
	padduw t7, zero, zero
	padduw s0, zero, zero
	padduw s1, zero, zero
	padduw s2, zero, zero
	padduw s3, zero, zero
	padduw s4, zero, zero
	padduw s5, zero, zero
	padduw s6, zero, zero
	padduw s7, zero, zero
	padduw t8, zero, zero
	padduw t9, zero, zero

	padduw gp, zero, zero
	padduw sp, zero, zero
	padduw fp, zero, zero
	padduw ra, zero, zero

	mthi zero
	mthi1 zero
	mtlo zero
	mtlo1 zero
	mtsah zero, 0

	mtc1 zero, f0
	mtc1 zero, f1
	mtc1 zero, f2
	mtc1 zero, f3
	mtc1 zero, f4
	mtc1 zero, f5
	mtc1 zero, f6
	mtc1 zero, f7
	mtc1 zero, f8
	mtc1 zero, f9
	mtc1 zero, f10
	mtc1 zero, f11
	mtc1 zero, f12
	mtc1 zero, f13
	mtc1 zero, f14
	mtc1 zero, f15
	mtc1 zero, f16
	mtc1 zero, f17
	mtc1 zero, f18
	mtc1 zero, f19
	mtc1 zero, f20
	mtc1 zero, f21
	mtc1 zero, f22
	mtc1 zero, f23
	mtc1 zero, f24
	mtc1 zero, f25
	mtc1 zero, f26
	mtc1 zero, f27
	mtc1 zero, f28
	mtc1 zero, f29
	mtc1 zero, f30
	mtc1 zero, f31
	adda.s f0, f1
	sync.p
	ctc1 zero, $31





	lui v0, %hi(_fbss)
	lui v1, %hi(_end)
	addiu v0, v0, %lo(_fbss)
	addiu v1, v1, %lo(_end)
ClearBss:
	sq zero, 0(v0)
	nop
	sltu at, v0, v1
	nop
	nop
	bne at, zero, ClearBss
	addiu v0, v0, 16

	// Set up the initial thread.






























































	lui a0, %hi(_gp)
	lui a1, %hi(_stack)
	lui a2, %hi(_stack_size)
	lui a3, %hi(_args)
	lui t0, %hi(_root)
	addiu a0, a0, %lo(_gp)
	addiu a1, a1, %lo(_stack)
	addiu a2, a2, %lo(_stack_size)
	addiu a3, a3, %lo(_args)
	addiu t0, t0, %lo(_root)
	or gp, a0, zero
	addiu v1, zero, 60
	syscall 0
	or sp, v0, zero

	// Initialize the heap.


	lui a0, %hi(_end)
	lui a1, %hi(_heap_size)
	addiu a0, a0, %lo(_end)
	addiu a1, a1, %lo(_heap_size)
	addiu v1, zero, 61
	syscall 0




	jal _InitSys
	nop




	jal FlushCache
	or a0, zero, zero




	ei
	lui v0, %hi(_args)
	addiu v0, v0, %lo(_args)
	lw a0, 0(v0)
	jal main
	addiu a1, v0, 4

	j Exit
	or a0, v0, zero
.end _start

.ent _exit
_exit:



	j Exit
	or a0, zero, zero
.end _exit

.ent _root
_root:

	addiu v1, zero, 35
	syscall 0
.end _root
