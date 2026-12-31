// Unit:      unsorted/fn_00736000.cpp
// Functions: 0x00736071 to 0x00736e90, 37 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)

#include <windows.h>

#include "unsorted/TranslatorGuardRN.h"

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

// The handler of a TranslatorGuardRN. It is C++ but for its last step, which leaves the function
// for good.
// X86-ASSEMBLY: a port to any other processor must replace this function.
// Does: Receives an exception that happens while the program's exception translator runs. If
//   the stack is only being unwound it notes so in the record and lets the search go on;
//   otherwise it looks for a C++ handler, unwinds the stack, and goes on where the record
//   says.
// In: except, the exception; guard, the record; context, the processor state; dispatcher, not
//   used: on the stack (the normal C convention).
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

extern "C" void __stdcall RtlUnwind(void* frame, void* target, void* record, void* value);

// X86-ASSEMBLY: a port to any other processor must replace this function.
// Does: Unwinds the stack for a __try block: has Windows call the clean-up of every function
//   between the place of an exception and the function that handles it.
// In: frame, the exception record of the function that handles the exception, on the stack
//   (the normal C convention).
// Out: nothing.
// Changes: eax, ecx, edx and the flags, as any C function may.
// Uses: x86.
// Replace with: nothing by hand. It is a part of exceptions as this compiler and Windows
//   build them; a port's compiler brings its own.
// Evidence: the compiler library's own symbol, __global_unwind2: the code of exsup.obj in
//   LIBCMT.LIB is the code here.
extern "C" __declspec(naked)
// FUNCTION: STARFLEETOP 0x00736164
void __cdecl _global_unwind2(void* frame)
{
	__asm
	{
		// Keep every register the C convention protects; Windows does not.
		push ebp
		mov ebp, esp
		push ebx
		push esi
		push edi
		push ebp
		// Ask Windows to call the handlers of all functions above frame, then to go on at the
		// label.
		push 0
		push 0
		push offset unwound
		push dword ptr [ebp + 8]
		call RtlUnwind
	unwound:
		pop ebp
		pop edi
		pop esi
		pop ebx
		mov esp, ebp
		pop ebp
		ret
	}
}

// X86-ASSEMBLY: a port to any other processor must replace this function.
// Does: The exception handler that stands guard while _local_unwind2 runs a clean-up block,
//   in case the block itself raises an exception.
// In: except, the exception; frame, the record on the chain; context, the processor state;
//   dispatcher, where Windows wants the frame at work: on the stack (the normal C
//   convention).
// Out: eax is the answer for Windows: 1 or 3.
// Changes: eax, ecx, edx and the flags, as any C function may.
// Uses: x86.
// Replace with: nothing by hand. It is a part of exceptions as this compiler and Windows
//   build them; a port's compiler brings its own.
// Evidence: the compiler library's own symbol, __unwind_handler (static): the code of
//   exsup.obj in LIBCMT.LIB is the code here.
extern "C" __declspec(naked)
// FUNCTION: STARFLEETOP 0x00736184
int __cdecl _unwind_handler(void* except, void* frame, void* context, void* dispatcher)
{
	__asm
	{
		// Is the stack being unwound? If not: 1, keep searching.
		mov ecx, dword ptr [esp + 4]
		test dword ptr [ecx + 4], 6
		mov eax, 1
		je done
		// It is: tell Windows which record was at work, and answer 3, an unwind met another
		// unwind.
		mov eax, dword ptr [esp + 8]
		mov edx, dword ptr [esp + 0x10]
		mov dword ptr [edx], eax
		mov eax, 3
	done:
		ret
	}
}

extern "C" void __cdecl _NLG_Notify(unsigned long number);

// X86-ASSEMBLY: a port to any other processor must replace this function.
// Does: Runs the __finally blocks of one function, from the innermost one the program is in
//   out to a given one.
// In: frame, the exception record of the function; stopLevel, the number of the block to stop
//   at, on the stack (the normal C convention).
// Out: nothing.
// Changes: eax, ecx, edx and the flags, as any C function may.
// Uses: x86.
// Replace with: nothing by hand. It is a part of exceptions as this compiler and Windows
//   build them; a port's compiler brings its own.
// Evidence: the compiler library's own symbol, __local_unwind2: the code of exsup.obj in
//   LIBCMT.LIB is the code here.
extern "C" __declspec(naked)
// FUNCTION: STARFLEETOP 0x007361a6
void __cdecl _local_unwind2(void* frame, int stopLevel)
{
	__asm
	{
		push ebx
		push esi
		push edi
		// Put a guard record on the chain of exception handlers.
		mov eax, dword ptr [esp + 0x10]
		push eax
		push -2
		push offset _unwind_handler
		push dword ptr fs:[0]
		mov dword ptr fs:[0], esp
	next:
		// ebx = the table of the function's __try blocks, esi = the block it is in. Stop at -1
		// (none) or at stopLevel.
		mov eax, dword ptr [esp + 0x20]
		mov ebx, dword ptr [eax + 8]
		mov esi, dword ptr [eax + 0xc]
		cmp esi, -1
		je done
		cmp esi, dword ptr [esp + 0x24]
		je done
		// Step out to the block around it. An entry of the table is 12 bytes: the outer block,
		// the filter, the code.
		lea esi, [esi + esi*2]
		mov ecx, dword ptr [ebx + esi*4]
		mov dword ptr [esp + 8], ecx
		mov dword ptr [eax + 0xc], ecx
		cmp dword ptr [ebx + esi*4 + 4], 0
		jne again
		// No filter: it is a __finally block. Tell a debugger, and run it.
		push 0x101
		mov eax, dword ptr [ebx + esi*4 + 8]
		call _NLG_Notify
		call dword ptr [ebx + esi*4 + 8]
	again:
		// The library calls this place __NLG_Return2: a debugger knows it.
		jmp next
	done:
		// Take the guard record off again.
		pop dword ptr fs:[0]
		add esp, 0xc
		pop edi
		pop esi
		pop ebx
		ret
	}
}

// X86-ASSEMBLY: a port to any other processor must replace this function.
// Does: Says, inside a __finally block, whether the block runs because of an exception or in
//   the normal way.
// In: nothing; it reads the thread's chain of exception records, at fs:[0].
// Out: eax is 1 if the block runs because the stack is unwound, 0 if not.
// Changes: ecx, edx and the flags.
// Uses: x86.
// Replace with: nothing by hand. It is a part of exceptions as this compiler and Windows
//   build them; a port's compiler brings its own.
// Evidence: the compiler library's own symbol, __abnormal_termination: the code of exsup.obj
//   in LIBCMT.LIB is the code here.
// Note: the library calls it _abnormal_termination, but this compiler treats that name as its
//   own and refuses a function with it.
extern "C" __declspec(naked)
// FUNCTION: STARFLEETOP 0x0073620e
int __cdecl fn_0073620e()
{
	__asm
	{
		xor eax, eax
		// Is the first record of the chain the guard of _local_unwind2, and is it at work on
		// the caller's own block?
		mov ecx, dword ptr fs:[0]
		cmp dword ptr [ecx + 4], offset _unwind_handler
		jne done
		mov edx, dword ptr [ecx + 0xc]
		mov edx, dword ptr [edx + 0xc]
		cmp dword ptr [ecx + 8], edx
		jne done
		mov eax, 1
	done:
		ret
	}
}

extern "C" unsigned long _NLG_Destination[];	// 0x0088e910

// X86-ASSEMBLY: a port to any other processor must replace this function.
// Does: Notes in a fixed record, for a debugger, that the program is about to jump out of a
//   function or back into it. As _NLG_Notify, but takes the number in a register.
// In: eax = the address the jump goes to; ebp = the frame of the caller; ecx = a number
//   (HYPOTHESIS: the kind of jump). The argument itself is not read; the function takes it
//   off the stack itself, unlike a normal C function.
// Out: nothing.
// Changes: nothing.
// Uses: x86.
// Replace with: nothing. Only a debugger reads the record. The library's own exception code
//   calls it.
// Layout: jumps by a short distance into _NLG_Notify (0x0073623a). The two bytes fit only
//   with that function directly after this one.
// Evidence: the compiler library's own symbol, __NLG_Notify1: the code of exsup.obj in
//   LIBCMT.LIB is the code here.
extern "C" __declspec(naked)
// FUNCTION: STARFLEETOP 0x00736231
void __cdecl _NLG_Notify1(unsigned long number)
{
	__asm
	{
		push ebx
		push ecx
		// ebx = the record a debugger reads. The rest is that of _NLG_Notify, past its own
		// first steps.
		mov ebx, offset _NLG_Destination
		_emit 0xeb		// jmp to 0x00736244
		_emit 0x0a
	}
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

// X86-ASSEMBLY: a port to any other processor must replace this function.
// Does: Copies a string, with the zero byte that ends it.
// In: to, where the copy goes, and from, a string ended by a zero byte, on the stack (the
//   normal C convention).
// Out: eax is to.
// Changes: eax, ecx, edx and the flags, as any C function may.
// Uses: x86.
// Replace with: strcpy from the standard C library (<string.h>).
// Layout: jumps by a short distance into strcat (0x007364d0). The two bytes fit only with
//   that function 16 bytes after the start of this one.
// Evidence: the compiler library's own symbol, _strcpy: the code of strcat.obj in LIBCMT.LIB
//   is the code here.
extern "C" __declspec(naked)
// FUNCTION: STARFLEETOP 0x007364c0
char* __cdecl strcpy(char* to, const char* from)
{
	__asm
	{
		// edi = to. The copying is that of strcat, which starts there once it has found the
		// end of its first string.
		push edi
		mov edi, dword ptr [esp + 8]
		_emit 0xeb		// jmp to 0x00736531
		_emit 0x6a
	}
}

// X86-ASSEMBLY: a port to any other processor must replace this function.
// Does: Appends a string to the end of another one.
// In: to, a string with enough room behind it, and from, the string to append, both ended by
//   a zero byte, on the stack (the normal C convention).
// Out: eax is to.
// Changes: eax, ecx, edx and the flags, as any C function may.
// Uses: x86.
// Replace with: strcat from the standard C library (<string.h>).
// Layout: strcpy (0x007364c0) jumps into this function; it must stay 16 bytes after the start
//   of that one.
// Evidence: the compiler library's own symbol, _strcat: the code of strcat.obj in LIBCMT.LIB
//   is the code here.
extern "C" __declspec(naked)
// FUNCTION: STARFLEETOP 0x007364d0
char* __cdecl strcat(char* to, const char* from)
{
	__asm
	{
		// ecx = to. Find its end: one character at a time until the address is divisible by 4.
		mov ecx, dword ptr [esp + 4]
		push edi
		test ecx, 3
		je findFour
	findSingle:
		mov al, byte ptr [ecx]
		inc ecx
		test al, al
		je endsAt3
		test ecx, 3
		jne findSingle
	findFour:
		// Four characters at once: adding 0x7efefeff and comparing the carries tells whether
		// one of the four bytes may be 0.
		mov eax, dword ptr [ecx]
		mov edx, 0x7efefeff
		add edx, eax
		xor eax, 0xffffffff
		xor eax, edx
		add ecx, 4
		test eax, 0x81010100
		je findFour
		// One may be: which? If none is after all, go on.
		mov eax, dword ptr [ecx - 4]
		test al, al
		je endsAt0
		test ah, ah
		je endsAt1
		test eax, 0xff0000
		je endsAt2
		test eax, 0xff000000
		je endsAt3
		jmp findFour
	endsAt3:
		// edi = the address of the zero byte.
		lea edi, [ecx - 1]
		jmp copy
	endsAt2:
		lea edi, [ecx - 2]
		jmp copy
	endsAt1:
		lea edi, [ecx - 3]
		jmp copy
	endsAt0:
		lea edi, [ecx - 4]
	copy:
		// ecx = from. strcpy joins here, with edi = to. One character at a time until the
		// address of from is divisible by 4.
		mov ecx, dword ptr [esp + 0xc]
		test ecx, 3
		je copyFour
	copySingle:
		mov dl, byte ptr [ecx]
		inc ecx
		test dl, dl
		je lastOne
		mov byte ptr [edi], dl
		inc edi
		test ecx, 3
		jne copySingle
		jmp copyFour
	storeFour:
		// None of the four is 0: store them.
		mov dword ptr [edi], edx
		add edi, 4
	copyFour:
		// Read four, with the same test.
		mov edx, 0x7efefeff
		mov eax, dword ptr [ecx]
		add edx, eax
		xor eax, 0xffffffff
		xor eax, edx
		mov edx, dword ptr [ecx]
		add ecx, 4
		test eax, 0x81010100
		je storeFour
		// One may be 0: store the characters up to it, and it.
		test dl, dl
		je lastOne
		test dh, dh
		je lastTwo
		test edx, 0xff0000
		je lastThree
		test edx, 0xff000000
		je lastFour
		jmp storeFour
	lastFour:
		// Return to.
		mov dword ptr [edi], edx
		mov eax, dword ptr [esp + 8]
		pop edi
		ret
	lastThree:
		mov word ptr [edi], dx
		mov eax, dword ptr [esp + 8]
		mov byte ptr [edi + 2], 0
		pop edi
		ret
	lastTwo:
		mov word ptr [edi], dx
		mov eax, dword ptr [esp + 8]
		pop edi
		ret
	lastOne:
		mov byte ptr [edi], dl
		mov eax, dword ptr [esp + 8]
		pop edi
		ret
	}
}

// X86-ASSEMBLY: a port to any other processor must replace this function.
// Does: Copies a block of bytes. Unlike the standard's memcpy, it also works when the two
//   blocks overlap: the code is the same as that of memmove (0x00736e90).
// In: to, where the copy goes; from, the bytes to copy; count, how many: on the stack (the
//   normal C convention).
// Out: eax is to.
// Changes: eax, ecx, edx and the flags, as any C function may.
// Uses: x86.
// Replace with: memmove from the standard C library (<string.h>), not memcpy: another
//   library's memcpy may damage blocks that overlap, and the game may rely on this one, which
//   does not.
// Evidence: the compiler library's own symbol, _memcpy: the code of memcpy.obj in LIBCMT.LIB
//   is the code here.
// Unclaimed (STARFLEETOP 0x007365b0): the bytes are the original's 821, but the six tables hold the
// original's addresses as plain numbers, because this compiler's assembler cannot write the
// address of a label there. The code runs only where the original has it, and a claim would tell a
// consumer that it may link the function at another address.
extern "C" __declspec(naked)
void* __cdecl memcpy(void* to, const void* from, size_t count)
{
	__asm
	{
		push ebp
		mov ebp, esp
		push edi
		push esi
		// esi = from, ecx = count, edi = to.
		mov esi, dword ptr [ebp + 0xc]
		mov ecx, dword ptr [ebp + 0x10]
		mov edi, dword ptr [ebp + 8]
		// If to lies inside the source, the bytes must be copied from the last to the first,
		// or the copy would overwrite what it has yet to read.
		mov eax, ecx
		mov edx, ecx
		add eax, esi
		cmp edi, esi
		jbe up
		cmp edi, eax
		jb down
	up:
		// Upwards. Is to divisible by 4? Then copy whole words of 4 bytes, and at the end the
		// 0 to 3 bytes left.
		test edi, 3
		jne upAlign
		shr ecx, 2
		and edx, 3
		cmp ecx, 8
		jb upWords
		rep movsd
		jmp dword ptr [TrailUpVec + edx*4]
	upAlign:
		// No: copy 1 to 3 bytes first. Fewer than 4 bytes in all go straight to the last step.
		mov eax, edi
		mov edx, 3
		sub ecx, 4
		jb upFew
		and eax, 3
		add ecx, eax
		jmp dword ptr [LeadUpVec - 4 + eax*4]
	upFew:
		jmp dword ptr [TrailUpVec + 16 + ecx*4]
		nop
	upWords:
		// Fewer than 8 words: into the row of single moves at UnwindUp7.
		jmp dword ptr [UnwindUpVec + ecx*4]
		nop
	LeadUpVec:
		// Where to go on, by the address of the target divided by 4: remainder 1, 2 or 3. A
		// table of addresses, not code.
		_emit 0x20		// 0x00736620, LeadUp1
		_emit 0x66
		_emit 0x73
		_emit 0x00
		_emit 0x4c		// 0x0073664c, LeadUp2
		_emit 0x66
		_emit 0x73
		_emit 0x00
		_emit 0x70		// 0x00736670, LeadUp3
		_emit 0x66
		_emit 0x73
		_emit 0x00
	LeadUp1:
		// Remainder 1: three bytes to the next word.
		and edx, ecx
		mov al, byte ptr [esi]
		mov byte ptr [edi], al
		mov al, byte ptr [esi + 1]
		mov byte ptr [edi + 1], al
		mov al, byte ptr [esi + 2]
		shr ecx, 2
		mov byte ptr [edi + 2], al
		add esi, 3
		add edi, 3
		cmp ecx, 8
		jb upWords
		rep movsd
		jmp dword ptr [TrailUpVec + edx*4]
		_emit 0x8d		// lea ecx, [ecx]
		_emit 0x49
		_emit 0x00
	LeadUp2:
		// Remainder 2: two bytes.
		and edx, ecx
		mov al, byte ptr [esi]
		mov byte ptr [edi], al
		mov al, byte ptr [esi + 1]
		shr ecx, 2
		mov byte ptr [edi + 1], al
		add esi, 2
		add edi, 2
		cmp ecx, 8
		jb upWords
		rep movsd
		jmp dword ptr [TrailUpVec + edx*4]
		nop
	LeadUp3:
		// Remainder 3: one byte.
		and edx, ecx
		mov al, byte ptr [esi]
		mov byte ptr [edi], al
		inc esi
		shr ecx, 2
		inc edi
		cmp ecx, 8
		jb upWords
		rep movsd
		jmp dword ptr [TrailUpVec + edx*4]
		_emit 0x8d		// lea ecx, [ecx]
		_emit 0x49
		_emit 0x00
	UnwindUpVec:
		// By the number of words left, 0 to 7. A table of addresses, not code.
		_emit 0xef		// 0x007366ef, UnwindUp0
		_emit 0x66
		_emit 0x73
		_emit 0x00
		_emit 0xdc		// 0x007366dc, UnwindUp1
		_emit 0x66
		_emit 0x73
		_emit 0x00
		_emit 0xd4		// 0x007366d4, UnwindUp2
		_emit 0x66
		_emit 0x73
		_emit 0x00
		_emit 0xcc		// 0x007366cc, UnwindUp3
		_emit 0x66
		_emit 0x73
		_emit 0x00
		_emit 0xc4		// 0x007366c4, UnwindUp4
		_emit 0x66
		_emit 0x73
		_emit 0x00
		_emit 0xbc		// 0x007366bc, UnwindUp5
		_emit 0x66
		_emit 0x73
		_emit 0x00
		_emit 0xb4		// 0x007366b4, UnwindUp6
		_emit 0x66
		_emit 0x73
		_emit 0x00
		_emit 0xac		// 0x007366ac, UnwindUp7
		_emit 0x66
		_emit 0x73
		_emit 0x00
	UnwindUp7:
		// One move for each word left, the highest first.
		mov eax, dword ptr [esi + ecx*4 - 0x1c]
		mov dword ptr [edi + ecx*4 - 0x1c], eax
	UnwindUp6:
		mov eax, dword ptr [esi + ecx*4 - 0x18]
		mov dword ptr [edi + ecx*4 - 0x18], eax
	UnwindUp5:
		mov eax, dword ptr [esi + ecx*4 - 0x14]
		mov dword ptr [edi + ecx*4 - 0x14], eax
	UnwindUp4:
		mov eax, dword ptr [esi + ecx*4 - 0x10]
		mov dword ptr [edi + ecx*4 - 0x10], eax
	UnwindUp3:
		mov eax, dword ptr [esi + ecx*4 - 0xc]
		mov dword ptr [edi + ecx*4 - 0xc], eax
	UnwindUp2:
		mov eax, dword ptr [esi + ecx*4 - 8]
		mov dword ptr [edi + ecx*4 - 8], eax
	UnwindUp1:
		mov eax, dword ptr [esi + ecx*4 - 4]
		mov dword ptr [edi + ecx*4 - 4], eax
		lea eax, [ecx*4]
		add esi, eax
		add edi, eax
	UnwindUp0:
		// Now the bytes left.
		jmp dword ptr [TrailUpVec + edx*4]
		_emit 0x8b		// mov edi, edi
		_emit 0xff
	TrailUpVec:
		// By the number of bytes left, 0 to 3. A table of addresses, not code.
		_emit 0x08		// 0x00736708, TrailUp0
		_emit 0x67
		_emit 0x73
		_emit 0x00
		_emit 0x10		// 0x00736710, TrailUp1
		_emit 0x67
		_emit 0x73
		_emit 0x00
		_emit 0x1c		// 0x0073671c, TrailUp2
		_emit 0x67
		_emit 0x73
		_emit 0x00
		_emit 0x30		// 0x00736730, TrailUp3
		_emit 0x67
		_emit 0x73
		_emit 0x00
	TrailUp0:
		// None left. Return to.
		mov eax, dword ptr [ebp + 8]
		pop esi
		pop edi
		leave
		ret
		nop
	TrailUp1:
		// One byte left.
		mov al, byte ptr [esi]
		mov byte ptr [edi], al
		mov eax, dword ptr [ebp + 8]
		pop esi
		pop edi
		leave
		ret
		nop
	TrailUp2:
		// Two.
		mov al, byte ptr [esi]
		mov byte ptr [edi], al
		mov al, byte ptr [esi + 1]
		mov byte ptr [edi + 1], al
		mov eax, dword ptr [ebp + 8]
		pop esi
		pop edi
		leave
		ret
		_emit 0x8d		// lea ecx, [ecx]
		_emit 0x49
		_emit 0x00
	TrailUp3:
		// Three.
		mov al, byte ptr [esi]
		mov byte ptr [edi], al
		mov al, byte ptr [esi + 1]
		mov byte ptr [edi + 1], al
		mov al, byte ptr [esi + 2]
		mov byte ptr [edi + 2], al
		mov eax, dword ptr [ebp + 8]
		pop esi
		pop edi
		leave
		ret
		nop
	down:
		// Downwards: the same from the end. The flag that makes string instructions run
		// downwards is set for the copy alone.
		lea esi, [ecx + esi - 4]
		lea edi, [ecx + edi - 4]
		test edi, 3
		jne downAlign
		shr ecx, 2
		and edx, 3
		cmp ecx, 8
		jb downWords
		std
		rep movsd
		cld
		jmp dword ptr [TrailDownVec + edx*4]
		_emit 0x8b		// mov edi, edi
		_emit 0xff
	downWords:
		// Fewer than 8 words.
		neg ecx
		jmp dword ptr [UnwindDownVec + 28 + ecx*4]
		_emit 0x8d		// lea ecx, [ecx]
		_emit 0x49
		_emit 0x00
	downAlign:
		// The end of the target is not divisible by 4.
		mov eax, edi
		mov edx, 3
		cmp ecx, 4
		jb downFew
		and eax, 3
		sub ecx, eax
		jmp dword ptr [LeadDownVec - 4 + eax*4]
	downFew:
		jmp dword ptr [TrailDownVec + ecx*4]
		nop
	LeadDownVec:
		// As LeadUpVec, for copying downwards. A table of addresses, not code.
		_emit 0xa8		// 0x007367a8, LeadDown1
		_emit 0x67
		_emit 0x73
		_emit 0x00
		_emit 0xc8		// 0x007367c8, LeadDown2
		_emit 0x67
		_emit 0x73
		_emit 0x00
		_emit 0xf0		// 0x007367f0, LeadDown3
		_emit 0x67
		_emit 0x73
		_emit 0x00
	LeadDown1:
		// Remainder 1: one byte.
		mov al, byte ptr [esi + 3]
		and edx, ecx
		mov byte ptr [edi + 3], al
		dec esi
		shr ecx, 2
		dec edi
		cmp ecx, 8
		jb downWords
		std
		rep movsd
		cld
		jmp dword ptr [TrailDownVec + edx*4]
		_emit 0x8d		// lea ecx, [ecx]
		_emit 0x49
		_emit 0x00
	LeadDown2:
		// Remainder 2: two bytes.
		mov al, byte ptr [esi + 3]
		and edx, ecx
		mov byte ptr [edi + 3], al
		mov al, byte ptr [esi + 2]
		shr ecx, 2
		mov byte ptr [edi + 2], al
		sub esi, 2
		sub edi, 2
		cmp ecx, 8
		jb downWords
		std
		rep movsd
		cld
		jmp dword ptr [TrailDownVec + edx*4]
		nop
	LeadDown3:
		// Remainder 3: three bytes.
		mov al, byte ptr [esi + 3]
		and edx, ecx
		mov byte ptr [edi + 3], al
		mov al, byte ptr [esi + 2]
		mov byte ptr [edi + 2], al
		mov al, byte ptr [esi + 1]
		shr ecx, 2
		mov byte ptr [edi + 1], al
		sub esi, 3
		sub edi, 3
		cmp ecx, 8
		jb downWords
		std
		rep movsd
		cld
		jmp dword ptr [TrailDownVec + edx*4]
		_emit 0x8d		// lea ecx, [ecx]
		_emit 0x49
		_emit 0x00
	UnwindDownVec:
		// By the number of words left, from 7 to 0. A table of addresses, not code.
		_emit 0x44		// 0x00736844, UnwindDown7
		_emit 0x68
		_emit 0x73
		_emit 0x00
		_emit 0x4c		// 0x0073684c, UnwindDown6
		_emit 0x68
		_emit 0x73
		_emit 0x00
		_emit 0x54		// 0x00736854, UnwindDown5
		_emit 0x68
		_emit 0x73
		_emit 0x00
		_emit 0x5c		// 0x0073685c, UnwindDown4
		_emit 0x68
		_emit 0x73
		_emit 0x00
		_emit 0x64		// 0x00736864, UnwindDown3
		_emit 0x68
		_emit 0x73
		_emit 0x00
		_emit 0x6c		// 0x0073686c, UnwindDown2
		_emit 0x68
		_emit 0x73
		_emit 0x00
		_emit 0x74		// 0x00736874, UnwindDown1
		_emit 0x68
		_emit 0x73
		_emit 0x00
		_emit 0x87		// 0x00736887, UnwindDown0
		_emit 0x68
		_emit 0x73
		_emit 0x00
	UnwindDown7:
		// One move for each word left, the lowest last.
		mov eax, dword ptr [esi + ecx*4 + 0x1c]
		mov dword ptr [edi + ecx*4 + 0x1c], eax
	UnwindDown6:
		mov eax, dword ptr [esi + ecx*4 + 0x18]
		mov dword ptr [edi + ecx*4 + 0x18], eax
	UnwindDown5:
		mov eax, dword ptr [esi + ecx*4 + 0x14]
		mov dword ptr [edi + ecx*4 + 0x14], eax
	UnwindDown4:
		mov eax, dword ptr [esi + ecx*4 + 0x10]
		mov dword ptr [edi + ecx*4 + 0x10], eax
	UnwindDown3:
		mov eax, dword ptr [esi + ecx*4 + 0xc]
		mov dword ptr [edi + ecx*4 + 0xc], eax
	UnwindDown2:
		mov eax, dword ptr [esi + ecx*4 + 8]
		mov dword ptr [edi + ecx*4 + 8], eax
	UnwindDown1:
		mov eax, dword ptr [esi + ecx*4 + 4]
		mov dword ptr [edi + ecx*4 + 4], eax
		lea eax, [ecx*4]
		add esi, eax
		add edi, eax
	UnwindDown0:
		jmp dword ptr [TrailDownVec + edx*4]
		mov edi, edi
	TrailDownVec:
		// By the number of bytes left, 0 to 3. A table of addresses, not code.
		_emit 0xa0		// 0x007368a0, TrailDown0
		_emit 0x68
		_emit 0x73
		_emit 0x00
		_emit 0xa8		// 0x007368a8, TrailDown1
		_emit 0x68
		_emit 0x73
		_emit 0x00
		_emit 0xb8		// 0x007368b8, TrailDown2
		_emit 0x68
		_emit 0x73
		_emit 0x00
		_emit 0xcc		// 0x007368cc, TrailDown3
		_emit 0x68
		_emit 0x73
		_emit 0x00
	TrailDown0:
		// None left. Return to.
		mov eax, dword ptr [ebp + 8]
		pop esi
		pop edi
		leave
		ret
		nop
	TrailDown1:
		// One byte left.
		mov al, byte ptr [esi + 3]
		mov byte ptr [edi + 3], al
		mov eax, dword ptr [ebp + 8]
		pop esi
		pop edi
		leave
		ret
		_emit 0x8d		// lea ecx, [ecx]
		_emit 0x49
		_emit 0x00
	TrailDown2:
		// Two.
		mov al, byte ptr [esi + 3]
		mov byte ptr [edi + 3], al
		mov al, byte ptr [esi + 2]
		mov byte ptr [edi + 2], al
		mov eax, dword ptr [ebp + 8]
		pop esi
		pop edi
		leave
		ret
		nop
	TrailDown3:
		// Three.
		mov al, byte ptr [esi + 3]
		mov byte ptr [edi + 3], al
		mov al, byte ptr [esi + 2]
		mov byte ptr [edi + 2], al
		mov al, byte ptr [esi + 1]
		mov byte ptr [edi + 1], al
		mov eax, dword ptr [ebp + 8]
		pop esi
		pop edi
		leave
		ret
	}
}

#include <stdio.h>

void fn_0073a9ef(void* stream);
void fn_0073aa41(void* stream);
size_t fn_00736914(const void* buffer, size_t size, size_t count, FILE* stream);

// FUNCTION: STARFLEETOP 0x007368e5
extern "C" size_t __cdecl fwrite(const void* buffer, size_t size, size_t count, FILE* stream)
{
	fn_0073a9ef(stream);
	size_t written = fn_00736914(buffer, size, count, stream);
	fn_0073aa41(stream);
	return written;
}

#include <string.h>

int fn_00736d20(FILE* stream);
int fn_0073c2f9(int fd, const void* buf, unsigned int count);
int fn_0073c1e1(int ch, FILE* stream);

// HYPOTHESIS: the unlocked writer called by fwrite. It reports whole
// items even after a direct write transfers only part of the block.
// FUNCTION: STARFLEETOP 0x00736914
size_t fn_00736914(const void* buffer, size_t size, size_t count, FILE* stream)
{
	size_t total = size * count;
	const char* src = (const char*)buffer;
	size_t remaining = total;
	if (!remaining)
		return 0;
	size_t block = (stream->_flag & 0x10c) ? stream->_bufsiz : 4096;
	while (remaining)
	{
		if ((stream->_flag & 0x108) && stream->_cnt)
		{
			size_t n = remaining < (size_t)stream->_cnt ? remaining : stream->_cnt;
			memcpy(stream->_ptr, src, n);
			stream->_cnt -= n;
			stream->_ptr += n;
			remaining -= n;
			src += n;
		}
		else if (remaining >= block)
		{
			if ((stream->_flag & 0x108) && fn_00736d20(stream))
				return (total - remaining) / size;
			size_t n = block ? remaining - remaining % block : remaining;
			int written = fn_0073c2f9(stream->_file, src, n);
			if (written != -1)
			{
				src += written;
				remaining -= written;
				if ((size_t)written >= n)
					continue;
			}
			stream->_flag |= 0x20;
			return (total - remaining) / size;
		}
		else
		{
			if (fn_0073c1e1(*src, stream) == EOF)
				return (total - remaining) / size;
			++src;
			--remaining;
			block = stream->_bufsiz;
			if ((int)block <= 0)
				block = 1;
		}
	}
	return count;
}

// 0x0040350a uses the low byte on success and tests against EOF.
// FUNCTION: STARFLEETOP 0x00736a1e
int fn_00736a1e(int ch, FILE* stream)
{
	fn_0073a9ef(stream);
	int result = --stream->_cnt >= 0
		? (unsigned char)(*stream->_ptr++ = (char)ch)
		: fn_0073c1e1(ch, stream);
	fn_0073aa41(stream);
	return result;
}

int fn_00736a82(int ch, FILE* stream);

// FUNCTION: STARFLEETOP 0x00736a59
int fn_00736a59(int ch, FILE* stream)
{
	fn_0073a9ef(stream);
	int result = fn_00736a82(ch, stream);
	fn_0073aa41(stream);
	return result;
}

void fn_0073c4e9(FILE* stream);

// HYPOTHESIS: unlocked byte pushback for 0x00736a59. A string stream can
// only back up over the same byte, since its input may be read-only.
// FUNCTION: STARFLEETOP 0x00736a82
int fn_00736a82(int ch, FILE* stream)
{
	if (ch == EOF || !(stream->_flag & 1) && (!(stream->_flag & 0x80) || stream->_flag & 2))
		return EOF;
	if (!stream->_base)
		fn_0073c4e9(stream);
	if (stream->_ptr == stream->_base)
	{
		if (stream->_cnt)
			return EOF;
		++stream->_ptr;
	}
	if (stream->_flag & 0x40)
	{
		if (*--stream->_ptr != (char)ch)
		{
			++stream->_ptr;
			return EOF;
		}
	}
	else
		*--stream->_ptr = (char)ch;
	++stream->_cnt;
	stream->_flag &= ~0x10;
	stream->_flag |= 1;
	return ch & 0xff;
}

int fn_0073c52d(FILE* stream);

// FUNCTION: STARFLEETOP 0x00736af0
extern "C" int __cdecl fgetc(FILE* stream)
{
	fn_0073a9ef(stream);
	int result = --stream->_cnt >= 0
		? (unsigned char)*stream->_ptr++
		: fn_0073c52d(stream);
	fn_0073aa41(stream);
	return result;
}

__int64 fn_0073c609(FILE* stream);

// HYPOTHESIS: a 64-bit file position, with all bits set on failure.
// FUNCTION: STARFLEETOP 0x00736b21
int fn_00736b21(FILE* stream, fpos_t* position)
{
	*position = fn_0073c609(stream);
	return *position == -1 ? -1 : 0;
}

int fn_00736b6f(FILE* stream, long offset, int origin);

// FUNCTION: STARFLEETOP 0x00736b43
extern "C" int __cdecl fseek(FILE* stream, long offset, int origin)
{
	fn_0073a9ef(stream);
	int result = fn_00736b6f(stream, offset, origin);
	fn_0073aa41(stream);
	return result;
}

#include <errno.h>

long fn_00739bad(FILE* stream);
long fn_0073c7c1(int fd, long offset, int origin);

// HYPOTHESIS: the unlocked fseek path resolves relative seeks before flushing.
// FUNCTION: STARFLEETOP 0x00736b6f
int fn_00736b6f(FILE* stream, long offset, int origin)
{
	if (!(stream->_flag & 0x83) || (origin != SEEK_SET && origin != SEEK_CUR && origin != SEEK_END))
	{
		errno = EINVAL;
		return -1;
	}
	stream->_flag &= ~0x10;
	if (origin == SEEK_CUR)
	{
		offset += fn_00739bad(stream);
		origin = SEEK_SET;
	}
	fn_00736d20(stream);
	if (stream->_flag & 0x80)
		stream->_flag &= ~3;
	else if ((stream->_flag & 1) && (stream->_flag & 8) && !(stream->_flag & 0x400))
		stream->_bufsiz = 512;
	return fn_0073c7c1(stream->_file, offset, origin) == -1 ? -1 : 0;
}

// HYPOTHESIS: the two words read through the second argument hold a file position.
int fn_0073c899(FILE* stream, __int64 offset, int origin);

// FUNCTION: STARFLEETOP 0x00736bfc
int fn_00736bfc(FILE* stream, const fpos_t* position)
{
	return fn_0073c899(stream, *position, SEEK_SET);
}

#include <stdlib.h>

void fn_0073c959(FILE* stream);
extern int g_00c7fee0;

// HYPOTHESIS: 0x0074e321 passes the buffer and mode to setvbuf.
// An unbuffered stream uses the two-byte buffer inside the FILE.
// FUNCTION: STARFLEETOP 0x00736c14
int fn_00736c14(FILE* stream, char* buffer, int mode, unsigned int size)
{
	int result = 0;
	if (mode != _IONBF && (size < 2 || size > 0x7fffffff || (mode != _IOFBF && mode != _IOLBF)))
		return -1;
	size &= ~1;
	fn_0073a9ef(stream);
	fn_00736d20(stream);
	fn_0073c959(stream);
	stream->_flag &= ~0x3d0c;
	if (mode & _IONBF)
	{
		stream->_flag |= _IONBF;
		buffer = (char*)&stream->_charbuf;
		size = 2;
	}
	else if (!buffer)
	{
		buffer = (char*)malloc(size);
		if (!buffer)
		{
			++g_00c7fee0;
			result = -1;
		}
		else
			stream->_flag |= 0x408;
	}
	else
		stream->_flag |= 0x500;
	if (!result)
	{
		stream->_cnt = 0;
		stream->_bufsiz = size;
		stream->_ptr = stream->_base = buffer;
	}
	fn_0073aa41(stream);
	return result;
}

int fn_00736d85(int mode);
int fn_00736cf2(FILE* stream);

// FUNCTION: STARFLEETOP 0x00736cc3
extern "C" int __cdecl fflush(FILE* stream)
{
	if (!stream)
		return fn_00736d85(0);
	fn_0073a9ef(stream);
	int result = fn_00736cf2(stream);
	fn_0073aa41(stream);
	return result;
}

int fn_0073c984(int fd);

// HYPOTHESIS: the extra flush at 0x4000 commits the stream's descriptor.
// FUNCTION: STARFLEETOP 0x00736cf2
int fn_00736cf2(FILE* stream)
{
	if (fn_00736d20(stream))
		return EOF;
	if (stream->_flag & 0x4000)
		return fn_0073c984(stream->_file) ? EOF : 0;
	return 0;
}

// HYPOTHESIS: flush a buffered writer and reset the buffer even on a short write.
// FUNCTION: STARFLEETOP 0x00736d20
int fn_00736d20(FILE* stream)
{
	int result = 0;
	if ((stream->_flag & 3) == 2 && (stream->_flag & 0x108))
	{
		int length = stream->_ptr - stream->_base;
		if (length > 0)
		{
			if (fn_0073c2f9(stream->_file, stream->_base, length) == length)
			{
				if (stream->_flag & 0x80)
					stream->_flag &= ~2;
			}
			else
			{
				stream->_flag |= 0x20;
				result = EOF;
			}
		}
	}
	stream->_ptr = stream->_base;
	stream->_cnt = 0;
	return result;
}

// FUNCTION: STARFLEETOP 0x00736d7c
int fn_00736d7c()
{
	return fn_00736d85(1);
}

extern FILE** g_00c81d60;
extern int g_00c82d80;
void fn_0073b130(int index);
void fn_0073b191(int index);
void fn_0073aa1e(int index, FILE* stream);
void fn_0073aa70(int index, FILE* stream);

// HYPOTHESIS: 0x00736cc3 passes zero for fflush(NULL). 0x00736d7c
// requests a count instead. Recheck the stream after locking it.
// FUNCTION: STARFLEETOP 0x00736d85
int fn_00736d85(int all)
{
	int count = 0;
	int error = 0;
	fn_0073b130(2);
	for (int i = 0; i < g_00c82d80; ++i)
	{
		if (!g_00c81d60[i] || !(g_00c81d60[i]->_flag & 0x83))
			continue;
		fn_0073aa1e(i, g_00c81d60[i]);
		if (g_00c81d60[i]->_flag & 0x83)
		{
			if (all == 1)
			{
				if (fn_00736cf2(g_00c81d60[i]) != EOF)
					++count;
			}
			else if (!all && (g_00c81d60[i]->_flag & 2) && fn_00736cf2(g_00c81d60[i]) == EOF)
				error = EOF;
		}
		fn_0073aa70(i, g_00c81d60[i]);
	}
	fn_0073b191(2);
	return all == 1 ? count : error;
}

// X86-ASSEMBLY: a port to any other processor must replace this function.
// Does: Fills a block of memory with one byte value.
// In: to, the block; value, whose lowest byte is used; count, the number of bytes: on the
//   stack (the normal C convention).
// Out: eax is to.
// Changes: eax, ecx, edx and the flags, as any C function may.
// Uses: x86.
// Replace with: memset from the standard C library (<string.h>).
// Evidence: the compiler library's own symbol, _memset: the code of memset.obj in LIBCMT.LIB
//   is the code here.
extern "C" __declspec(naked)
// FUNCTION: STARFLEETOP 0x00736e30
void* __cdecl memset(void* to, int value, size_t count)
{
	__asm
	{
		// edx = count, ecx = to.
		mov edx, dword ptr [esp + 0xc]
		mov ecx, dword ptr [esp + 4]
		test edx, edx
		je nothing
		// al = value. Fewer than 4 bytes: one at a time.
		xor eax, eax
		mov al, byte ptr [esp + 8]
		push edi
		mov edi, ecx
		cmp edx, 4
		jb last
		// The bytes up to the next address divisible by 4.
		neg ecx
		and ecx, 3
		je words
		sub edx, ecx
	single:
		mov byte ptr [edi], al
		inc edi
		dec ecx
		jne single
	words:
		// Repeat the byte in all four bytes of eax, and store whole words.
		mov ecx, eax
		shl eax, 8
		add eax, ecx
		mov ecx, eax
		shl eax, 0x10
		add eax, ecx
		mov ecx, edx
		and edx, 3
		shr ecx, 2
		je last
		rep stosd
		test edx, edx
		je done
	last:
		// The 1 to 3 bytes left.
		mov byte ptr [edi], al
		inc edi
		dec edx
		jne last
	done:
		// Return to.
		mov eax, dword ptr [esp + 8]
		pop edi
		ret
	nothing:
		mov eax, dword ptr [esp + 4]
		ret
	}
}

// X86-ASSEMBLY: a port to any other processor must replace this function.
// Does: Copies a block of bytes. The two blocks may overlap.
// In: to, where the copy goes; from, the bytes to copy; count, how many: on the stack (the
//   normal C convention).
// Out: eax is to.
// Changes: eax, ecx, edx and the flags, as any C function may.
// Uses: x86.
// Replace with: memmove from the standard C library (<string.h>).
// Evidence: the compiler library's own symbol, _memmove: the code of memmove.obj in
//   LIBCMT.LIB is the code here.
// Unclaimed (STARFLEETOP 0x00736e90): the bytes are the original's 821, but the six tables hold the
// original's addresses as plain numbers, because this compiler's assembler cannot write the
// address of a label there. The code runs only where the original has it, and a claim would tell a
// consumer that it may link the function at another address.
extern "C" __declspec(naked)
void* __cdecl memmove(void* to, const void* from, size_t count)
{
	__asm
	{
		push ebp
		mov ebp, esp
		push edi
		push esi
		// esi = from, ecx = count, edi = to.
		mov esi, dword ptr [ebp + 0xc]
		mov ecx, dword ptr [ebp + 0x10]
		mov edi, dword ptr [ebp + 8]
		// If to lies inside the source, the bytes must be copied from the last to the first,
		// or the copy would overwrite what it has yet to read.
		mov eax, ecx
		mov edx, ecx
		add eax, esi
		cmp edi, esi
		jbe up
		cmp edi, eax
		jb down
	up:
		// Upwards. Is to divisible by 4? Then copy whole words of 4 bytes, and at the end the
		// 0 to 3 bytes left.
		test edi, 3
		jne upAlign
		shr ecx, 2
		and edx, 3
		cmp ecx, 8
		jb upWords
		rep movsd
		jmp dword ptr [TrailUpVec + edx*4]
	upAlign:
		// No: copy 1 to 3 bytes first. Fewer than 4 bytes in all go straight to the last step.
		mov eax, edi
		mov edx, 3
		sub ecx, 4
		jb upFew
		and eax, 3
		add ecx, eax
		jmp dword ptr [LeadUpVec - 4 + eax*4]
	upFew:
		jmp dword ptr [TrailUpVec + 16 + ecx*4]
		nop
	upWords:
		// Fewer than 8 words: into the row of single moves at UnwindUp7.
		jmp dword ptr [UnwindUpVec + ecx*4]
		nop
	LeadUpVec:
		// Where to go on, by the address of the target divided by 4: remainder 1, 2 or 3. A
		// table of addresses, not code.
		_emit 0x00		// 0x00736f00, LeadUp1
		_emit 0x6f
		_emit 0x73
		_emit 0x00
		_emit 0x2c		// 0x00736f2c, LeadUp2
		_emit 0x6f
		_emit 0x73
		_emit 0x00
		_emit 0x50		// 0x00736f50, LeadUp3
		_emit 0x6f
		_emit 0x73
		_emit 0x00
	LeadUp1:
		// Remainder 1: three bytes to the next word.
		and edx, ecx
		mov al, byte ptr [esi]
		mov byte ptr [edi], al
		mov al, byte ptr [esi + 1]
		mov byte ptr [edi + 1], al
		mov al, byte ptr [esi + 2]
		shr ecx, 2
		mov byte ptr [edi + 2], al
		add esi, 3
		add edi, 3
		cmp ecx, 8
		jb upWords
		rep movsd
		jmp dword ptr [TrailUpVec + edx*4]
		_emit 0x8d		// lea ecx, [ecx]
		_emit 0x49
		_emit 0x00
	LeadUp2:
		// Remainder 2: two bytes.
		and edx, ecx
		mov al, byte ptr [esi]
		mov byte ptr [edi], al
		mov al, byte ptr [esi + 1]
		shr ecx, 2
		mov byte ptr [edi + 1], al
		add esi, 2
		add edi, 2
		cmp ecx, 8
		jb upWords
		rep movsd
		jmp dword ptr [TrailUpVec + edx*4]
		nop
	LeadUp3:
		// Remainder 3: one byte.
		and edx, ecx
		mov al, byte ptr [esi]
		mov byte ptr [edi], al
		inc esi
		shr ecx, 2
		inc edi
		cmp ecx, 8
		jb upWords
		rep movsd
		jmp dword ptr [TrailUpVec + edx*4]
		_emit 0x8d		// lea ecx, [ecx]
		_emit 0x49
		_emit 0x00
	UnwindUpVec:
		// By the number of words left, 0 to 7. A table of addresses, not code.
		_emit 0xcf		// 0x00736fcf, UnwindUp0
		_emit 0x6f
		_emit 0x73
		_emit 0x00
		_emit 0xbc		// 0x00736fbc, UnwindUp1
		_emit 0x6f
		_emit 0x73
		_emit 0x00
		_emit 0xb4		// 0x00736fb4, UnwindUp2
		_emit 0x6f
		_emit 0x73
		_emit 0x00
		_emit 0xac		// 0x00736fac, UnwindUp3
		_emit 0x6f
		_emit 0x73
		_emit 0x00
		_emit 0xa4		// 0x00736fa4, UnwindUp4
		_emit 0x6f
		_emit 0x73
		_emit 0x00
		_emit 0x9c		// 0x00736f9c, UnwindUp5
		_emit 0x6f
		_emit 0x73
		_emit 0x00
		_emit 0x94		// 0x00736f94, UnwindUp6
		_emit 0x6f
		_emit 0x73
		_emit 0x00
		_emit 0x8c		// 0x00736f8c, UnwindUp7
		_emit 0x6f
		_emit 0x73
		_emit 0x00
	UnwindUp7:
		// One move for each word left, the highest first.
		mov eax, dword ptr [esi + ecx*4 - 0x1c]
		mov dword ptr [edi + ecx*4 - 0x1c], eax
	UnwindUp6:
		mov eax, dword ptr [esi + ecx*4 - 0x18]
		mov dword ptr [edi + ecx*4 - 0x18], eax
	UnwindUp5:
		mov eax, dword ptr [esi + ecx*4 - 0x14]
		mov dword ptr [edi + ecx*4 - 0x14], eax
	UnwindUp4:
		mov eax, dword ptr [esi + ecx*4 - 0x10]
		mov dword ptr [edi + ecx*4 - 0x10], eax
	UnwindUp3:
		mov eax, dword ptr [esi + ecx*4 - 0xc]
		mov dword ptr [edi + ecx*4 - 0xc], eax
	UnwindUp2:
		mov eax, dword ptr [esi + ecx*4 - 8]
		mov dword ptr [edi + ecx*4 - 8], eax
	UnwindUp1:
		mov eax, dword ptr [esi + ecx*4 - 4]
		mov dword ptr [edi + ecx*4 - 4], eax
		lea eax, [ecx*4]
		add esi, eax
		add edi, eax
	UnwindUp0:
		// Now the bytes left.
		jmp dword ptr [TrailUpVec + edx*4]
		_emit 0x8b		// mov edi, edi
		_emit 0xff
	TrailUpVec:
		// By the number of bytes left, 0 to 3. A table of addresses, not code.
		_emit 0xe8		// 0x00736fe8, TrailUp0
		_emit 0x6f
		_emit 0x73
		_emit 0x00
		_emit 0xf0		// 0x00736ff0, TrailUp1
		_emit 0x6f
		_emit 0x73
		_emit 0x00
		_emit 0xfc		// 0x00736ffc, TrailUp2
		_emit 0x6f
		_emit 0x73
		_emit 0x00
		_emit 0x10		// 0x00737010, TrailUp3
		_emit 0x70
		_emit 0x73
		_emit 0x00
	TrailUp0:
		// None left. Return to.
		mov eax, dword ptr [ebp + 8]
		pop esi
		pop edi
		leave
		ret
		nop
	TrailUp1:
		// One byte left.
		mov al, byte ptr [esi]
		mov byte ptr [edi], al
		mov eax, dword ptr [ebp + 8]
		pop esi
		pop edi
		leave
		ret
		nop
	TrailUp2:
		// Two.
		mov al, byte ptr [esi]
		mov byte ptr [edi], al
		mov al, byte ptr [esi + 1]
		mov byte ptr [edi + 1], al
		mov eax, dword ptr [ebp + 8]
		pop esi
		pop edi
		leave
		ret
		_emit 0x8d		// lea ecx, [ecx]
		_emit 0x49
		_emit 0x00
	TrailUp3:
		// Three.
		mov al, byte ptr [esi]
		mov byte ptr [edi], al
		mov al, byte ptr [esi + 1]
		mov byte ptr [edi + 1], al
		mov al, byte ptr [esi + 2]
		mov byte ptr [edi + 2], al
		mov eax, dword ptr [ebp + 8]
		pop esi
		pop edi
		leave
		ret
		nop
	down:
		// Downwards: the same from the end. The flag that makes string instructions run
		// downwards is set for the copy alone.
		lea esi, [ecx + esi - 4]
		lea edi, [ecx + edi - 4]
		test edi, 3
		jne downAlign
		shr ecx, 2
		and edx, 3
		cmp ecx, 8
		jb downWords
		std
		rep movsd
		cld
		jmp dword ptr [TrailDownVec + edx*4]
		_emit 0x8b		// mov edi, edi
		_emit 0xff
	downWords:
		// Fewer than 8 words.
		neg ecx
		jmp dword ptr [UnwindDownVec + 28 + ecx*4]
		_emit 0x8d		// lea ecx, [ecx]
		_emit 0x49
		_emit 0x00
	downAlign:
		// The end of the target is not divisible by 4.
		mov eax, edi
		mov edx, 3
		cmp ecx, 4
		jb downFew
		and eax, 3
		sub ecx, eax
		jmp dword ptr [LeadDownVec - 4 + eax*4]
	downFew:
		jmp dword ptr [TrailDownVec + ecx*4]
		nop
	LeadDownVec:
		// As LeadUpVec, for copying downwards. A table of addresses, not code.
		_emit 0x88		// 0x00737088, LeadDown1
		_emit 0x70
		_emit 0x73
		_emit 0x00
		_emit 0xa8		// 0x007370a8, LeadDown2
		_emit 0x70
		_emit 0x73
		_emit 0x00
		_emit 0xd0		// 0x007370d0, LeadDown3
		_emit 0x70
		_emit 0x73
		_emit 0x00
	LeadDown1:
		// Remainder 1: one byte.
		mov al, byte ptr [esi + 3]
		and edx, ecx
		mov byte ptr [edi + 3], al
		dec esi
		shr ecx, 2
		dec edi
		cmp ecx, 8
		jb downWords
		std
		rep movsd
		cld
		jmp dword ptr [TrailDownVec + edx*4]
		_emit 0x8d		// lea ecx, [ecx]
		_emit 0x49
		_emit 0x00
	LeadDown2:
		// Remainder 2: two bytes.
		mov al, byte ptr [esi + 3]
		and edx, ecx
		mov byte ptr [edi + 3], al
		mov al, byte ptr [esi + 2]
		shr ecx, 2
		mov byte ptr [edi + 2], al
		sub esi, 2
		sub edi, 2
		cmp ecx, 8
		jb downWords
		std
		rep movsd
		cld
		jmp dword ptr [TrailDownVec + edx*4]
		nop
	LeadDown3:
		// Remainder 3: three bytes.
		mov al, byte ptr [esi + 3]
		and edx, ecx
		mov byte ptr [edi + 3], al
		mov al, byte ptr [esi + 2]
		mov byte ptr [edi + 2], al
		mov al, byte ptr [esi + 1]
		shr ecx, 2
		mov byte ptr [edi + 1], al
		sub esi, 3
		sub edi, 3
		cmp ecx, 8
		jb downWords
		std
		rep movsd
		cld
		jmp dword ptr [TrailDownVec + edx*4]
		_emit 0x8d		// lea ecx, [ecx]
		_emit 0x49
		_emit 0x00
	UnwindDownVec:
		// By the number of words left, from 7 to 0. A table of addresses, not code.
		_emit 0x24		// 0x00737124, UnwindDown7
		_emit 0x71
		_emit 0x73
		_emit 0x00
		_emit 0x2c		// 0x0073712c, UnwindDown6
		_emit 0x71
		_emit 0x73
		_emit 0x00
		_emit 0x34		// 0x00737134, UnwindDown5
		_emit 0x71
		_emit 0x73
		_emit 0x00
		_emit 0x3c		// 0x0073713c, UnwindDown4
		_emit 0x71
		_emit 0x73
		_emit 0x00
		_emit 0x44		// 0x00737144, UnwindDown3
		_emit 0x71
		_emit 0x73
		_emit 0x00
		_emit 0x4c		// 0x0073714c, UnwindDown2
		_emit 0x71
		_emit 0x73
		_emit 0x00
		_emit 0x54		// 0x00737154, UnwindDown1
		_emit 0x71
		_emit 0x73
		_emit 0x00
		_emit 0x67		// 0x00737167, UnwindDown0
		_emit 0x71
		_emit 0x73
		_emit 0x00
	UnwindDown7:
		// One move for each word left, the lowest last.
		mov eax, dword ptr [esi + ecx*4 + 0x1c]
		mov dword ptr [edi + ecx*4 + 0x1c], eax
	UnwindDown6:
		mov eax, dword ptr [esi + ecx*4 + 0x18]
		mov dword ptr [edi + ecx*4 + 0x18], eax
	UnwindDown5:
		mov eax, dword ptr [esi + ecx*4 + 0x14]
		mov dword ptr [edi + ecx*4 + 0x14], eax
	UnwindDown4:
		mov eax, dword ptr [esi + ecx*4 + 0x10]
		mov dword ptr [edi + ecx*4 + 0x10], eax
	UnwindDown3:
		mov eax, dword ptr [esi + ecx*4 + 0xc]
		mov dword ptr [edi + ecx*4 + 0xc], eax
	UnwindDown2:
		mov eax, dword ptr [esi + ecx*4 + 8]
		mov dword ptr [edi + ecx*4 + 8], eax
	UnwindDown1:
		mov eax, dword ptr [esi + ecx*4 + 4]
		mov dword ptr [edi + ecx*4 + 4], eax
		lea eax, [ecx*4]
		add esi, eax
		add edi, eax
	UnwindDown0:
		jmp dword ptr [TrailDownVec + edx*4]
		mov edi, edi
	TrailDownVec:
		// By the number of bytes left, 0 to 3. A table of addresses, not code.
		_emit 0x80		// 0x00737180, TrailDown0
		_emit 0x71
		_emit 0x73
		_emit 0x00
		_emit 0x88		// 0x00737188, TrailDown1
		_emit 0x71
		_emit 0x73
		_emit 0x00
		_emit 0x98		// 0x00737198, TrailDown2
		_emit 0x71
		_emit 0x73
		_emit 0x00
		_emit 0xac		// 0x007371ac, TrailDown3
		_emit 0x71
		_emit 0x73
		_emit 0x00
	TrailDown0:
		// None left. Return to.
		mov eax, dword ptr [ebp + 8]
		pop esi
		pop edi
		leave
		ret
		nop
	TrailDown1:
		// One byte left.
		mov al, byte ptr [esi + 3]
		mov byte ptr [edi + 3], al
		mov eax, dword ptr [ebp + 8]
		pop esi
		pop edi
		leave
		ret
		_emit 0x8d		// lea ecx, [ecx]
		_emit 0x49
		_emit 0x00
	TrailDown2:
		// Two.
		mov al, byte ptr [esi + 3]
		mov byte ptr [edi + 3], al
		mov al, byte ptr [esi + 2]
		mov byte ptr [edi + 2], al
		mov eax, dword ptr [ebp + 8]
		pop esi
		pop edi
		leave
		ret
		nop
	TrailDown3:
		// Three.
		mov al, byte ptr [esi + 3]
		mov byte ptr [edi + 3], al
		mov al, byte ptr [esi + 2]
		mov byte ptr [edi + 2], al
		mov al, byte ptr [esi + 1]
		mov byte ptr [edi + 1], al
		mov eax, dword ptr [ebp + 8]
		pop esi
		pop edi
		leave
		ret
	}
}
