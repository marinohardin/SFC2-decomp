// Unit:      unsorted/fn_00737CBE.cpp
// Functions: 0x00737cbe to 0x00737fad, 9 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)

// HYPOTHESIS: the vftable prefix points to the complete object locator.
// Its displacement fields are read at +4 and +8 by the dynamic cast path.
// FUNCTION: STARFLEETOP 0x00737cbe
char* fn_00737cbe(char* object)
{
	const int* locator = (*(const int***)object)[-1];
	char* base = object - locator[1];
	if (locator[2])
		base += *(int*)(object - locator[2]);
	return base;
}

#include <string.h>

// HYPOTHESIS: the locator's +0x10 field addresses the hierarchy. Its +8 and
// +12 fields give the base count and the array of descriptor pointers.
// A type descriptor's name starts eight bytes into the descriptor.
// FUNCTION: STARFLEETOP 0x00737cd8
const int* fn_00737cd8(char*, const int* locator, const char*, int, const char* target)
{
	unsigned int index;
	const int** bases;
	index = 0;
	bases = (const int**)((const int*)locator[4])[3];
	for (; index < (unsigned int)((const int*)locator[4])[2]; ++index, ++bases)
	{
		const int* base = *bases;
		const char* type = (const char*)base[0];
		if ((type == target || !strcmp(type + 8, target + 8)) && !(base[5] & 1))
			return base;
	}
	return 0;
}

// HYPOTHESIS: the locator's +0x10 field addresses the hierarchy. Its +8 and
// +12 fields give the base count and the array of descriptor pointers.
// A type descriptor's name starts eight bytes into the descriptor.
int fn_00737f63(char* object, const int* offsets);

// FUNCTION: STARFLEETOP 0x00737d32
const int* fn_00737d32(char* object, const int* locator, const char* source, int offset, const char* target)
{
	const int* hierarchy = (const int*)locator[4];
	const int** bases = (const int**)hierarchy[3];
	const int* base;
	unsigned int i;
	for (i = 0; i < (unsigned int)((const int*)locator[4])[2]; ++i, ++bases)
	{
		base = *bases;
		const char* type = (const char*)base[0];
		if (type == target || !strcmp(type + 8, target + 8))
		{
			const int** children = bases + 1;
			for (unsigned int n = 0; n < (unsigned int)base[1]; ++n, ++children)
			{
				const int* child = *children;
				const char* name = (const char*)child[0];
				if ((name == source || !strcmp(name + 8, source + 8)) &&
					fn_00737f63(object, child + 2) == offset)
					goto done;
			}
		}
	}
	bases = (const int**)((const int*)locator[4])[3];
	for (i = 0; i < (unsigned int)((const int*)locator[4])[2]; ++i, ++bases)
	{
		base = *bases;
		const char* type = (const char*)base[0];
		if ((type == target || !strcmp(type + 8, target + 8)) && !(base[5] & 3))
			goto done;
	}
	return 0;
done:
	return base;
}

// FUNCTION: STARFLEETOP 0x00737e2b
const int* fn_00737e2b(char* object, const int* locator, const char* source, int offset, const char* target)
{
	// HYPOTHESIS: a base record begins with a type and the number of
	// following records for its children, then the three displacements
	// used by 0x00737f63 and the flags read at +0x14.
	struct Base
	{
		const char* type;
		unsigned int children;
		int offsets[3];
		unsigned int flags;
	};
	struct Hierarchy
	{
		unsigned int signature;
		unsigned int attributes;
		unsigned int count;
		const Base** table;
	};
	typedef char BaseExtent[sizeof(Base) == 24 ? 1 : -1];
	const Base** table;
	const Base* found = 0;
	const Base* base;
	unsigned int i;
	table = ((const Hierarchy*)locator[4])->table;
	for (i = 0; i < ((const Hierarchy*)locator[4])->count; ++i, ++table)
	{
		base = *table;
		if (base->type == target || !strcmp(base->type + 8, target + 8))
		{
			const Base** children = table + 1;
			for (unsigned int n = 0; n < base->children; ++n, ++children)
			{
				const Base* child = *children;
				if ((child->type == source || !strcmp(child->type + 8, source + 8)) &&
					fn_00737f63(object, child->offsets) == offset)
				{
					if (found && fn_00737f63(object, found->offsets) != fn_00737f63(object, base->offsets))
						return 0;
					found = base;
				}
			}
		}
	}
	if (found)
		return (const int*)found;
	table = ((const Hierarchy*)locator[4])->table;
	for (i = 0; i < ((const Hierarchy*)locator[4])->count; ++i, ++table)
	{
		base = *table;
		if ((base->type == target || !strcmp(base->type + 8, target + 8)) && !(base->flags & 1) && !(base->flags & 2))
			return (const int*)base;
	}
	return 0;
}

// HYPOTHESIS: the caller passes a three-word member displacement from its RTTI.
// FUNCTION: STARFLEETOP 0x00737f63
int fn_00737f63(char* object, const int* offsets)
{
	int delta = 0;
	if (offsets[1] >= 0)
	{
		delta = offsets[1];
		char* table = *(char**)(object + delta);
		delta += *(int*)(table + offsets[2]);
	}
	return offsets[0] + delta;
}

extern "C" void __cdecl _amsg_exit(int code);

// The pure virtual call handler that unfilled vftable slots hold.
// MATCH-ONLY: the library declares an int result, but the body returns none.
#pragma warning(disable : 4716)
// FUNCTION: STARFLEETOP 0x00737f86
extern "C" int __cdecl _purecall()
{
	_amsg_exit(0x19);
}

// The compiler's runtime library, floating-point mathematics. Its shared helpers are in
// unsorted/fn_0073E000.cpp and unsorted/fn_00740000.cpp.
extern "C" void _checkTOS_withFB();
extern "C" void _fload_withFB();		// 0x0073e0b5
extern "C" void _convertTOStoQNaN();
extern "C" void _fast_exit();
extern "C" void _math_exit();			// 0x0073e11b
extern "C" void _startOneArgErrorHandling();	// 0x0073e217
extern "C" int __fastflag;			// 0x00c7fea4, not 0: skip the checks of results
extern "C" unsigned short _DEFAULT_CW_in_mem;	// 0x007bbec8, the usual x87 settings
extern "C" char _pi_by_2_to_61[10];		// 0x007bbeca, a large multiple of pi, 10-byte float
extern "C" char _indefinite[10];		// 0x0088f170, "not a number", 10-byte float
extern "C" double __cdecl sin(double x);
extern char g_0088eb30[];			// "sin"

// X86-ASSEMBLY: a port to any other processor must replace this function.
// Does: Computes the sine of a number the caller already holds in a floating-point register:
//   x in radians.
// In: st(0), the top of the x87 floating-point stack, is x. Not the normal convention:
//   nothing is on the machine stack.
// Out: st(0) is the result.
// Changes: eax, ecx, edx, the flags, and the x87 stack slot of x.
// Uses: x86, x87.
// Replace with: nothing. Only the compiler calls it, for sin() under some optimisation
//   settings, and nothing in this game does. A port's compiler has its own.
// Layout: calls 9 bytes into sin, past its first two instructions.
// Evidence: the compiler library's own symbol, __CIsin: the code of sin.obj in LIBCMT.LIB is
//   the code here.
extern "C" __declspec(naked)
// FUNCTION: STARFLEETOP 0x00737f90
void __cdecl _CIsin()
{
	__asm
	{
		// Copy x to the stack as an 8-byte double, where the shared body looks for it.
		sub esp, 8
		fst qword ptr [esp]
		// Is x an infinity or not a number? The answer is left in eax and the flags.
		call _checkTOS_withFB
		// Enter sin after its own two instructions, which load x: here it is loaded.
		call sin + 9
		add esp, 8
		ret
	}
}

// X86-ASSEMBLY: a port to any other processor must replace this function.
// Does: Computes the sine of x, x in radians.
// In: x, a double, on the stack (the normal C convention).
// Out: st(0) is the result, as C returns a double.
// Changes: eax, ecx, edx and the flags, as any C function may.
// Uses: x86, x87.
// Replace with: sin from the standard C library (<math.h>).
// Evidence: the compiler library's own symbol, _sin: the code of sin.obj in LIBCMT.LIB is the
//   code here.
// Unclaimed (STARFLEETOP 0x00737fa4): the function list cuts this function in pieces
// (0x00737fa4 and 0x00737fad), so the harness cannot compare it whole. The bytes are the
// original's 154.
extern "C" __declspec(naked)
double __cdecl sin(double x)
{
	__asm
	{
		// Load x. The flags say whether it is an infinity or not a number.
		lea edx, [esp + 4]
		call _fload_withFB
		// Keep the floating-point settings on the stack.
		push edx
		fstcw word ptr [esp]
		je special
		// If the floating-point settings are not the usual ones, load the usual ones (round to
		// nearest, no traps) for this function. The old ones stay on the stack.
		cmp word ptr [esp], 0x27f
		je masked
		fldcw word ptr [_DEFAULT_CW_in_mem]
	masked:
		// The sine. The processor refuses numbers of 2 to the 63rd and more: then reduce
		// first.
		fsin
		fstsw ax
		sahf
		jp reduce
	leaving:
		// Done. If the program asked for fast mathematics, leave without checking the result;
		// otherwise go through the check for lost precision (edx is the number of this
		// function, ecx its name, for an error report).
		cmp dword ptr [__fastflag], 0
		jne _fast_exit
		mov edx, 0x1e
		lea ecx, [g_0088eb30]
		jmp _math_exit
	reduce:
		// Too large: take away multiples of a full turn until the number is in range, then try
		// again.
		fld tbyte ptr [_pi_by_2_to_61]
		fxch st(1)
	again:
		fprem1
		fstsw ax
		sahf
		jp again
		fstp st(1)
		fsin
		jmp leaving
	notANumber:
		// Not a number: the result is x again, and eax says which kind.
		call _convertTOStoQNaN
		jmp failed
	special:
		// x is an infinity or not a number: which of the two?
		test eax, 0xfffff
		jne notANumber
		cmp dword ptr [esp + 8], 0
		jne notANumber
		// An infinity has no sine: the result is "not a number", error 1.
		fstp st(0)
		fld tbyte ptr [_indefinite]
		mov eax, 1
	failed:
		// Report the error in eax (1 = argument outside the domain) unless fast mathematics is
		// on.
		cmp dword ptr [__fastflag], 0
		jne _fast_exit
		mov edx, 0x1e
		lea ecx, [g_0088eb30]
		call _startOneArgErrorHandling
		pop edx
		ret
	}
}


