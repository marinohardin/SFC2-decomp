// Unit:      unsorted/fn_00736000.cpp
// Functions: 0x00736071 to 0x007366f6, 27 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)

#include <windows.h>

void fn_0073c18b();
// HYPOTHESIS: the int result; the bytes only show that 0x00736351 tail-jumps to it.
int fn_0073c12a();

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

// HYPOTHESIS: the handler of that record. Short of exact only because the analysis ends the
// function at the jump out of the assembly, before the second return and the epilogue.
// FUNCTION: STARFLEETOP 0x00736071
int fn_00736071(unsigned long *except, tTranslatorGuard_00736071 *guard, void *context)
{
	__asm cld
	if (except[1] & 0x66)
	{
		guard->didUnwind = 1;
		return 1;
	}
	fn_0073b765(except, guard->registration, context, 0, guard->funcInfo, guard->catchDepth,
		guard->marker, 1);
	if (!guard->didUnwind)
		fn_00735ebd(guard, except);
	__asm
	{
		mov ebx, guard
		mov esp, [ebx + 0x1c]
		mov ebp, [ebx + 0x20]
		jmp dword ptr [ebx + 0x18]
	}
	return 1;
}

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

extern int g_0088e910[];

// MATCH-ONLY: takes its values in eax and in the caller's frame pointer, so it is written in
// assembly.
__declspec(naked)
// FUNCTION: STARFLEETOP 0x0073623a
void __stdcall fn_0073623a(unsigned long code)
{
	__asm
	{
		push ebx
		push ecx
		mov ebx, offset g_0088e910
		mov ecx, [ebp + 8]
		mov [ebx + 8], ecx
		mov [ebx + 4], eax
		mov [ebx + 0xc], ebp
		pop ecx
		pop ebx
		ret 4
	}
}

// MATCH-ONLY: the compiler's frame setup helper takes the handler in eax and leaves the frame
// built for its caller, which only assembly can say.
extern "C" __declspec(naked)
// FUNCTION: STARFLEETOP 0x00736254
void __cdecl _EH_prolog()
{
	__asm
	{
		push -1
		push eax
		mov eax, fs:[0]
		push eax
		mov eax, [esp + 0xc]
		mov fs:[0], esp
		mov [esp + 0xc], ebp
		lea ebp, [esp + 0xc]
		push eax
		ret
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

// MATCH-ONLY: takes the frame size in eax and moves the stack pointer for its caller, which only
// assembly can say.
extern "C" __declspec(naked)
// FUNCTION: STARFLEETOP 0x007363f0
void __cdecl _chkstk()
{
	__asm
	{
		push ecx
		cmp eax, 0x1000
		lea ecx, [esp + 8]
		jb last
	probe:
		sub ecx, 0x1000
		sub eax, 0x1000
		test [ecx], eax
		cmp eax, 0x1000
		jae probe
	last:
		sub ecx, eax
		mov eax, esp
		test [ecx], eax
		mov esp, ecx
		mov ecx, [eax]
		mov eax, [eax + 4]
		push eax
		ret
	}
}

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
