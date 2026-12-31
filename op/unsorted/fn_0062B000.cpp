#include "unsorted/fn_0062A000_3dnow.h"

// X86-ASSEMBLY: a port to any other processor must replace this function.
// Does: Moves the origin of a 3x4 matrix of floats: multiplies it by the point (x, y, z, 1)
//   and stores the three results in its own last column. A matrix is stored row after row.
// In: matrix, the address of 12 floats, and x, y and z, three floats, on the stack (the
//   normal C convention).
// Out: nothing in a register; the result is written to memory.
// Changes: the MMX registers, which share their place with the x87 floating-point stack; the
//   last instruction (femms) frees them for x87 again. No other register is changed.
// Uses: x86, MMX, 3DNow!.
// Replace with: for each of the three rows m: m[3] = m[0] * x + m[1] * y + m[2] * z + m[3].
//   Nothing in this game reaches it, so a port can also leave it out.
// Evidence: no name found for it. It stands in one object of the SDK, from 0x0062aa30 to
//   0x0062b341, whose functions follow each other without filler.
// Note: HYPOTHESIS: the types of the parameters, from the floats the body reads and writes.
// Unclaimed (STARFLEETOP 0x0062b07f): the instructions are the original's 119 bytes, but /O2 pads
// the function to 128, and in the original the next function follows the ret at once.
__declspec( naked ) void fn_0062b07f( float *matrix, float x, float y, float z )
{
	__asm
	{
		push	ebp
		mov		ebp, esp
		push	edi
		push	eax
		push	edx
		// 0x3f800000 is the float 1.0: mm0 = x and y, mm1 = z and 1.
		mov		edx, 0x3f800000
		movd	mm0, x
		movd	mm2, y
		movd	mm3, edx
		movd	mm1, z
		mov		eax, matrix
		punpckldq	mm0, mm2
		punpckldq	mm1, mm3
		// Each row times (x, y, z, 1); then the sums.
		movq	mm2, mm0
		PFMUL_EAX0( 0 )
		movq	mm3, mm1
		PFMUL_EAX( 1, 8 )
		movq	mm4, mm2
		PFMUL_EAX( 2, 16 )
		movq	mm5, mm3
		PFMUL_EAX( 3, 24 )
		PFACC( 0, 1 )
		PFMUL_EAX( 4, 32 )
		PFACC( 2, 3 )
		PFMUL_EAX( 5, 40 )
		PFACC( 4, 5 )
		PFACC( 0, 2 )
		PFACC( 4, 4 )
		movd	[eax + 12], mm0
		psrlq	mm0, 32
		movd	[eax + 28], mm0
		movd	[eax + 44], mm4
		FEMMS

		pop		edx
		pop		eax
		pop		edi
		leave
		ret
	}
}

// X86-ASSEMBLY: a port to any other processor must replace this function.
// Does: Moves the origin of a 4x4 matrix of floats: multiplies it by the point (x, y, z, 1)
//   and stores the four results in its own last column. A matrix is stored row after row.
// In: matrix, the address of 16 floats, and x, y and z, three floats, on the stack (the
//   normal C convention).
// Out: nothing in a register; the result is written to memory.
// Changes: the MMX registers, which share their place with the x87 floating-point stack; the
//   last instruction (femms) frees them for x87 again. No other register is changed.
// Uses: x86, MMX, 3DNow!.
// Replace with: for each of the four rows m: m[3] = m[0] * x + m[1] * y + m[2] * z + m[3].
//   Nothing in this game reaches it, so a port can also leave it out.
// Evidence: no name found for it. It stands in one object of the SDK, from 0x0062aa30 to
//   0x0062b341, whose functions follow each other without filler.
// Note: HYPOTHESIS: the types of the parameters, from the floats the body reads and writes.
// Unclaimed (STARFLEETOP 0x0062b0f6): 147 bytes in the original, padded to 160 here.
__declspec( naked ) void fn_0062b0f6( float *matrix, float x, float y, float z )
{
	__asm
	{
		push	ebp
		mov		ebp, esp
		push	edi
		push	eax
		push	edx
		// 0x3f800000 is the float 1.0: mm0 = x and y, mm1 = z and 1.
		mov		edx, 0x3f800000
		movd	mm0, x
		movd	mm2, y
		movd	mm3, edx
		movd	mm1, z
		mov		eax, matrix
		punpckldq	mm0, mm2
		punpckldq	mm1, mm3
		// Each row times (x, y, z, 1); then the sums.
		movq	mm2, mm0
		PFMUL_EAX0( 0 )
		movq	mm3, mm1
		PFMUL_EAX( 1, 8 )
		movq	mm4, mm2
		PFMUL_EAX( 2, 16 )
		movq	mm5, mm3
		PFMUL_EAX( 3, 24 )
		movq	mm6, mm4
		PFMUL_EAX( 4, 32 )
		movq	mm7, mm5
		PFMUL_EAX( 5, 40 )
		PFMUL_EAX( 6, 48 )
		PFACC( 0, 1 )
		PFMUL_EAX( 7, 56 )
		PFACC( 2, 3 )
		PFACC( 4, 5 )
		PFACC( 6, 7 )
		PFACC( 0, 2 )
		PFACC( 4, 6 )
		movd	[eax + 12], mm0
		psrlq	mm0, 32
		movd	[eax + 44], mm4
		psrlq	mm4, 32
		movd	[eax + 28], mm0
		movd	[eax + 60], mm4
		FEMMS

		pop		edx
		pop		eax
		pop		edi
		leave
		ret
	}
}

// X86-ASSEMBLY: a port to any other processor must replace this function.
// Does: Transforms a point by a 3x4 matrix of floats: result = matrix * (v, 1). A matrix is
//   stored row after row.
// In: matrix, the address of 12 floats, v and result, the addresses of three floats each, on
//   the stack (the normal C convention).
// Out: nothing in a register; the result is written to memory.
// Changes: the MMX registers, which share their place with the x87 floating-point stack; the
//   last instruction (femms) frees them for x87 again. No other register is changed.
// Uses: x86, MMX, 3DNow!.
// Replace with: for each of the three rows m: result = m[0] * v.x + m[1] * v.y + m[2] * v.z +
//   m[3]. Read v whole before writing. Nothing in this game reaches it, so a port can also
//   leave it out.
// Evidence: no name found for it. It stands in one object of the SDK, from 0x0062aa30 to
//   0x0062b341, whose functions follow each other without filler.
// Note: HYPOTHESIS: the types of the parameters, from the floats the body reads and writes.
// Unclaimed (STARFLEETOP 0x0062b189): 110 bytes in the original, padded to 112 here.
__declspec( naked ) void fn_0062b189( const float *matrix, const float *v, float *result )
{
	__asm
	{
		push	ebp
		mov		ebp, esp
		push	edi
		push	eax
		push	ebx
		push	edx
		// 0x3f800000 is the float 1.0, the fourth element of v.
		mov		edx, 0x3f800000
		mov		eax, matrix
		mov		ebx, v
		mov		edi, result
		movd	mm3, edx
		movq	mm0, [ebx]
		movd	mm1, [ebx + 8]
		punpckldq	mm1, mm3
		// Each row times (x, y, z, 1); then the sums.
		movq	mm2, mm0
		PFMUL_EAX0( 0 )
		movq	mm3, mm1
		PFMUL_EAX( 1, 8 )
		movq	mm4, mm2
		PFMUL_EAX( 2, 16 )
		movq	mm5, mm3
		PFMUL_EAX( 3, 24 )
		PFACC( 0, 1 )
		PFMUL_EAX( 4, 32 )
		PFACC( 2, 3 )
		PFMUL_EAX( 5, 40 )
		PFACC( 4, 5 )
		PFACC( 0, 2 )
		PFACC( 4, 4 )
		movq	[edi], mm0
		movd	[edi + 8], mm4
		FEMMS

		pop		edx
		pop		ebx
		pop		eax
		pop		edi
		leave
		ret
	}
}

// X86-ASSEMBLY: a port to any other processor must replace this function.
// Does: Transforms a point by a 4x4 matrix of floats; the result has four floats: result =
//   matrix * (v, 1). Only three floats of v are read; the fourth is taken as 1. A matrix is
//   stored row after row.
// In: matrix, the address of 16 floats, v, of three, and result, of four, on the stack (the
//   normal C convention).
// Out: nothing in a register; the result is written to memory.
// Changes: the MMX registers, which share their place with the x87 floating-point stack; the
//   last instruction (femms) frees them for x87 again. No other register is changed.
// Uses: x86, MMX, 3DNow!.
// Replace with: for each of the four rows m: result = m[0] * v.x + m[1] * v.y + m[2] * v.z +
//   m[3]. Read v whole before writing.
// Evidence: the SDK's own symbol, _M3DK6_Mat4TransformVec4: the SDK's constructor of its
//   table of 3D functions, the same bytes as 0x0069ae90, stores that name where the
//   executable stores this address (0x0069af6b).
// Note: HYPOTHESIS: the types of the parameters, from the floats the body reads and writes.
// Unclaimed (STARFLEETOP 0x0062b1f7): 130 bytes in the original, padded to 144 here.
extern "C" __declspec( naked ) void M3DK6_Mat4TransformVec4( const float *matrix, const float *v, float *result )
{
	__asm
	{
		push	ebp
		mov		ebp, esp
		push	edi
		push	eax
		push	ebx
		push	edx
		// 0x3f800000 is the float 1.0, the fourth element of v.
		mov		edx, 0x3f800000
		mov		eax, matrix
		mov		ebx, v
		mov		edi, result
		movd	mm3, edx
		movq	mm0, [ebx]
		movd	mm1, [ebx + 8]
		punpckldq	mm1, mm3
		// Each row times (x, y, z, 1); then the sums.
		movq	mm2, mm0
		PFMUL_EAX0( 0 )
		movq	mm3, mm1
		PFMUL_EAX( 1, 8 )
		movq	mm4, mm2
		PFMUL_EAX( 2, 16 )
		movq	mm5, mm3
		PFMUL_EAX( 3, 24 )
		movq	mm6, mm4
		PFMUL_EAX( 4, 32 )
		movq	mm7, mm5
		PFMUL_EAX( 5, 40 )
		PFMUL_EAX( 6, 48 )
		PFACC( 0, 1 )
		PFMUL_EAX( 7, 56 )
		PFACC( 2, 3 )
		PFACC( 4, 5 )
		PFACC( 6, 7 )
		PFACC( 0, 2 )
		PFACC( 4, 6 )
		movq	[edi], mm0
		movq	[edi + 8], mm4
		FEMMS

		pop		edx
		pop		ebx
		pop		eax
		pop		edi
		leave
		ret
	}
}

// X86-ASSEMBLY: a port to any other processor must replace this function.
// Does: Transforms a direction by the 3x3 part of a matrix of floats whose rows are four
//   floats apart: result = matrix * v. The fourth column takes no part. A matrix is stored
//   row after row.
// In: matrix, the address of the matrix, v and result, the addresses of three floats each, on
//   the stack (the normal C convention).
// Out: nothing in a register; the result is written to memory.
// Changes: the MMX registers, which share their place with the x87 floating-point stack; the
//   last instruction (femms) frees them for x87 again. No other register is changed.
// Uses: x86, MMX, 3DNow!.
// Replace with: for each of the three rows m: result = m[0] * v.x + m[1] * v.y + m[2] * v.z.
//   Read v whole before writing. Nothing in this game reaches it, so a port can also leave it
//   out.
// Evidence: no name found for it. It stands in one object of the SDK, from 0x0062aa30 to
//   0x0062b341, whose functions follow each other without filler.
// Note: HYPOTHESIS: the types of the parameters, from the floats the body reads and writes.
// Unclaimed (STARFLEETOP 0x0062b279): 97 bytes in the original, padded to 112 here.
__declspec( naked ) void fn_0062b279( const float *matrix, const float *v, float *result )
{
	__asm
	{
		push	ebp
		mov		ebp, esp
		push	edi
		push	eax
		push	ebx
		mov		eax, matrix
		mov		ebx, v
		mov		edi, result
		movq	mm0, [ebx]
		movd	mm1, [ebx + 8]
		// Each row times (x, y, z, 0); then the sums.
		movq	mm2, mm0
		PFMUL_EAX0( 0 )
		movq	mm3, mm1
		PFMUL_EAX( 1, 8 )
		movq	mm4, mm2
		PFMUL_EAX( 2, 16 )
		movq	mm5, mm3
		PFMUL_EAX( 3, 24 )
		PFACC( 0, 1 )
		PFMUL_EAX( 4, 32 )
		PFACC( 2, 3 )
		PFMUL_EAX( 5, 40 )
		PFACC( 4, 5 )
		PFACC( 0, 2 )
		PFACC( 4, 4 )
		movq	[edi], mm0
		movd	[edi + 8], mm4
		FEMMS

		pop		ebx
		pop		eax
		pop		edi
		leave
		ret
	}
}

// X86-ASSEMBLY: a port to any other processor must replace this function.
// Does: Transforms a direction by the 3x3 part of a matrix of floats with rows and columns
//   exchanged, which for a pure rotation is the reverse of it: result = v * matrix. A matrix
//   is stored row after row.
// In: matrix, the address of a matrix whose rows are four floats apart, v and result, the
//   addresses of three floats each, on the stack (the normal C convention).
// Out: nothing in a register; the result is written to memory.
// Changes: the MMX registers, which share their place with the x87 floating-point stack; the
//   last instruction (femms) frees them for x87 again. No other register is changed.
// Uses: x86, MMX, 3DNow!.
// Replace with: for each of the three columns c: result = v.x * m(0, c) + v.y * m(1, c) + v.z
//   * m(2, c). Read v whole before writing.
// Evidence: the SDK's own symbol, _M3DK6_Mat4InvTransform3x3Vec3: the SDK's constructor of
//   its table of 3D functions, the same bytes as 0x0069ae90, stores that name where the
//   executable stores this address (0x0069af61).
// Note: HYPOTHESIS: the types of the parameters, from the floats the body reads and writes.
// Short of exact only after the ret: the harness counts the original's filler up to the next
// function, which the rebuilt copy does not have. The 104 bytes of instructions are the original's.
extern "C" __declspec( naked )
// FUNCTION: STARFLEETOP 0x0062b2da
void M3DK6_Mat4InvTransform3x3Vec3( const float *matrix, const float *v, float *result )
{
	__asm
	{
		push	ebp
		mov		ebp, esp
		push	edi
		push	eax
		push	ebx
		mov		eax, matrix
		mov		ebx, v
		mov		edi, result
		movq	mm0, [ebx]
		movd	mm1, [ebx + 8]
		movq	mm2, mm0
		movq	mm3, mm0
		movq	mm4, mm1
		// The first two columns: x * row 0 + y * row 1 + z * row 2.
		punpckldq	mm2, mm0
		PFMUL_EAX0( 2 )
		punpckhdq	mm3, mm0
		PFMUL_EAX( 3, 16 )
		punpckldq	mm4, mm4
		PFMUL_EAX( 4, 32 )
		// The third column.
		movd	mm6, [eax + 8]
		movd	mm7, [eax + 40]
		PFADD( 2, 3 )
		punpckldq	mm6, [eax + 24]
		PFMUL( 1, 7 )
		PFMUL( 0, 6 )
		PFADD( 2, 4 )
		PFACC( 0, 0 )
		PFADD( 0, 1 )
		movq	[edi], mm2
		movd	[edi + 8], mm0
		FEMMS

		pop		ebx
		pop		eax
		pop		edi
		leave
		ret
	}
}

// X86-ASSEMBLY: a port to any other processor must replace this function.
// Does: Compares two strings, two characters a turn.
// In: string1 and string2, two strings ended by a zero byte, on the stack (the normal C
//   convention).
// Out: eax is 1 if they are the same, 0 if not.
// Changes: eax, ecx, edx and the flags, as any C function may.
// Uses: x86.
// Replace with: strcmp(string1, string2) == 0. Only CPU_Identify calls it.
// Evidence: the SDK's own symbol, _CPU_CmpStrings.
// FUNCTION: STARFLEETOP 0x0062b350
extern "C" int CPU_CmpStrings(const char* string1, const char* string2)
{
    int result;

    __asm
    {
        mov edi, string1
        mov esi, string2
        mov ebx, 0
    compare:
        mov al, [esi]
        add edi, 2
        mov ah, [esi + 1]
        add esi, 2
        cmp al, [edi - 2]
        jne done
        cmp al, 0
        je equal
        cmp ah, [edi - 1]
        jne done
        cmp ah, 0
        jne compare
    equal:
        add ebx, 1
    done:
        mov result, ebx
    }

    return result;
}

#include <stdlib.h>

// HYPOTHESIS: short of exact because the original was compiled without optimisation: it keeps every
// variable in its frame and loads it again for each use. The volatile variables imitate that.
// HYPOTHESIS: the temporary vendor buffer comes from calloc at 0x0072ef40.

// X86-ASSEMBLY: a port to any other processor must replace this function.
// Does: Asks the processor what it is: its maker, family, model and stepping, and which extra
//   instructions it has. The game asks twice, at 0x0040cdd8 and 0x0069af42, and uses only the
//   answer about 3DNow!, to choose between two versions of a few 3D functions.
// In: vendor, room for 13 characters, or 0; family, cpuModel and stepping, the addresses of
//   three numbers, each of which may be 0; name, not used: on the stack (the normal C
//   convention).
// Out: eax is a sum of flags: 1 the processor can identify itself (the CPUID instruction), 2
//   it is by Intel, 4 by AMD, 0x100 it has MMX, 0x200 3DNow!, 0x400 SSE. vendor gets the name
//   of the maker; the three numbers are written only for Intel and AMD.
// Changes: eax, ecx, edx and the flags, as any C function may.
// Uses: x86.
// Replace with: a function that asks no questions: write zeros to the numbers that have an
//   address and an empty string to vendor, and return 0, "nothing special". The game then
//   never calls any of the 3DNow! functions in unsorted/fn_0062A000.cpp and
//   unsorted/fn_0062B000.cpp.
// Evidence: the SDK's own symbol, _CPU_Identify.
// FUNCTION: STARFLEETOP 0x0062b390
extern "C" int CPU_Identify(char* vendor, int* family, int* cpuModel, int* stepping, char* name)
{
    // MATCH-ONLY: CPU_Identify reloads the flags and vendor state from its frame.
    // VC6 otherwise retains the buffer in esi and tests the vendor mask in eax.
    volatile int features = 0;
    unsigned int maxLeaf;
    char* volatile idString;
    volatile int vendorKind;

    // The original saves the flags in ebx but compares against ecx.
    // Change bit 21 of the flags and see whether it stays changed: only then is there CPUID.
    __asm
    {
        pushfd
        pop eax
        mov ebx, eax
        xor eax, 00200000h
        push eax
        popfd
        pushfd
        pop eax
        cmp eax, ecx
        je checked
        or features, 1
    checked:
    }
    if (!features)
        return features;

    idString = vendor ? vendor : (char*)calloc(13, 1);
    if (!idString)
        return features;

    // CPUID, question 0: the highest question it answers, and 12 letters naming the maker.
    __asm
    {
        mov edi, idString
        mov eax, 0
        cpuid
        mov maxLeaf, eax
        mov [edi], ebx
        mov [edi + 4], edx
        mov [edi + 8], ecx
        mov byte ptr [edi + 12], 0
    }

    if (CPU_CmpStrings(idString, "GenuineIntel"))
        features |= 2;
    if (CPU_CmpStrings(idString, "AuthenticAMD"))
        features |= 4;
    if (!vendor)
        free(idString);

    vendorKind = features & 6;
    if (vendorKind == 2)
    {
        __asm
        {
            // CPUID, question 1: stepping, model and family, four bits each, from the lowest bit up;
            // and the extra instructions, a bit each.
            mov eax, 1
            cpuid
            mov edi, family
            cmp edi, 0
            je intelModel
            mov ebx, eax
            shr ebx, 8
            and ebx, 15
            mov [edi], ebx
        intelModel:
            mov edi, cpuModel
            cmp edi, 0
            je intelStepping
            mov ebx, eax
            shr ebx, 4
            and ebx, 15
            mov [edi], ebx
        intelStepping:
            mov edi, stepping
            cmp edi, 0
            je intelMMX
            mov ebx, eax
            and ebx, 15
            mov [edi], ebx
        intelMMX:
            // Bit 23: MMX.
            test edx, 00800000h
            je intelExtended
            or features, 100h
        intelExtended:
            // Bit 25: SSE.
            test edx, 02000000h
            je intelDone
            or features, 400h
        intelDone:
        }
    }
    else if (vendorKind == 4)
    {
        __asm
        {
            // CPUID, question 1: stepping, model and family, four bits each, from the lowest bit up;
            // and the extra instructions, a bit each.
            mov eax, 1
            cpuid
            mov edi, family
            cmp edi, 0
            je amdModel
            mov ebx, eax
            shr ebx, 8
            and ebx, 15
            mov [edi], ebx
        amdModel:
            mov edi, cpuModel
            cmp edi, 0
            je amdStepping
            mov ebx, eax
            shr ebx, 4
            and ebx, 15
            mov [edi], ebx
        amdStepping:
            mov edi, stepping
            cmp edi, 0
            je amdMMX
            mov ebx, eax
            and ebx, 15
            mov [edi], ebx
        amdMMX:
            // Bit 23: MMX.
            test edx, 00800000h
            je amdExtended
            or features, 100h
        amdExtended:
            // CPUID, AMD's own questions: is there a second one? Its bit 31: 3DNow!.
            mov eax, 80000000h
            cpuid
            mov maxLeaf, eax
            cmp maxLeaf, 80000001h
            jb amdDone
            mov eax, 80000001h
            cpuid
            test edx, 80000000h
            je amdDone
            or features, 200h
        amdDone:
        }
    }
    return features;
}
