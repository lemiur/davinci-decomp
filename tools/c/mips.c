/* R5900 (PS2 EE) disassembler: the integer, FPU and the MMI instructions the game code uses. */
#include "dvc.h"

static const char *R[32] = {"zero", "at", "v0", "v1", "a0", "a1", "a2", "a3", "t0", "t1", "t2",
                            "t3",   "t4", "t5", "t6", "t7", "s0", "s1", "s2", "s3", "s4", "s5",
                            "s6",   "s7", "t8", "t9", "k0", "k1", "gp", "sp", "fp", "ra"};

static int sx16(u32 v)
{
	return (v & 0x8000) ? (int)v - 0x10000 : (int)v;
}

/* A branch target: absolute, or ".+0x.." from the function start when base is given. */
static void target_text(u32 pc, u32 base, int simm, char *out, size_t n)
{
	u32 t = pc + 4 + ((u32)simm << 2);
	if (base != NO_BASE)
		snprintf(out, n, ".+0x%x", t - base);
	else
		snprintf(out, n, "%08x", t);
}

void mips_dis(u32 w, u32 pc, u32 base, char *out, size_t n)
{
	u32 op = w >> 26, rs = (w >> 21) & 31, rt = (w >> 16) & 31, rd = (w >> 11) & 31, sa = (w >> 6) & 31;
	u32 fn = w & 63, imm = w & 0xffff;
	int simm = sx16(imm);
	const char *S = R[rs], *T = R[rt], *D = R[rd];
	char br[32];
	target_text(pc, base, simm, br, sizeof br);
	if (w == 0) {
		snprintf(out, n, "nop");
		return;
	}
	switch (op) {
	case 0: {
		static const char *shifts[64] = {[0] = "sll", [2] = "srl", [3] = "sra", [56] = "dsll", [58] = "dsrl",
		                                 [59] = "dsra", [60] = "dsll32", [62] = "dsrl32", [63] = "dsra32"};
		static const char *vshifts[64] = {[4] = "sllv", [6] = "srlv", [7] = "srav", [20] = "dsllv", [22] = "dsrlv",
		                                  [23] = "dsrav"};
		static const char *arith[64] = {[32] = "add", [33] = "addu", [34] = "sub", [35] = "subu", [36] = "and",
		                                 [37] = "or", [38] = "xor", [39] = "nor", [42] = "slt", [43] = "sltu",
		                                 [44] = "dadd", [45] = "daddu", [46] = "dsub", [47] = "dsubu"};
		static const char *muldiv[64] = {[24] = "mult", [25] = "multu", [26] = "div", [27] = "divu"};
		if (shifts[fn])
			snprintf(out, n, "%s %s, %s, %u", shifts[fn], D, T, sa);
		else if (vshifts[fn])
			snprintf(out, n, "%s %s, %s, %s", vshifts[fn], D, T, S);
		else if (arith[fn])
			snprintf(out, n, "%s %s, %s, %s", arith[fn], D, S, T);
		else if (muldiv[fn])
			rd ? snprintf(out, n, "%s %s, %s, %s", muldiv[fn], D, S, T) : snprintf(out, n, "%s %s, %s", muldiv[fn], S, T);
		else if (fn == 8)
			snprintf(out, n, "jr %s", S);
		else if (fn == 9)
			snprintf(out, n, "jalr %s, %s", D, S);
		else if (fn == 10 || fn == 11)
			snprintf(out, n, "%s %s, %s, %s", fn == 10 ? "movz" : "movn", D, S, T);
		else if (fn == 12)
			snprintf(out, n, "syscall");
		else if (fn == 13)
			snprintf(out, n, "break");
		else if (fn == 15)
			snprintf(out, n, "sync");
		else if (fn == 16 || fn == 18)
			snprintf(out, n, "%s %s", fn == 16 ? "mfhi" : "mflo", D);
		else if (fn == 17 || fn == 19)
			snprintf(out, n, "%s %s", fn == 17 ? "mthi" : "mtlo", S);
		else if (fn == 40)
			snprintf(out, n, "mfsa %s", D);
		else if (fn == 41)
			snprintf(out, n, "mtsa %s", S);
		else
			snprintf(out, n, "special.%u %08x", fn, w);
		return;
	}
	case 1: {
		const char *nm = rt == 0 ? "bltz" : rt == 1 ? "bgez" : rt == 2 ? "bltzl" : rt == 3 ? "bgezl" : rt == 16 ? "bltzal" : rt == 17 ? "bgezal" : NULL;
		if (nm)
			snprintf(out, n, "%s %s, %s", nm, S, br);
		else
			snprintf(out, n, "regimm.%u %08x", rt, w);
		return;
	}
	case 2:
	case 3:
		snprintf(out, n, "%s %08x", op == 2 ? "j" : "jal", ((w & 0x3ffffff) << 2) | ((pc + 4) & 0xf0000000));
		return;
	case 4: case 5: case 20: case 21:
		snprintf(out, n, "%s %s, %s, %s", op == 4 ? "beq" : op == 5 ? "bne" : op == 20 ? "beql" : "bnel", S, T, br);
		return;
	case 6: case 7: case 22: case 23:
		snprintf(out, n, "%s %s, %s", op == 6 ? "blez" : op == 7 ? "bgtz" : op == 22 ? "blezl" : "bgtzl", S, br);
		return;
	case 8: case 9: case 10: case 11: case 24: case 25: {
		const char *nm = op == 8 ? "addi" : op == 9 ? "addiu" : op == 10 ? "slti" : op == 11 ? "sltiu" : op == 24 ? "daddi" : "daddiu";
		snprintf(out, n, "%s %s, %s, %d", nm, T, S, simm);
		return;
	}
	case 12: case 13: case 14:
		snprintf(out, n, "%s %s, %s, 0x%x", op == 12 ? "andi" : op == 13 ? "ori" : "xori", T, S, imm);
		return;
	case 15:
		snprintf(out, n, "lui %s, 0x%x", T, imm);
		return;
	case 16:
		if (rs == 0)
			snprintf(out, n, "mfc0 %s, $%u", T, rd);
		else if (rs == 4)
			snprintf(out, n, "mtc0 %s, $%u", T, rd);
		else
			snprintf(out, n, "cop0 %08x", w);
		return;
	case 17: {
		u32 ft = rt, fs = rd, fd = sa;
		if (rs == 0)
			snprintf(out, n, "mfc1 %s, $f%u", T, fs);
		else if (rs == 2)
			snprintf(out, n, "cfc1 %s, $%u", T, fs);
		else if (rs == 4)
			snprintf(out, n, "mtc1 %s, $f%u", T, fs);
		else if (rs == 6)
			snprintf(out, n, "ctc1 %s, $%u", T, fs);
		else if (rs == 8)
			snprintf(out, n, "%s %s", rt == 0 ? "bc1f" : rt == 1 ? "bc1t" : rt == 2 ? "bc1fl" : "bc1tl", br);
		else if (rs == 16) {
			static const char *three[64] = {[0] = "add.s", [1] = "sub.s", [2] = "mul.s", [3] = "div.s",
			                                [40] = "max.s", [41] = "min.s", [22] = "rsqrt.s", [28] = "madd.s",
			                                [29] = "msub.s"};
			static const char *two[64] = {[5] = "abs.s", [6] = "mov.s", [7] = "neg.s", [36] = "cvt.w.s"};
			static const char *acc[64] = {[24] = "adda.s", [25] = "suba.s", [26] = "mula.s", [30] = "madda.s",
			                              [31] = "msuba.s"};
			static const char *cmp[64] = {[48] = "c.f.s", [50] = "c.eq.s", [52] = "c.lt.s", [54] = "c.le.s"};
			if (three[fn])
				snprintf(out, n, "%s $f%u, $f%u, $f%u", three[fn], fd, fs, ft);
			else if (fn == 4)
				snprintf(out, n, "sqrt.s $f%u, $f%u", fd, ft);
			else if (two[fn])
				snprintf(out, n, "%s $f%u, $f%u", two[fn], fd, fs);
			else if (acc[fn])
				snprintf(out, n, "%s $f%u, $f%u", acc[fn], fs, ft);
			else if (cmp[fn])
				snprintf(out, n, "%s $f%u, $f%u", cmp[fn], fs, ft);
			else
				snprintf(out, n, "cop1.s.%u %08x", fn, w);
		} else if (rs == 20 && fn == 32)
			snprintf(out, n, "cvt.s.w $f%u, $f%u", fd, fs);
		else
			snprintf(out, n, "cop1 %08x", w);
		return;
	}
	case 18:
		snprintf(out, n, "cop2 %08x", w);
		return;
	case 28: {
		static const char *mmi[64] = {[0] = "madd", [1] = "maddu", [4] = "plzcw", [16] = "mfhi1", [17] = "mthi1",
		                              [18] = "mflo1", [19] = "mtlo1", [24] = "mult1", [25] = "multu1",
		                              [26] = "div1", [27] = "divu1", [32] = "madd1", [33] = "maddu1"};
		const char *group = fn == 8 ? "mmi0" : fn == 40 ? "mmi1" : fn == 9 ? "mmi2" : fn == 41 ? "mmi3" : NULL;
		if (mmi[fn])
			snprintf(out, n, "%s %s, %s, %s", mmi[fn], D, S, T);
		else if (group) {
			const char *nm = NULL;
			if (fn == 41 && sa == 18) nm = "por";
			else if (fn == 41 && sa == 19) nm = "pnor";
			else if (fn == 9 && sa == 14) nm = "pcpyld";
			else if (fn == 41 && sa == 14) nm = "pcpyud";
			else if (fn == 8 && sa == 18) nm = "pextlw";
			else if (fn == 9 && sa == 8) nm = "pmfhi";
			else if (fn == 9 && sa == 9) nm = "pmflo";
			else if (fn == 41 && sa == 8) nm = "pmthi";
			else if (fn == 41 && sa == 9) nm = "pmtlo";
			else if (fn == 9 && sa == 18) nm = "pand";
			else if (fn == 40 && sa == 24) nm = "paddub";
			if (nm)
				snprintf(out, n, "%s %s, %s, %s", nm, D, S, T);
			else
				snprintf(out, n, "%s.%u %s, %s, %s", group, sa, D, S, T);
		} else
			snprintf(out, n, "mmi.%u %08x", fn, w);
		return;
	}
	case 49: case 57:
		snprintf(out, n, "%s $f%u, %d(%s)", op == 49 ? "lwc1" : "swc1", rt, simm, S);
		return;
	case 54: case 62:
		snprintf(out, n, "%s $vf%u, %d(%s)", op == 54 ? "lqc2" : "sqc2", rt, simm, S);
		return;
	default: {
		static const char *mem[64] = {[26] = "ldl", [27] = "ldr", [30] = "lq", [31] = "sq", [32] = "lb", [33] = "lh",
		                              [34] = "lwl", [35] = "lw", [36] = "lbu", [37] = "lhu", [38] = "lwr",
		                              [39] = "lwu", [40] = "sb", [41] = "sh", [42] = "swl", [43] = "sw",
		                              [44] = "sdl", [45] = "sdr", [46] = "swr", [47] = "cache", [55] = "ld",
		                              [63] = "sd"};
		if (mem[op])
			snprintf(out, n, "%s %s, %d(%s)", mem[op], T, simm, S);
		else
			snprintf(out, n, "op%u %08x", op, w);
		return;
	}
	}
}
