#pragma once

// MATCH-ONLY: VC6 SP4's inline assembler does not take the 3DNow! instructions, so they are
// encoded here: 0f 0f, the operands, the operation. dst and src are MMX register numbers; the _EAX
// and _EBX forms read the source operand at [eax + disp] and [ebx + disp].

// X86-ASSEMBLY: a port to any other processor must replace this helper.
// Does: Writes one 3DNow! instruction each, as bytes. A register holds two floats side by
//   side. PFADD adds, PFMUL multiplies, PFACC adds the two halves of each operand; PFRCP and
//   PFRSQRT estimate 1 / x and 1 / root of x; PFRSQIT1, PFRCPIT1 and PFRCPIT2 make such an
//   estimate exact to a float; FEMMS ends the use of the registers.
// In: two MMX registers, or one and the memory at eax or ebx.
// Out: the first register holds the result.
// Changes: that register.
// Uses: 3DNow!.
// Replace with: nothing. Only the assembly of unsorted/fn_0062A000.cpp and
//   unsorted/fn_0062B000.cpp uses them; they go away with it.
#define PF_REG( dst, src, op ) \
	__asm _emit 0x0f __asm _emit 0x0f __asm _emit (0xc0 + dst * 8 + src) __asm _emit op
#define PF_EAX( dst, disp, op ) \
	__asm _emit 0x0f __asm _emit 0x0f __asm _emit (0x40 + dst * 8) __asm _emit disp __asm _emit op
#define PF_EAX0( dst, op ) \
	__asm _emit 0x0f __asm _emit 0x0f __asm _emit (dst * 8) __asm _emit op
#define PF_EBX( dst, disp, op ) \
	__asm _emit 0x0f __asm _emit 0x0f __asm _emit (0x43 + dst * 8) __asm _emit disp __asm _emit op
#define PF_EBX0( dst, op ) \
	__asm _emit 0x0f __asm _emit 0x0f __asm _emit (0x03 + dst * 8) __asm _emit op

#define PFADD( dst, src )		PF_REG( dst, src, 0x9e )
#define PFACC( dst, src )		PF_REG( dst, src, 0xae )
#define PFMUL( dst, src )		PF_REG( dst, src, 0xb4 )
#define PFRCP( dst, src )		PF_REG( dst, src, 0x96 )
#define PFRSQRT( dst, src )		PF_REG( dst, src, 0x97 )
#define PFRCPIT1( dst, src )	PF_REG( dst, src, 0xa6 )
#define PFRCPIT2( dst, src )	PF_REG( dst, src, 0xb6 )
#define PFRSQIT1( dst, src )	PF_REG( dst, src, 0xa7 )
#define PFADD_EAX0( dst )		PF_EAX0( dst, 0x9e )
#define PFMUL_EAX0( dst )		PF_EAX0( dst, 0xb4 )
#define PFMUL_EAX( dst, disp )	PF_EAX( dst, disp, 0xb4 )
#define PFMUL_EBX0( dst )		PF_EBX0( dst, 0xb4 )
#define PFMUL_EBX( dst, disp )	PF_EBX( dst, disp, 0xb4 )
#define FEMMS				__asm _emit 0x0f __asm _emit 0x0e
