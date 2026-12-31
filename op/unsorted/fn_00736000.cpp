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
struct EHRegistrationNode;
struct EHExceptionRecord;
void __stdcall _UnwindNestedFrames(EHRegistrationNode *frame, EHExceptionRecord *record);

// HYPOTHESIS: the record put on the exception chain around a call of the exception translator. The
// name is from the library's symbols, the members are not.
struct TranslatorGuardRN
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

// The handler of that record. It is C++ but for its last step, which leaves the function for good.
// X86-ASSEMBLY: a port to any other processor must replace this function.
// Does: Receives an exception that happens while the program's exception translator runs. If
//   the stack is only being unwound it notes so in the record and lets the search go on;
//   otherwise it looks for a C++ handler, unwinds the stack, and goes on where the record
//   says.
// In: except, the exception; guard, the record above; context, the processor state; dispatcher, not used: on the
//   stack (the normal C convention).
// Out: eax is 1, "keep searching", if it returns at all.
// Changes: eax, ecx, edx and the flags; when it does not return, the stack pointer, the frame
//   pointer and the place of execution.
// Uses: x86.
// Replace with: nothing by hand. It is a part of C++ exceptions as this compiler builds them
//   on Windows; a port's compiler brings its own.
// Evidence: the compiler library's own symbol,
//   ?TranslatorGuardHandler@@YA?AW4_EXCEPTION_DISPOSITION@@PAUEHExceptionRecord@@PAUTranslatorGuardRN@@PAX2@Z:
//   the code of trnsctrl.obj in LIBCMT.LIB is the code here.
// FUNCTION: STARFLEETOP 0x00736071
enum _EXCEPTION_DISPOSITION TranslatorGuardHandler(EHExceptionRecord* except, TranslatorGuardRN* guard,
	void* context, void* dispatcher)
{
	// Text is copied forward from here on (the usual state of the processor).
	__asm cld
	if (((unsigned long*)except)[1] & 0x66)
	{
		guard->didUnwind = 1;
		return ExceptionContinueSearch;
	}
	fn_0073b765(except, guard->registration, context, 0, guard->funcInfo, guard->catchDepth,
		guard->marker, 1);
	if (!guard->didUnwind)
		_UnwindNestedFrames((EHRegistrationNode*)guard, except);
	__asm
	{
		// Take the stack and the frame the record saved, and go on at the place it names.
		mov ebx, guard
		mov esp, [ebx + 0x1c]
		mov ebp, [ebx + 0x20]
		jmp dword ptr [ebx + 0x18]
	}
	return ExceptionContinueSearch;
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

extern "C" unsigned long _NLG_Destination[];	// 0x0088e910

// X86-ASSEMBLY: a port to any other processor must replace this function.
// Does: Notes in a fixed record, for a debugger, that the program is about to jump out of a
//   function (an exception handler or a longjmp) and where to.
// In: eax = the address the jump goes to; ebp = the frame of the caller; a number at 8 bytes
//   above ebp (HYPOTHESIS: the kind of jump). The argument itself is not read; the function
//   takes it off the stack itself, unlike a normal C function.
// Out: nothing.
// Changes: nothing.
// Uses: x86.
// Replace with: nothing. Only a debugger reads the record. The library's own exception code
//   calls it.
// Evidence: the compiler library's own symbol, __NLG_Notify: the code of exsup.obj in
//   LIBCMT.LIB is the code here.
extern "C" __declspec(naked)
// FUNCTION: STARFLEETOP 0x0073623a
void __cdecl _NLG_Notify(unsigned long number)
{
	__asm
	{
		push ebx
		push ecx
		// ebx = the record a debugger reads.
		mov ebx, offset _NLG_Destination
		// Store that number, the place the jump goes to, and the frame it goes to.
		mov ecx, dword ptr [ebp + 8]
		mov dword ptr [ebx + 8], ecx
		mov dword ptr [ebx + 4], eax
		mov dword ptr [ebx + 0xc], ebp
		pop ecx
		pop ebx
		ret 4
	}
}

// X86-ASSEMBLY: a port to any other processor must replace this function.
// Does: Starts a function that has C++ objects to destroy if an exception passes through:
//   sets up its frame and puts its record on the thread's chain of exception handlers.
// In: eax = the exception handler of the calling function.
// Out: ebp is the caller's frame pointer; its exception record is on the stack and first in
//   the chain at fs:[0].
// Changes: eax, ebp and the stack pointer, which it leaves 16 bytes lower on purpose.
// Uses: x86.
// Replace with: nothing by hand. The compiler puts the call at the start of such functions by
//   itself (4,430 calls in the game); a port's compiler does the same work in its own way.
// Evidence: the compiler library's own symbol, __EH_prolog: the code of ehprolog.obj in
//   LIBCMT.LIB is the code here.
extern "C" __declspec(naked)
// FUNCTION: STARFLEETOP 0x00736254
void __cdecl _EH_prolog()
{
	__asm
	{
		// Build the exception record on the stack: state -1 (no object to destroy yet), the
		// handler, and the link to the record before it.
		push -1
		push eax
		mov eax, dword ptr fs:[0]
		push eax
		// Keep the return address, then make the new record the first of the chain.
		mov eax, dword ptr [esp + 0xc]
		mov dword ptr fs:[0], esp
		// Put the caller's old frame pointer where the return address was, and set the new
		// one.
		mov dword ptr [esp + 0xc], ebp
		lea ebp, [esp + 0xc]
		// Return to the caller, with the record left on the stack.
		push eax
		ret
	}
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

// X86-ASSEMBLY: a port to any other processor must replace this function.
// Does: Makes room on the stack for a function with more than 4,096 bytes of local variables,
//   and touches every page of it in order, because Windows grows a stack one page at a time.
// In: eax = the number of bytes.
// Out: the stack pointer is lower by that number.
// Changes: eax, the flags and the stack pointer.
// Uses: x86.
// Replace with: nothing by hand. The compiler calls it at the start of such functions by
//   itself (45 calls in the game); a port's compiler does what its system needs.
// Evidence: the compiler library's own symbol, __chkstk: the code of chkstk.obj in LIBCMT.LIB
//   is the code here.
// Note: the library gives the same code a second name, _alloca_probe.
extern "C" __declspec(naked)
// FUNCTION: STARFLEETOP 0x007363f0
void __cdecl _chkstk()
{
	__asm
	{
		push ecx
		// ecx = the stack pointer as the caller had it.
		cmp eax, 0x1000
		lea ecx, [esp + 8]
		jb last
	probe:
		// One page (4,096 bytes) lower at a time: touch it, so that Windows adds it to the
		// stack.
		sub ecx, 0x1000
		sub eax, 0x1000
		test dword ptr [ecx], eax
		cmp eax, 0x1000
		jae probe
	last:
		// The rest, less than a page.
		sub ecx, eax
		// Move the stack pointer there, restore ecx, and return to the caller by the address
		// kept above.
		mov eax, esp
		test dword ptr [ecx], eax
		mov esp, ecx
		mov ecx, dword ptr [eax]
		mov eax, dword ptr [eax + 4]
		push eax
		ret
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
