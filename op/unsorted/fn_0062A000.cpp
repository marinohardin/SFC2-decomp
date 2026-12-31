// Unit:      unsorted/fn_0062A000.cpp
// Functions: 0x0062aa30 to 0x0062affd, 14 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   sdk-release (harness/units.json)

#include "unsorted/fn_0062A000_3dnow.h"

// The game's 3D library for processors with AMD's 3DNow! instructions, which work on two floats at
// once (in the MMX registers). It is one object of the SDK, written in assembly; it goes on in
// unsorted/fn_0062B000.cpp. The PF... words are macros of the header above.

// X86-ASSEMBLY: a port to any other processor must replace this function.
// Does: Stores the square root of a number, in low precision: it takes a quick estimate of 1
//   / root and then an estimate of 1 divided by that.
// In: value, a float, and result, the address of a float, on the stack (the normal C
//   convention).
// Out: nothing in a register; the result is written to memory.
// Changes: the MMX registers, which share their place with the x87 floating-point stack; the
//   last instruction (femms) frees them for x87 again. No other register is changed.
// Uses: x86, MMX, 3DNow!.
// Replace with: the square root of a float (sqrtf). The original works with a quick estimate,
//   good to about 4 digits, where ordinary code gives the full 7.
// Evidence: the SDK's own symbol, _M3DK6_LpSqrt: the function list names it from the SDK's
//   library.
// Note: HYPOTHESIS: the types of the parameters, from the floats the body reads and writes.
// Unclaimed (STARFLEETOP 0x0062aa30): 27 bytes in the original, padded to 32 here.
extern "C" __declspec( naked ) void M3DK6_LpSqrt( float value, float *result )
{
	__asm
	{
		push	ebp
		mov		ebp, esp
		push	edi
		movd	mm0, value
		mov		edi, result
		// 1 / root, then 1 divided by that.
		PFRSQRT( 1, 0 )
		PFRCP( 1, 1 )
		movd	[edi], mm1
		FEMMS

		pop		edi
		leave
		ret
	}
}

// X86-ASSEMBLY: a port to any other processor must replace this function.
// Does: Stores 1 divided by the square root of a number, in full float precision: a quick
//   estimate, made better by one step of calculation.
// In: value, a float, and result, the address of a float, on the stack (the normal C
//   convention).
// Out: nothing in a register; the result is written to memory.
// Changes: the MMX registers, which share their place with the x87 floating-point stack; the
//   last instruction (femms) frees them for x87 again. No other register is changed.
// Uses: x86, MMX, 3DNow!.
// Replace with: 1 divided by the square root of a float (1.0f / sqrtf). Nothing in this game
//   reaches it, so a port can also leave it out.
// Evidence: no name found for it. It stands in one object of the SDK, from 0x0062aa30 to
//   0x0062b341, whose functions follow each other without filler.
// Note: HYPOTHESIS: the types of the parameters, from the floats the body reads and writes.
// Unclaimed (STARFLEETOP 0x0062aa4b): 38 bytes in the original, padded to 48 here.
__declspec( naked ) void fn_0062aa4b( float value, float *result )
{
	__asm
	{
		push	ebp
		mov		ebp, esp
		push	edi
		movd	mm0, value
		mov		edi, result
		// The estimate, its square, and the two instructions that make it exact to a float.
		PFRSQRT( 1, 0 )
		movq	mm2, mm1
		PFMUL( 1, 1 )
		PFRSQIT1( 0, 1 )
		PFRCPIT2( 0, 2 )
		movd	[edi], mm0
		FEMMS

		pop		edi
		leave
		ret
	}
}

// X86-ASSEMBLY: a port to any other processor must replace this function.
// Does: Adds two vectors of three floats: result = a + b.
// In: a, b and result, the addresses of three floats each, on the stack (the normal C
//   convention).
// Out: nothing in a register; the result is written to memory.
// Changes: the MMX registers, which share their place with the x87 floating-point stack; the
//   last instruction (femms) frees them for x87 again. No other register is changed.
// Uses: x86, MMX, 3DNow!.
// Replace with: three additions of floats. Nothing in this game reaches it, so a port can
//   also leave it out.
// Evidence: no name found for it. It stands in one object of the SDK, from 0x0062aa30 to
//   0x0062b341, whose functions follow each other without filler.
// Note: HYPOTHESIS: the types of the parameters, from the floats the body reads and writes.
__declspec( naked )
// FUNCTION: STARFLEETOP 0x0062aa71
void fn_0062aa71( const float *a, const float *b, float *result )
{
	__asm
	{
		push	ebp
		mov		ebp, esp
		push	edi
		push	esi
		push	eax
		mov		esi, a
		mov		edi, result
		mov		eax, b
		movq	mm0, [esi]
		movd	mm1, [esi + 8]
		movd	mm3, [eax + 8]
		PFADD_EAX0( 0 )
		PFADD( 1, 3 )
		movq	[edi], mm0
		movd	[edi + 8], mm1
		FEMMS

		pop		eax
		pop		esi
		pop		edi
		leave
		ret
	}
}

// X86-ASSEMBLY: a port to any other processor must replace this function.
// Does: Stores the dot product of two vectors of three floats: a.x * b.x + a.y * b.y + a.z *
//   b.z.
// In: a and b, the addresses of three floats each, and result, the address of one float, on
//   the stack (the normal C convention).
// Out: nothing in a register; the result is written to memory.
// Changes: the MMX registers, which share their place with the x87 floating-point stack; the
//   last instruction (femms) frees them for x87 again. No other register is changed.
// Uses: x86, MMX, 3DNow!.
// Replace with: three multiplications and two additions of floats. Nothing in this game
//   reaches it, so a port can also leave it out.
// Evidence: no name found for it. It stands in one object of the SDK, from 0x0062aa30 to
//   0x0062b341, whose functions follow each other without filler.
// Note: HYPOTHESIS: the types of the parameters, from the floats the body reads and writes.
// Unclaimed (STARFLEETOP 0x0062aaa1): 52 bytes in the original, padded to 64 here.
__declspec( naked ) void fn_0062aaa1( const float *a, const float *b, float *result )
{
	__asm
	{
		push	ebp
		mov		ebp, esp
		push	edi
		push	esi
		push	eax
		mov		esi, a
		mov		edi, result
		mov		eax, b
		movq	mm0, [esi]
		movd	mm1, [esi + 8]
		PFMUL_EAX0( 0 )
		movd	mm2, [eax + 8]
		PFMUL( 1, 2 )
		// x and y together, then z.
		PFACC( 0, 0 )
		PFADD( 0, 1 )
		movd	[edi], mm0
		FEMMS

		pop		eax
		pop		esi
		pop		edi
		leave
		ret
	}
}

// X86-ASSEMBLY: a port to any other processor must replace this function.
// Does: Scales a vector of three floats to length 1: result = v / length of v.
// In: v and result, the addresses of three floats each, on the stack (the normal C
//   convention).
// Out: nothing in a register; the result is written to memory.
// Changes: the MMX registers, which share their place with the x87 floating-point stack; the
//   last instruction (femms) frees them for x87 again. No other register is changed.
// Uses: x86, MMX, 3DNow!.
// Replace with: a division of the three floats by the square root of the sum of their
//   squares. The original works with a quick estimate, good to about 4 digits, where ordinary
//   code gives the full 7. Nothing in this game reaches it, so a port can also leave it out.
// Evidence: no name found for it. It stands in one object of the SDK, from 0x0062aa30 to
//   0x0062b341, whose functions follow each other without filler.
// Note: HYPOTHESIS: the types of the parameters, from the floats the body reads and writes.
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
		// x * x + y * y + z * z, then the estimate of 1 / root of that.
		PFMUL( 0, 0 )
		PFMUL( 1, 1 )
		PFACC( 0, 0 )
		PFADD( 0, 1 )
		PFRSQRT( 0, 0 )
		// Multiply x, y and z by it.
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

// X86-ASSEMBLY: a port to any other processor must replace this function.
// Does: Stores the length of a vector of three floats.
// In: v, the address of three floats, and result, the address of one float, on the stack (the
//   normal C convention).
// Out: nothing in a register; the result is written to memory.
// Changes: the MMX registers, which share their place with the x87 floating-point stack; the
//   last instruction (femms) frees them for x87 again. No other register is changed.
// Uses: x86, MMX, 3DNow!.
// Replace with: the square root of the sum of the squares of the three floats. The original
//   works with a quick estimate, good to about 4 digits, where ordinary code gives the full
//   7. Nothing in this game reaches it, so a port can also leave it out.
// Evidence: no name found for it. It stands in one object of the SDK, from 0x0062aa30 to
//   0x0062b341, whose functions follow each other without filler.
// Note: HYPOTHESIS: the types of the parameters, from the floats the body reads and writes.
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
		// x * x + y * y + z * z.
		PFMUL( 0, 0 )
		PFMUL( 1, 1 )
		PFACC( 0, 0 )
		PFADD( 0, 1 )
		// 1 / root of that, then 1 divided by that.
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

// X86-ASSEMBLY: a port to any other processor must replace this function.
// Does: Multiplies a vector of three floats by a number: result = v * scale.
// In: v, the address of three floats, scale, a float, and result, the address of three
//   floats, on the stack (the normal C convention).
// Out: nothing in a register; the result is written to memory.
// Changes: the MMX registers, which share their place with the x87 floating-point stack; the
//   last instruction (femms) frees them for x87 again. No other register is changed.
// Uses: x86, MMX, 3DNow!.
// Replace with: three multiplications of floats. Nothing in this game reaches it, so a port
//   can also leave it out.
// Evidence: no name found for it. It stands in one object of the SDK, from 0x0062aa30 to
//   0x0062b341, whose functions follow each other without filler.
// Note: HYPOTHESIS: the types of the parameters, from the floats the body reads and writes.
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
		// scale twice side by side, to multiply x and y at once.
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

// X86-ASSEMBLY: a port to any other processor must replace this function.
// Does: Divides a vector of three floats by a number: result = v / divisor. It calculates 1 /
//   divisor once, in full float precision, and multiplies by it.
// In: v, the address of three floats, divisor, a float, and result, the address of three
//   floats, on the stack (the normal C convention).
// Out: nothing in a register; the result is written to memory.
// Changes: the MMX registers, which share their place with the x87 floating-point stack; the
//   last instruction (femms) frees them for x87 again. No other register is changed.
// Uses: x86, MMX, 3DNow!.
// Replace with: three divisions of floats, or one and three multiplications. Nothing in this
//   game reaches it, so a port can also leave it out.
// Evidence: no name found for it. It stands in one object of the SDK, from 0x0062aa30 to
//   0x0062b341, whose functions follow each other without filler.
// Note: HYPOTHESIS: the types of the parameters, from the floats the body reads and writes.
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
		// The estimate of 1 / divisor; the two PFRCPIT steps below make it exact to a float.
		PFRCP( 1, 0 )
		movq	mm2, [esi]
		PFRCPIT1( 0, 1 )
		movd	mm3, [esi + 8]
		PFRCPIT2( 0, 1 )
		punpckldq	mm0, mm0
		// Multiply x, y and z by it.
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

// X86-ASSEMBLY: a port to any other processor must replace this function.
// Does: Multiplies two 3x3 matrices of floats: result = a * b. A matrix is stored row after
//   row.
// In: a, b and result, the addresses of nine floats each, on the stack (the normal C
//   convention).
// Out: nothing in a register; the result is written to memory.
// Changes: the MMX registers, which share their place with the x87 floating-point stack; the
//   last instruction (femms) frees them for x87 again. No other register is changed.
// Uses: x86, MMX, 3DNow!.
// Replace with: a loop: element (row, column) of the result is the sum over k of a(row, k) *
//   b(k, column). Nothing in this game reaches it, so a port can also leave it out.
// Evidence: no name found for it. It stands in one object of the SDK, from 0x0062aa30 to
//   0x0062b341, whose functions follow each other without filler.
// Note: HYPOTHESIS: the types of the parameters, from the floats the body reads and writes.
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

// X86-ASSEMBLY: a port to any other processor must replace this function.
// Does: Multiplies two 4x4 matrices of floats: result = a * b, where result may be a itself.
//   A matrix is stored row after row.
// In: a, b and result, the addresses of 16 floats each, on the stack (the normal C
//   convention).
// Out: nothing in a register; the result is written to memory.
// Changes: the MMX registers, which share their place with the x87 floating-point stack; the
//   last instruction (femms) frees them for x87 again. No other register is changed.
// Uses: x86, MMX, 3DNow!.
// Replace with: a loop: element (row, column) of the result is the sum over k of a(row, k) *
//   b(k, column). Keep the case where result is a.
// Evidence: the SDK's own symbol, _M3DK6_Mat4Mul4x4_4x4: the SDK's ThreeDMult, the same bytes
//   as 0x0069c230, calls that name where the executable calls this address.
// Note: HYPOTHESIS: the types of the parameters, from the floats the body reads and writes.
// Unclaimed (STARFLEETOP 0x0062accc): 249 bytes in the original, padded to 256 here.
extern "C" __declspec( naked ) void M3DK6_Mat4Mul4x4_4x4( const float *a, const float *b, float *result )
{
	__asm
	{
		push	ebp
		mov		ebp, esp
		push	edi
		push	eax
		push	ebx
		push	ecx
		push	edx
		mov		edi, result
		cmp		edi, a
		jne		separate

		// The result overwrites a: a row of a at a time, times the whole of b.
		mov		eax, a
		mov		edx, 4
	next_row:
		movq	mm0, [eax]
		movq	mm2, [eax + 8]
		movq	mm1, mm0
		mov		ebx, b
		punpckldq	mm0, mm1
		movq	mm3, mm2
		punpckhdq	mm1, [eax]
		punpckldq	mm2, mm3
		mov		ecx, 2
		punpckhdq	mm3, [eax + 8]
		add		eax, 16
	next_pair:
		movq	mm4, mm0
		PFMUL_EBX0( 4 )
		movq	mm5, mm1
		PFMUL_EBX( 5, 16 )
		movq	mm6, mm2
		PFMUL_EBX( 6, 32 )
		movq	mm7, mm3
		PFMUL_EBX( 7, 48 )
		PFADD( 4, 5 )
		PFADD( 6, 7 )
		add		ebx, 8
		PFADD( 4, 6 )
		movq	[edi], mm4
		add		edi, 8
		dec		ecx
		jg		next_pair
		dec		edx
		jg		next_row
		FEMMS

		pop		edx
		pop		ecx
		pop		ebx
		pop		eax
		pop		edi
		leave
		ret

		// Two columns of b at a time, times each row of a.
	separate:
		mov		ebx, b
		mov		edx, 2
	next_columns:
		mov		eax, a
		movq	mm0, [ebx]
		movq	mm4, [ebx + 16]
		movq	mm1, mm0
		movq	mm2, [ebx + 32]
		punpckldq	mm0, mm4
		movq	mm5, [ebx + 48]
		punpckhdq	mm1, mm4
		movq	mm3, mm2
		punpckldq	mm2, mm5
		punpckhdq	mm3, mm5
		mov		ecx, 4
	next_product:
		movq	mm4, mm0
		PFMUL_EAX0( 4 )
		movq	mm5, mm1
		PFMUL_EAX0( 5 )
		movq	mm6, mm2
		PFMUL_EAX( 6, 8 )
		movq	mm7, mm3
		PFMUL_EAX( 7, 8 )
		PFACC( 4, 6 )
		PFACC( 5, 7 )
		add		eax, 16
		PFACC( 4, 5 )
		movq	[edi], mm4
		add		edi, 16
		dec		ecx
		jg		next_product
		add		ebx, 8
		sub		edi, 56
		dec		edx
		jg		next_columns
		FEMMS

		pop		edx
		pop		ecx
		pop		ebx
		pop		eax
		pop		edi
		leave
		ret
	}
}

// X86-ASSEMBLY: a port to any other processor must replace this function.
// Does: Multiplies the upper left 3x3 parts of two 4x4 (or 3x4) matrices of floats: result =
//   a * b. The fourth column of the result is left as it was. A matrix is stored row after
//   row.
// In: a, b and result, the addresses of the matrices, whose rows are four floats apart, on
//   the stack (the normal C convention).
// Out: nothing in a register; the result is written to memory.
// Changes: the MMX registers, which share their place with the x87 floating-point stack; the
//   last instruction (femms) frees them for x87 again. No other register is changed.
// Uses: x86, MMX, 3DNow!.
// Replace with: a loop: element (row, column) of the result is the sum over k from 0 to 2 of
//   a(row, k) * b(k, column). Nothing in this game reaches it, so a port can also leave it
//   out.
// Evidence: no name found for it. It stands in one object of the SDK, from 0x0062aa30 to
//   0x0062b341, whose functions follow each other without filler.
// Note: HYPOTHESIS: the types of the parameters, from the floats the body reads and writes.
// Unclaimed (STARFLEETOP 0x0062adc5): 277 bytes in the original, padded to 288 here.
__declspec( naked ) void fn_0062adc5( const float *a, const float *b, float *result )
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
		movd	mm0, [eax + 16]
		punpckldq	mm0, mm0
		PFMUL( 2, 0 )
		movd	mm0, [eax + 32]
		punpckldq	mm0, mm0
		PFMUL( 3, 0 )
		movd	mm0, [eax + 4]
		movq	mm4, [ebx + 16]
		punpckldq	mm0, mm0
		movq	mm5, mm4
		movq	mm6, mm4
		PFMUL( 4, 0 )
		movd	mm0, [eax + 20]
		PFADD( 1, 4 )
		punpckldq	mm0, mm0
		PFMUL( 5, 0 )
		movd	mm0, [eax + 36]
		punpckldq	mm0, mm0
		PFADD( 2, 5 )
		PFMUL( 6, 0 )
		PFADD( 3, 6 )
		movd	mm0, [eax + 8]
		movq	mm4, [ebx + 32]
		punpckldq	mm0, mm0
		movq	mm5, mm4
		movq	mm6, mm4
		PFMUL( 4, 0 )
		movd	mm0, [eax + 24]
		punpckldq	mm0, mm0
		PFADD( 1, 4 )
		PFMUL( 5, 0 )
		movd	mm0, [eax + 40]
		punpckldq	mm0, mm0
		PFADD( 2, 5 )
		PFMUL( 6, 0 )
		PFADD( 3, 6 )

		// The third column: rows 0 and 1 in mm4, row 2 in mm6.
		movd	mm5, [ebx + 24]
		movd	mm4, [ebx + 8]
		movd	mm0, [ebx + 40]
		punpckldq	mm4, mm5
		movq	mm5, mm4
		punpckldq	mm0, mm0
		movq	mm6, mm4
		PFMUL_EAX0( 4 )
		PFMUL_EAX( 5, 16 )
		PFMUL_EAX( 6, 32 )
		movd	mm7, [eax + 8]
		PFACC( 4, 5 )
		movd	mm5, [eax + 24]
		PFACC( 6, 6 )
		movq	[edi], mm1
		punpckldq	mm7, mm5
		movq	[edi + 16], mm2
		PFMUL( 7, 0 )
		movq	[edi + 32], mm3
		PFADD( 4, 7 )
		movd	mm7, [eax + 40]
		PFMUL( 7, 0 )
		PFADD( 6, 7 )
		movd	[edi + 8], mm4
		psrlq	mm4, 32
		movd	[edi + 40], mm6
		movd	[edi + 24], mm4
		FEMMS

		pop		ebx
		pop		eax
		pop		edi
		leave
		ret
	}
}

// X86-ASSEMBLY: a port to any other processor must replace this function.
// Does: Multiplies two 3x4 matrices of floats, each taken to have a last row 0, 0, 0, 1:
//   result = a * b. A matrix is stored row after row.
// In: a, b and result, the addresses of 12 floats each, on the stack (the normal C
//   convention).
// Out: nothing in a register; the result is written to memory.
// Changes: the MMX registers, which share their place with the x87 floating-point stack; the
//   last instruction (femms) frees them for x87 again. No other register is changed.
// Uses: x86, MMX, 3DNow!.
// Replace with: a loop: element (row, column) of the result is the sum over k from 0 to 2 of
//   a(row, k) * b(k, column), plus a(row, 3) in the last column. Nothing in this game reaches
//   it, so a port can also leave it out.
// Evidence: no name found for it. It stands in one object of the SDK, from 0x0062aa30 to
//   0x0062b341, whose functions follow each other without filler.
// Note: HYPOTHESIS: the types of the parameters, from the floats the body reads and writes.
// Unclaimed (STARFLEETOP 0x0062aeda): 130 bytes in the original, padded to 144 here.
__declspec( naked ) void fn_0062aeda( const float *a, const float *b, float *result )
{
	__asm
	{
		push	ebp
		mov		ebp, esp
		push	edi
		push	eax
		push	ebx
		push	ecx
		mov		eax, a
		mov		ebx, b
		mov		edi, result
		mov		ecx, 3
	next_row:
		// Each of the three elements of a row of a twice side by side; its fourth in mm7.
		movq	mm0, [eax]
		movd	mm2, [eax + 8]
		movq	mm1, mm0
		movd	mm7, [eax + 12]
		punpckldq	mm0, mm1
		punpckhdq	mm1, mm1
		punpckldq	mm2, mm2
		psllq	mm7, 32
		movq	mm3, mm0
		PFMUL_EBX0( 0 )
		movq	mm4, mm1
		PFMUL_EBX( 3, 8 )
		movq	mm5, mm2
		PFMUL_EBX( 1, 16 )
		PFMUL_EBX( 4, 24 )
		PFADD( 0, 1 )
		PFMUL_EBX( 2, 32 )
		PFADD( 3, 4 )
		PFMUL_EBX( 5, 40 )
		PFADD( 0, 2 )
		PFADD( 3, 5 )
		PFADD( 3, 7 )
		movq	[edi], mm0
		movq	[edi + 8], mm3
		add		eax, 16
		add		edi, 16
		dec		ecx
		jg		next_row
		FEMMS

		pop		ecx
		pop		ebx
		pop		eax
		pop		edi
		leave
		ret
	}
}

// X86-ASSEMBLY: a port to any other processor must replace this function.
// Does: Multiplies a 3x4 matrix of floats, taken to have a last row 0, 0, 0, 1, by a 4x4
//   matrix: result = a * b. A matrix is stored row after row.
// In: a, the address of 12 floats, b and result, the addresses of 16 floats each, on the
//   stack (the normal C convention).
// Out: nothing in a register; the result is written to memory.
// Changes: the MMX registers, which share their place with the x87 floating-point stack; the
//   last instruction (femms) frees them for x87 again. No other register is changed.
// Uses: x86, MMX, 3DNow!.
// Replace with: a loop, as for two 4x4 matrices, for the first three rows; the last row of
//   the result is the last row of b. Nothing in this game reaches it, so a port can also
//   leave it out.
// Evidence: no name found for it. It stands in one object of the SDK, from 0x0062aa30 to
//   0x0062b341, whose functions follow each other without filler.
// Note: HYPOTHESIS: the types of the parameters, from the floats the body reads and writes.
// Unclaimed (STARFLEETOP 0x0062af5c): 161 bytes in the original, padded to 176 here.
__declspec( naked ) void fn_0062af5c( const float *a, const float *b, float *result )
{
	__asm
	{
		push	ebp
		mov		ebp, esp
		push	edi
		push	eax
		push	ebx
		push	ecx
		mov		eax, a
		mov		ebx, b
		mov		edi, result
		mov		ecx, 3
	next_row:
		// Each of the four elements of a row of a twice side by side.
		movq	mm0, [eax]
		movq	mm2, [eax + 8]
		movq	mm1, mm0
		movq	mm3, mm2
		punpckldq	mm0, mm1
		punpckhdq	mm1, mm1
		punpckldq	mm2, mm3
		punpckhdq	mm3, mm3
		movq	mm4, mm0
		movq	mm5, mm1
		PFMUL_EBX0( 0 )
		movq	mm6, mm2
		PFMUL_EBX( 4, 8 )
		movq	mm7, mm3
		PFMUL_EBX( 1, 16 )
		PFMUL_EBX( 5, 24 )
		PFMUL_EBX( 2, 32 )
		PFADD( 0, 1 )
		PFMUL_EBX( 6, 40 )
		PFADD( 4, 5 )
		PFMUL_EBX( 3, 48 )
		PFMUL_EBX( 7, 56 )
		add		eax, 16
		add		edi, 16
		PFADD( 2, 3 )
		PFADD( 6, 7 )
		PFADD( 0, 2 )
		PFADD( 4, 6 )
		movq	[edi - 16], mm0
		movq	[edi - 8], mm4
		dec		ecx
		jg		next_row

		// The implied last row of a leaves the last row of b.
		movq	mm0, [ebx + 48]
		movq	mm1, [ebx + 56]
		movq	[edi], mm0
		movq	[edi + 8], mm1
		FEMMS

		pop		ecx
		pop		ebx
		pop		eax
		pop		edi
		leave
		ret
	}
}

// X86-ASSEMBLY: a port to any other processor must replace this function.
// Does: Multiplies a 4x4 matrix of floats by a 3x4 matrix taken to have a last row 0, 0, 0,
//   1: result = a * b. A matrix is stored row after row.
// In: a, the address of 16 floats, b, of 12, and result, of 16, on the stack (the normal C
//   convention).
// Out: nothing in a register; the result is written to memory.
// Changes: the MMX registers, which share their place with the x87 floating-point stack; the
//   last instruction (femms) frees them for x87 again. No other register is changed.
// Uses: x86, MMX, 3DNow!.
// Replace with: a loop: element (row, column) of the result is the sum over k from 0 to 2 of
//   a(row, k) * b(k, column), plus a(row, 3) in the last column. Nothing in this game reaches
//   it, so a port can also leave it out.
// Evidence: no name found for it. It stands in one object of the SDK, from 0x0062aa30 to
//   0x0062b341, whose functions follow each other without filler.
// Note: HYPOTHESIS: the types of the parameters, from the floats the body reads and writes.
// Unclaimed (STARFLEETOP 0x0062affd): 130 bytes in the original, padded to 144 here.
__declspec( naked ) void fn_0062affd( const float *a, const float *b, float *result )
{
	__asm
	{
		push	ebp
		mov		ebp, esp
		push	edi
		push	eax
		push	ebx
		push	ecx
		mov		eax, a
		mov		ebx, b
		mov		edi, result
		mov		ecx, 4
	next_row:
		// Each of the three elements of a row of a twice side by side; its fourth in mm7.
		movq	mm0, [eax]
		movd	mm2, [eax + 8]
		movq	mm1, mm0
		movd	mm7, [eax + 12]
		punpckldq	mm0, mm1
		punpckhdq	mm1, mm1
		punpckldq	mm2, mm2
		psllq	mm7, 32
		movq	mm3, mm0
		PFMUL_EBX0( 0 )
		movq	mm4, mm1
		PFMUL_EBX( 3, 8 )
		movq	mm5, mm2
		PFMUL_EBX( 1, 16 )
		PFMUL_EBX( 4, 24 )
		PFADD( 0, 1 )
		PFMUL_EBX( 2, 32 )
		PFADD( 3, 4 )
		PFMUL_EBX( 5, 40 )
		PFADD( 0, 2 )
		PFADD( 3, 5 )
		PFADD( 3, 7 )
		movq	[edi], mm0
		movq	[edi + 8], mm3
		add		eax, 16
		add		edi, 16
		dec		ecx
		jg		next_row
		FEMMS

		pop		ecx
		pop		ebx
		pop		eax
		pop		edi
		leave
		ret
	}
}
