// Unit:      unsorted/fn_0062A000.cpp
// Functions: 0x0062aa30 to 0x0062affd, 14 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   sdk-release (harness/units.json)

#include "unsorted/fn_0062A000_3dnow.h"

// MATCH-ONLY: the original body is hand-written 3DNow! assembly, so it is inline assembly here.
// Scales the vector v of three floats to unit length.
// HYPOTHESIS: the parameters' types, from the floats the body reads and writes.
// Unclaimed (STARFLEETOP 0x0062aad5): the instructions are the original's 65 bytes, but /O2 pads
// the function to 80, and in the original the next function follows the ret at once.
__declspec( naked ) void fn_0062aad5( const float *v, float *result )
{
	__asm
	{
		push	ebp
		mov		ebp, esp
		push	edi
		push	esi
		mov		esi, v
		mov		edi, result
		movq	mm0, [esi]
		movd	mm1, [esi + 8]
		movq	mm2, mm0
		movq	mm3, mm1
		PFMUL( 0, 0 )
		PFMUL( 1, 1 )
		PFACC( 0, 0 )
		PFADD( 0, 1 )
		PFRSQRT( 0, 0 )
		PFMUL( 2, 0 )
		PFMUL( 3, 0 )
		movq	[edi], mm2
		movd	[edi + 8], mm3
		FEMMS

		pop		esi
		pop		edi
		leave
		ret
	}
}

// MATCH-ONLY: the original body is hand-written 3DNow! assembly, so it is inline assembly here.
// Stores the length of the vector v of three floats.
// HYPOTHESIS: the parameters' types, from the floats the body reads and writes.
// Unclaimed (STARFLEETOP 0x0062ab16): 57 bytes in the original, padded to 64 here.
__declspec( naked ) void fn_0062ab16( const float *v, float *result )
{
	__asm
	{
		push	ebp
		mov		ebp, esp
		push	edi
		push	esi
		mov		esi, v
		mov		edi, result
		movq	mm0, [esi]
		movd	mm1, [esi + 8]
		movq	mm2, mm0
		movq	mm3, mm1
		PFMUL( 0, 0 )
		PFMUL( 1, 1 )
		PFACC( 0, 0 )
		PFADD( 0, 1 )
		PFRSQRT( 0, 0 )
		PFRCP( 0, 0 )
		movd	[edi], mm0
		FEMMS

		pop		esi
		pop		edi
		leave
		ret
	}
}

// MATCH-ONLY: the original body is hand-written 3DNow! assembly, so it is inline assembly here.
// Multiplies the vector v of three floats by scale.
// HYPOTHESIS: the parameters' types, from the floats the body reads and writes.
// Unclaimed (STARFLEETOP 0x0062ab4f): 46 bytes in the original, padded to 48 here.
__declspec( naked ) void fn_0062ab4f( const float *v, float scale, float *result )
{
	__asm
	{
		push	ebp
		mov		ebp, esp
		push	edi
		push	esi
		mov		esi, v
		mov		edi, result
		movd	mm0, scale
		movq	mm1, [esi]
		punpckldq	mm0, mm0
		movd	mm2, [esi + 8]
		PFMUL( 1, 0 )
		PFMUL( 2, 0 )
		movq	[edi], mm1
		movd	[edi + 8], mm2
		FEMMS

		pop		esi
		pop		edi
		leave
		ret
	}
}

// MATCH-ONLY: the original body is hand-written 3DNow! assembly, so it is inline assembly here.
// Divides the vector v of three floats by divisor.
// HYPOTHESIS: the parameters' types, from the floats the body reads and writes.
// Unclaimed (STARFLEETOP 0x0062ab7d): 58 bytes in the original, padded to 64 here.
__declspec( naked ) void fn_0062ab7d( const float *v, float divisor, float *result )
{
	__asm
	{
		push	ebp
		mov		ebp, esp
		push	edi
		push	esi
		movd	mm0, divisor
		mov		esi, v
		mov		edi, result
		PFRCP( 1, 0 )
		movq	mm2, [esi]
		PFRCPIT1( 0, 1 )
		movd	mm3, [esi + 8]
		PFRCPIT2( 0, 1 )
		punpckldq	mm0, mm0
		PFMUL( 2, 0 )
		PFMUL( 3, 0 )
		movq	[edi], mm2
		movd	[edi + 8], mm3
		FEMMS

		pop		esi
		pop		edi
		leave
		ret
	}
}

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
