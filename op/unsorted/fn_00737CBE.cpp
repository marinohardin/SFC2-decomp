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

// The runtime library's own assembly: it stores st0 on the stack and calls two helpers.
void fn_0073e0f8();
void fn_00737fad();

__declspec(naked)
// FUNCTION: STARFLEETOP 0x00737f90
void fn_00737f90()
{
	__asm
	{
		sub esp, 8
		fst qword ptr [esp]
		call fn_0073e0f8
		call fn_00737fad
		add esp, 8
		ret
	}
}

extern int g_00c7fea4;
extern char g_007bbec8[];
extern char g_007bbeca[];
extern char g_0088eb30[];
extern char g_0088f170[];
void fn_0073e09c();
extern "C" void _math_exit();
extern "C" void _startOneArgErrorHandling();

// The runtime library's own assembly: the sine of st0, reduced first when it is out of range.
// MATCH-ONLY: the emitted bytes are a jne to 0x0073e10e, inside the runtime's math exit code.
__declspec(naked)
// FUNCTION: STARFLEETOP 0x00737fad
void fn_00737fad()
{
	__asm
	{
		push edx
		fstcw word ptr [esp]
		je special
		cmp word ptr [esp], 27Fh
		je masked
		fldcw word ptr [g_007bbec8]
	masked:
		fsin
		fstsw ax
		sahf
		jp reduce
	leaving:
		cmp dword ptr [g_00c7fea4], 0
		_emit 0Fh
		_emit 85h
		_emit 37h
		_emit 61h
		_emit 00h
		_emit 00h
		mov edx, 1Eh
		lea ecx, [g_0088eb30]
		jmp _math_exit
	reduce:
		fld tbyte ptr [g_007bbeca]
		fxch st(1)
	again:
		fprem1
		fstsw ax
		sahf
		jp again
		fstp st(1)
		fsin
		jmp leaving
	other:
		call fn_0073e09c
		jmp failed
	special:
		test eax, 0FFFFFh
		jne other
		cmp dword ptr [esp + 8], 0
		jne other
		fstp st(0)
		fld tbyte ptr [g_0088f170]
		mov eax, 1
	failed:
		cmp dword ptr [g_00c7fea4], 0
		_emit 0Fh
		_emit 85h
		_emit 0E2h
		_emit 60h
		_emit 00h
		_emit 00h
		mov edx, 1Eh
		lea ecx, [g_0088eb30]
		call _startOneArgErrorHandling
		pop edx
		ret
	}
}
