// Unit:      unsorted/fn_00736000.cpp
// Functions: 0x00736071 to 0x007366f6, 27 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)

#include <windows.h>

void fn_0073c18b();
// HYPOTHESIS: the int result; the bytes only show that 0x00736351 tail-jumps to it.
int fn_0073c12a();
int fn_00736351(EXCEPTION_POINTERS *pointers);

// The frame handler's worker, and the unwind of the frames above a registration record.
int fn_0073b765(void *except, void *registration, void *context, void *dispatcher,
	void *funcInfo, int catchDepth, void *marker, int recursive);
void __stdcall fn_00735ebd(void *frame, void *record);

// HYPOTHESIS: the record put on the exception chain around a call of the exception translator.
struct tTranslatorGuard_00736071
{
	void *next;
	void *handler;
	void *funcInfo;
	void *registration;
	int catchDepth;
	void *marker;
	void *continuation;
	void *stackPointer;
	void *framePointer;
	int didUnwind;
};

// HYPOTHESIS: 0x0073b800 asks for a range of handlers at a nesting depth.
// The table entries are five integers wide. Only offsets 4 and 8 are compared.
// FUNCTION: STARFLEETOP 0x007360e6
const int* fn_007360e6(const int* info, int depth, int state, unsigned int* first, unsigned int* last)
{
	int i = info[3];
	const int* map = (const int*)info[4];
	int previous = i;
	int limit = i;
	while (depth >= 0)
	{
		if (i == -1)
			fn_0073c18b();
		--i;
		if ((map[5 * i + 1] < state && state <= map[5 * i + 2]) || i == -1)
		{
			limit = previous;
			previous = i;
			--depth;
		}
	}
	*first = ++i;
	*last = limit;
	if ((unsigned int)limit > (unsigned int)info[3] || (unsigned int)i > (unsigned int)limit)
		fn_0073c18b();
	return map + 5 * i;
}


// HYPOTHESIS: the element class of the array; only its destructor is called, on ecx.
class __single_inheritance tElement_007362f3;

void __stdcall fn_007362f3(void *ptr, unsigned int size, int count,
	void (tElement_007362f3::*destructor)());

// The runtime library's vector destructor iterator: destroys the elements of an array, last first,
// and the rest of them when one destructor throws. MATCH-ONLY: VC6 reads __thiscall in a function
// pointer's type but ignores it (C4234), so the destructor is called through a member pointer, and
// this definition's symbol is ??_M@YGXPAXIHP6AX0@Z@Z where the calls name ??_M@YGXPAXIHP6EX0@Z@Z.
#pragma warning( disable : 4234 )
// FUNCTION: STARFLEETOP 0x00736273
void __stdcall __ehvec_dtor(void *ptr, unsigned int size, int count, void (__thiscall *destructor)(void *))
{
	int success = 0;
	ptr = (char *)ptr + size * count;
	__try
	{
		while (--count >= 0)
		{
			ptr = (char *)ptr - size;
			(((tElement_007362f3 *)ptr)->**(void (tElement_007362f3::**)())&destructor)();
		}
		success = 1;
	}
	__finally
	{
		if (!success)
			fn_007362f3(ptr, size, count, *(void (tElement_007362f3::**)())&destructor);
	}
}
#pragma warning( default : 4234 )

// HYPOTHESIS: destroys the elements below ptr, last first, while an array is unwound.
// FUNCTION: STARFLEETOP 0x007362f3
void __stdcall fn_007362f3(void *ptr, unsigned int size, int count,
	void (tElement_007362f3::*destructor)())
{
	__try
	{
		while (--count >= 0)
		{
			ptr = (char *)ptr - size;
			(((tElement_007362f3 *)ptr)->*destructor)();
		}
	}
	__except (fn_00736351(GetExceptionInformation()))
	{
	}
}

// FUNCTION: STARFLEETOP 0x00736351
int fn_00736351(EXCEPTION_POINTERS* pointers)
{
	switch (pointers->ExceptionRecord->ExceptionCode)
	{
	case 0xe06d7363:
		return fn_0073c12a();
	default:
		return 0;
	}
}

// The runtime library's vector constructor iterator: constructs the elements of an array in order, and
// destroys the ones already built when a constructor throws. MATCH-ONLY: the member pointers and the
// symbol's P6A for P6E are as for the destructor iterator above (C4234).
#pragma warning( disable : 4234 )
// FUNCTION: STARFLEETOP 0x00736367
void __stdcall __ehvec_ctor(void *ptr, unsigned int size, int count, void (__thiscall *constructor)(void *), void (__thiscall *destructor)(void *))
{
	int i;
	int success = 0;
	__try
	{
		for (i = 0; i < count; i++)
		{
			(((tElement_007362f3 *)ptr)->**(void (tElement_007362f3::**)())&constructor)();
			ptr = (char *)ptr + size;
		}
		success = 1;
	}
	__finally
	{
		if (!success)
			fn_007362f3(ptr, size, i, *(void (tElement_007362f3::**)())&destructor);
	}
}
#pragma warning( default : 4234 )

extern int g_0088eddc;
extern const unsigned short* g_0088ebd0;
extern "C" int __cdecl _isctype(int, int);

// HYPOTHESIS: 0x007364aa consumes a signed decimal value.
// FUNCTION: STARFLEETOP 0x0073641f
long fn_0073641f(const char* text)
{
	while (g_0088eddc > 1 ? _isctype((unsigned char)*text, 8)
		: g_0088ebd0[(unsigned char)*text] & 8)
		++text;
	int c = (unsigned char)*text++;
	int sign = c;
	if (c == '-' || c == '+')
		c = (unsigned char)*text++;
	long value = 0;
	while (g_0088eddc > 1 ? _isctype(c, 4) : g_0088ebd0[c] & 4)
	{
		value = value * 10 + c - '0';
		c = (unsigned char)*text++;
	}
	if (sign == '-')
		return -value;
	return value;
}

// FUNCTION: STARFLEETOP 0x007364aa
extern "C" int __cdecl atoi(const char* text)
{
	return (int)fn_0073641f(text);
}
