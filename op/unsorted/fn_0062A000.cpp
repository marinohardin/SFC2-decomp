// Unit:      unsorted/fn_0062A000.cpp
// Functions: 0x0062aa30 to 0x0062affd, 14 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   sdk-release (harness/units.json)

// MATCH-ONLY: VC6 SP4's inline assembler does not take the 3DNow! instructions, so they are
// encoded here: 0f 0f, the operands, the operation. dst and src are MMX register numbers; the _EAX
// forms read the source operand at [eax + disp].
#define PF_REG( dst, src, op ) \
	__asm _emit 0x0f __asm _emit 0x0f __asm _emit (0xc0 + dst * 8 + src) __asm _emit op
#define PF_EAX( dst, disp, op ) \
	__asm _emit 0x0f __asm _emit 0x0f __asm _emit (0x40 + dst * 8) __asm _emit disp __asm _emit op
#define PF_EAX0( dst, op ) \
	__asm _emit 0x0f __asm _emit 0x0f __asm _emit (dst * 8) __asm _emit op

#define PFADD( dst, src )		PF_REG( dst, src, 0x9e )
#define PFACC( dst, src )		PF_REG( dst, src, 0xae )
#define PFMUL( dst, src )		PF_REG( dst, src, 0xb4 )
#define PFMUL_EAX0( dst )		PF_EAX0( dst, 0xb4 )
#define PFMUL_EAX( dst, disp )	PF_EAX( dst, disp, 0xb4 )
#define FEMMS					__asm _emit 0x0f __asm _emit 0x0e

// MATCH-ONLY: the original body is hand-written 3DNow! assembly, so it is inline assembly here. It
// multiplies two 3x3 matrices of floats, each stored as three rows: result = a * b.
// HYPOTHESIS: the parameters' types; the body reads nine floats at a and b and writes nine at result.
// Unclaimed (STARFLEETOP 0x0062abb7): its 277 bytes are the original's, but /O2 pads the function
// to 288, and in the original the next function follows the ret at once, as an assembler leaves it.
__declspec( naked ) void fn_0062abb7( const float *a, const float *b, float *result )
{
	__asm
	{
		push	ebp
		mov		ebp, esp
		push	edi
		push	eax
		push	ebx
		mov		eax, a
		mov		ebx, b
		mov		edi, result

		// The first two columns of the result, a row to a register: mm1, mm2 and mm3.
		movd	mm0, [eax]
		movq	mm1, [ebx]
		punpckldq	mm0, mm0
		movq	mm2, mm1
		movq	mm3, mm1
		PFMUL( 1, 0 )
		movd	mm0, [eax + 12]
		punpckldq	mm0, mm0
		PFMUL( 2, 0 )
		movd	mm0, [eax + 24]
		punpckldq	mm0, mm0
		PFMUL( 3, 0 )
		movd	mm0, [eax + 4]
		movq	mm4, [ebx + 12]
		punpckldq	mm0, mm0
		movq	mm5, mm4
		movq	mm6, mm4
		PFMUL( 4, 0 )
		movd	mm0, [eax + 16]
		PFADD( 1, 4 )
		punpckldq	mm0, mm0
		PFMUL( 5, 0 )
		movd	mm0, [eax + 28]
		punpckldq	mm0, mm0
		PFADD( 2, 5 )
		PFMUL( 6, 0 )
		PFADD( 3, 6 )
		movd	mm0, [eax + 8]
		movq	mm4, [ebx + 24]
		punpckldq	mm0, mm0
		movq	mm5, mm4
		movq	mm6, mm4
		PFMUL( 4, 0 )
		movd	mm0, [eax + 20]
		punpckldq	mm0, mm0
		PFADD( 1, 4 )
		PFMUL( 5, 0 )
		movd	mm0, [eax + 32]
		punpckldq	mm0, mm0
		PFADD( 2, 5 )
		PFMUL( 6, 0 )
		PFADD( 3, 6 )

		// The third column: rows 0 and 1 in mm4, row 2 in mm6.
		movd	mm5, [ebx + 20]
		movd	mm4, [ebx + 8]
		movd	mm0, [ebx + 32]
		punpckldq	mm4, mm5
		movq	mm5, mm4
		punpckldq	mm0, mm0
		movq	mm6, mm4
		PFMUL_EAX0( 4 )
		PFMUL_EAX( 5, 12 )
		PFMUL_EAX( 6, 24 )
		movd	mm7, [eax + 8]
		PFACC( 4, 5 )
		movd	mm5, [eax + 20]
		PFACC( 6, 6 )
		movq	[edi], mm1
		punpckldq	mm7, mm5
		movq	[edi + 12], mm2
		PFMUL( 7, 0 )
		movq	[edi + 24], mm3
		PFADD( 4, 7 )
		movd	mm7, [eax + 32]
		PFMUL( 7, 0 )
		PFADD( 6, 7 )
		movd	[edi + 8], mm4
		psrlq	mm4, 32
		movd	[edi + 32], mm6
		movd	[edi + 20], mm4
		FEMMS

		pop		ebx
		pop		eax
		pop		edi
		leave
		ret
	}
}
