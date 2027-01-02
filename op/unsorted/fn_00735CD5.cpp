// Unit:      unsorted/fn_00735CD5.cpp
// Functions: 0x00735cd5 to 0x00735fbb, 15 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)

#include <excpt.h>
#include <string.h>

#include "unsorted/TranslatorGuardRN.h"
#include "unsorted/type_info.h"

void fn_00735d07();
int fn_0073b1f6();
void fn_0073b1a6();
extern int g_00c7fea8;
typedef int (__cdecl *tExitFunc_00735dbd)(void);
tExitFunc_00735dbd fn_00735d3f(tExitFunc_00735dbd func);

// FUNCTION: STARFLEETOP 0x00735cd5
int type_info::operator==( const type_info& rhs ) const
{
	return strcmp( rhs._m_d_name + 1, _m_d_name + 1 ) ? 0 : 1;
}

// The C library's number conversions, and the table its printing and reading code calls them
// through.
extern "C" void _cfltcvt();
extern "C" void _fassign();
void fn_0073b21f();
void fn_0073b279();
void fn_0073b2c7();
typedef void (*tConversion_00735d07)();
extern tConversion_00735d07 g_0088f130[6];

// X86-ASSEMBLY: a port to any other processor must replace this function.
// Does: Prepares the floating-point part of the C library when the program starts: sets up
//   number conversions, tests for a Pentium that divides wrongly, sets the usual settings,
//   and clears any errors the floating-point unit has noted. Only that last step is assembly.
// In: nothing.
// Out: nothing.
// Changes: g_00c7fea8 (1 on a faulty Pentium), the floating-point settings and errors, and
//   what any C function may.
// Uses: x86, x87
// Replace with: nothing. The C library of a port's compiler prepares its own floating-point
//   part; the game does not call this itself.
// Evidence: the compiler library's own symbol, __fpmath: the code of fpinit.obj in LIBCMT.LIB
//   is the code here.
// FUNCTION: STARFLEETOP 0x00735cf0
extern "C" void _fpmath()
{
	fn_00735d07();
	g_00c7fea8 = fn_0073b1f6();
	fn_0073b1a6();
	// Forget the errors the floating-point unit has noted so far.
	__asm fnclex
}

// FUNCTION: STARFLEETOP 0x00735d07
void fn_00735d07()
{
	g_0088f130[0] = _cfltcvt;
	g_0088f130[1] = fn_0073b279;
	g_0088f130[2] = _fassign;
	g_0088f130[3] = fn_0073b21f;
	g_0088f130[4] = fn_0073b2c7;
	g_0088f130[5] = _cfltcvt;
}

// HYPOTHESIS: the exit table spans these pointers. The helpers take and release lock 13.
extern tExitFunc_00735dbd *g_00c81d5c;
extern tExitFunc_00735dbd *g_00c81d58;
void fn_0073b739();
void fn_0073b742();
unsigned long fn_0072f110(void *memory);
extern "C" void *__cdecl realloc(void *memory, unsigned int bytes);

// HYPOTHESIS: register an exit callback, growing the table by four entries if necessary.
// FUNCTION: STARFLEETOP 0x00735d3f
tExitFunc_00735dbd fn_00735d3f(tExitFunc_00735dbd func)
{
	fn_0073b739();
	tExitFunc_00735dbd result;
	if (fn_0072f110(g_00c81d5c) < (unsigned long)((char *)g_00c81d58 - (char *)g_00c81d5c) + sizeof(func))
	{
		tExitFunc_00735dbd *next = (tExitFunc_00735dbd *)realloc(g_00c81d5c, fn_0072f110(g_00c81d5c) + 4 * sizeof(func));
		if (!next)
		{
			result = 0;
			goto done;
		}
		g_00c81d58 = next + (g_00c81d58 - g_00c81d5c);
		g_00c81d5c = next;
	}
	*g_00c81d58++ = func;
	result = func;
done:
	fn_0073b742();
	return result;
}

// FUNCTION: STARFLEETOP 0x00735dbd
extern "C" int __cdecl atexit(void (__cdecl *func)(void))
{
	return fn_00735d3f((tExitFunc_00735dbd)func) == 0 ? -1 : 0;
}

// X86-ASSEMBLY: a port to any other processor must replace this function.
// Does: Counts the characters of a string, up to the zero byte that ends it.
// In: string, ended by a zero byte, on the stack (the normal C convention).
// Out: eax is the count.
// Changes: eax, ecx, edx and the flags, as any C function may.
// Uses: x86.
// Replace with: strlen from the standard C library (<string.h>).
// Evidence: the compiler library's own symbol, _strlen: the code of strlen.obj in LIBCMT.LIB
//   is the code here.
extern "C" __declspec(naked)
// FUNCTION: STARFLEETOP 0x00735e00
size_t __cdecl strlen(const char* string)
{
	__asm
	{
		// ecx = string. One character at a time until the address is divisible by 4.
		mov ecx, dword ptr [esp + 4]
		test ecx, 3
		je four
	single:
		mov al, byte ptr [ecx]
		inc ecx
		test al, al
		je endsAt3
		test ecx, 3
		jne single
		// Does nothing: it only fills space.
		_emit 0x05		// add eax, 0
		_emit 0x00
		_emit 0x00
		_emit 0x00
		_emit 0x00
	four:
		// Four characters at once: adding 0x7efefeff and comparing the carries tells whether
		// one of the four bytes may be 0.
		mov eax, dword ptr [ecx]
		mov edx, 0x7efefeff
		add edx, eax
		xor eax, 0xffffffff
		xor eax, edx
		add ecx, 4
		test eax, 0x81010100
		je four
		// One may be: look at each byte in turn. If none is 0 after all, go on.
		mov eax, dword ptr [ecx - 4]
		test al, al
		je endsAt0
		test ah, ah
		je endsAt1
		test eax, 0xff0000
		je endsAt2
		test eax, 0xff000000
		je endsAt3
		jmp four
	endsAt3:
		// The length is the address of the zero byte less the start.
		lea eax, [ecx - 1]
		mov ecx, dword ptr [esp + 4]
		sub eax, ecx
		ret
	endsAt2:
		lea eax, [ecx - 2]
		mov ecx, dword ptr [esp + 4]
		sub eax, ecx
		ret
	endsAt1:
		lea eax, [ecx - 3]
		mov ecx, dword ptr [esp + 4]
		sub eax, ecx
		ret
	endsAt0:
		lea eax, [ecx - 4]
		mov ecx, dword ptr [esp + 4]
		sub eax, ecx
		ret
	}
}

// The library's own types for C++ exceptions. HYPOTHESIS: only their names are known, from the
// library's symbols.
struct EHRegistrationNode;		// a function's record on the chain of exception handlers
struct EHExceptionRecord;		// the exception
struct _s_FuncInfo;				// what the compiler wrote down about a function

// MATCH-ONLY: the original has no epilogue after the final jump, and VC6 SP4 writes one for a
// function that is not naked, so the prologue is written out. __declspec stands above the
// annotation because the manifest tool cannot read it on the definition's line.

// X86-ASSEMBLY: a port to any other processor must replace this function.
// Does: Leaves the exception code for good and goes on in the function that caught the
//   exception, right after its catch block.
// In: target, the address to go on at, and registration, the record of the function that
//   caught the exception, on the stack.
// Out: never returns.
// Changes: the stack pointer and the frame pointer (set to those of that function), eax, ebx,
//   and the thread's chain of exception handlers, which loses its first record.
// Uses: x86
// Replace with: nothing by hand. It is a part of C++ exceptions as this compiler builds them
//   on Windows; a port's compiler brings its own.
// Evidence: the compiler library's own symbol,
//   ?_JumpToContinuation@@YGXPAXPAUEHRegistrationNode@@@Z: the code of trnsctrl.obj in
//   LIBCMT.LIB is the code here.
__declspec(naked)
// FUNCTION: STARFLEETOP 0x00735e7b
void __stdcall _JumpToContinuation(void *target, EHRegistrationNode *registration)
{
	__asm
	{
		push ebp
		mov ebp, esp
		push ecx
		push ebx
		push esi
		push edi
		// The frame of the function that caught it begins 12 bytes above its record.
		mov eax, [ebp + 0xc]
		add eax, 0xc
		mov [ebp - 4], eax
		// Take the first record off the chain of handlers.
		mov ebx, fs:[0]
		mov eax, [ebx]
		mov fs:[0], eax
		// Take the stack pointer that function kept just below its record, and jump.
		mov eax, [ebp + 8]
		mov ebx, [ebp + 0xc]
		mov esp, [ebx - 4]
		mov ebp, [ebp - 4]
		jmp eax
	}
}

// The next two are the same seven bytes: the member function finds its own arguments where the
// caller put them, so the number of arguments makes no difference to the code. The library has a
// third, _CallMemberFunction1; its caller (0x0073beb1) uses the first copy here.

// X86-ASSEMBLY: a port to any other processor must replace this function.
// Does: Calls a member function of an object through its address, with no
//   arguments (a destructor) or with one (a copy constructor).
// In: object, function on the stack.
// Out: what the member function gives back.
// Changes: what the member function changes; the stack is left clean.
// Uses: x86
// Replace with: an ordinary call through a member function pointer, if a port writes its own
//   exception code; otherwise nothing, as a port's compiler brings its own.
// Evidence: the compiler library's own symbol, ?_CallMemberFunction0@@YGXPAX0@Z: the code of
//   trnsctrl.obj in LIBCMT.LIB is the code here, and its caller there is the caller here
//   (0x0073bf1a). The callers at 0x0073beb1 and 0x0073be97 settle the other two the same way.
__declspec(naked)
// FUNCTION: STARFLEETOP 0x00735eaf
void __stdcall _CallMemberFunction0(void *object, void *function)
{
	__asm
	{
		// Put the return address where the function was; ecx = object, as a member function wants
		// it; go to the function, which returns to the caller.
		pop eax
		pop ecx
		xchg dword ptr [esp], eax
		jmp eax
	}
}

// X86-ASSEMBLY: a port to any other processor must replace this function.
// Does: Calls a member function of an object through its address, with two
//   arguments: the copy constructor of a class with virtual bases.
// In: object, function and the arguments of the member function, on the stack.
// Out: what the member function gives back.
// Changes: what the member function changes; the stack is left clean.
// Uses: x86
// Replace with: an ordinary call through a member function pointer, if a port writes its own
//   exception code; otherwise nothing, as a port's compiler brings its own.
// Evidence: the compiler library's own symbol, ?_CallMemberFunction2@@YGXPAX00H@Z: the code of
//   trnsctrl.obj in LIBCMT.LIB is the code here.
__declspec(naked)
// FUNCTION: STARFLEETOP 0x00735eb6
void __stdcall _CallMemberFunction2(void *object, void *function, void *argument, int flag)
{
	__asm
	{
		// As above.
		pop eax
		pop ecx
		xchg dword ptr [esp], eax
		jmp eax
	}
}

extern "C" void __stdcall RtlUnwind(void *frame, void *target, void *record, void *value);

// MATCH-ONLY: written out in assembly. The original reads like C++ compiled without global
// optimisation: from C++ this unit's settings keep record in a register and save only the registers
// used (62%).

// X86-ASSEMBLY: a port to any other processor must replace this function.
// Does: Lets Windows unwind the stack down to a given frame, so that every function above it
//   destroys its objects, and then returns to its caller as if nothing had happened.
// In: frame, the record of the function to unwind to, and record, the exception, on the
//   stack.
// Out: nothing; the "unwinding" mark is cleared in the exception.
// Changes: eax, ecx, edx and the flags; the thread's chain of exception handlers ends as the
//   functions above left it, with the present record put back first.
// Uses: x86
// Replace with: nothing by hand. It is a part of C++ exceptions as this compiler builds them
//   on Windows; a port's compiler brings its own.
// Evidence: the compiler library's own symbol,
//   ?_UnwindNestedFrames@@YGXPAUEHRegistrationNode@@PAUEHExceptionRecord@@@Z: the code of
//   trnsctrl.obj in LIBCMT.LIB is the code here.
__declspec(naked)
// FUNCTION: STARFLEETOP 0x00735ebd
void __stdcall _UnwindNestedFrames(EHRegistrationNode *frame, EHExceptionRecord *record)
{
	__asm
	{
		push ebp
		mov ebp, esp
		push ecx
		push ecx
		push ebx
		push esi
		push edi
		// Keep the first record of the chain of handlers; Windows takes it off.
		mov eax, fs:[0]
		mov [ebp - 8], eax
		mov dword ptr [ebp - 4], offset resume
		push 0
		push record
		push dword ptr [ebp - 4]
		push frame
		call RtlUnwind
	resume:
		// Windows comes back here. Clear bit 2 of the flags of the exception ("unwinding").
		mov eax, record
		mov eax, [eax + 4]
		and al, 0fdh
		mov ecx, record
		mov [ecx + 4], eax
		// Put the kept record back, in front of the chain as it is now.
		mov eax, fs:[0]
		mov ebx, [ebp - 8]
		mov [ebx], eax
		mov fs:[0], ebx
		pop edi
		pop esi
		pop ebx
		leave
		ret 8
	}
}

// The frame handler's worker.
int fn_0073b765(void *except, void *registration, void *context, void *dispatcher,
	void *funcInfo, int catchDepth, void *marker, int recursive);

extern "C" void *__stdcall _CallSettingFrame(void *handler, void *registration, unsigned long code);

// HYPOTHESIS: the record _CallCatchBlock2 puts on the exception chain around a catch block. The
// name is from the library's symbols, the members are not.
struct CatchGuardRN
{
	void *next;
	void *handler;
	const _s_FuncInfo *funcInfo;
	EHRegistrationNode *registration;
	int catchDepth;
};

enum _EXCEPTION_DISPOSITION CatchGuardHandler(EHExceptionRecord *except, CatchGuardRN *guard, void *context, void *dispatcher);

// MATCH-ONLY: the function table arrives in eax, so the prologue and epilogue are written out.

// X86-ASSEMBLY: a port to any other processor must replace this function.
// Does: The exception handler of every function that has catch blocks or objects to destroy.
//   Windows calls a few bytes of code of that function, which put the address of its table in
//   eax and jump here; the work is done at 0x0073b765.
// In: eax = the table of the function (which states it has, what to destroy, what it
//   catches). On the stack, as Windows hands them to any handler: the exception, the record
//   of the function, the processor state, and a place for Windows itself.
// Out: eax is the answer for Windows: 1, keep searching. If the exception is caught here it
//   does not return.
// Changes: ecx, edx and the flags, as any C function may
// Uses: x86
// Replace with: nothing by hand. It is a part of C++ exceptions as this compiler builds them
//   on Windows; a port's compiler brings its own.
// Evidence: the compiler library's own symbol, ___CxxFrameHandler: the code of trnsctrl.obj
//   in LIBCMT.LIB is the code here.
extern "C" __declspec(naked)
// FUNCTION: STARFLEETOP 0x00735f0c
int __cdecl __CxxFrameHandler(void *except, void *registration, void *context, void *dispatcher)
{
	void *funcInfo;

	__asm
	{
		push ebp
		mov ebp, esp
		sub esp, 4
		push ebx
		push esi
		push edi
		// Text is copied forward from here on. Keep the table, which no C argument carries.
		cld
		mov funcInfo, eax
	}

	int result;
	result = fn_0073b765(except, registration, context, dispatcher, funcInfo, 0, 0, 0);

	__asm
	{
		pop edi
		pop esi
		pop ebx
		mov eax, result
		mov esp, ebp
		pop ebp
		ret
	}
}

// X86-ASSEMBLY: a port to any other processor must replace this function.
// Does: Runs a catch block, with a record of its own on the chain of exception handlers
//   meanwhile, so that an exception thrown inside the block is noticed.
// In: registration, the record of the function that catches; funcInfo, its table; handler,
//   the address of the catch block; catchDepth, how deep blocks are nested; code, a number
//   passed on.
// Out: eax is the address at which the program goes on after the block.
// Changes: ecx, edx and the flags, as any C function may
// Uses: x86
// Replace with: nothing by hand. It is a part of C++ exceptions as this compiler builds them
//   on Windows; a port's compiler brings its own.
// Evidence: the compiler library's own symbol,
//   ?_CallCatchBlock2@@YAPAXPAUEHRegistrationNode@@PBU_s_FuncInfo@@PAXHK@Z: the code of
//   trnsctrl.obj in LIBCMT.LIB is the code here.
// FUNCTION: STARFLEETOP 0x00735f42
void *_CallCatchBlock2(EHRegistrationNode *registration, const _s_FuncInfo *funcInfo, void *handler, int catchDepth, unsigned long code)
{
	CatchGuardRN guard = { 0, (void *)CatchGuardHandler, funcInfo, registration, catchDepth + 1 };
	void *continuation;

	__asm
	{
		// Put the record first on the chain of handlers.
		mov eax, fs:[0]
		mov guard.next, eax
		lea eax, guard
		mov fs:[0], eax
	}
	continuation = _CallSettingFrame(handler, registration, code);
	__asm
	{
		// And take it off again.
		mov eax, guard.next
		mov fs:[0], eax
	}
	return continuation;
}

// X86-ASSEMBLY: a port to any other processor must replace this function.
// Does: Receives an exception that happens while a catch block runs, and looks for a handler
//   in the function the block belongs to, one level deeper.
// In: except, the exception; guard, the record above; context, the processor state;
//   dispatcher, not used: on the stack (the normal C convention).
// Out: eax is the answer for Windows: 1, keep searching. If the exception is caught it does
//   not return.
// Changes: ecx, edx and the flags, as any C function may
// Uses: x86
// Replace with: nothing by hand. It is a part of C++ exceptions as this compiler builds them
//   on Windows; a port's compiler brings its own.
// Evidence: the compiler library's own symbol,
//   ?CatchGuardHandler@@YA?AW4_EXCEPTION_DISPOSITION@@PAUEHExceptionRecord@@PAUCatchGuardRN@@PAX2@Z:
//   the code of trnsctrl.obj in LIBCMT.LIB is the code here.
// FUNCTION: STARFLEETOP 0x00735f96
enum _EXCEPTION_DISPOSITION CatchGuardHandler(EHExceptionRecord *except, CatchGuardRN *guard, void *context, void *dispatcher)
{
	// Text is copied forward from here on (the usual state of the processor).
	__asm cld
	return (enum _EXCEPTION_DISPOSITION)fn_0073b765(except, guard->registration, context, 0, (void *)guard->funcInfo,
		guard->catchDepth, guard, 0);
}

enum _EXCEPTION_DISPOSITION TranslatorGuardHandler(EHExceptionRecord *except, TranslatorGuardRN *guard, void *context, void *dispatcher);

// The data of the current thread.
unsigned char *fn_0073c023();
typedef void (__cdecl *tTranslator_00735fbb)(unsigned long code, void **pointers);

// X86-ASSEMBLY: a port to any other processor must replace this function.
// Does: Calls the function the program has set to turn an operating system exception into a
//   C++ one, with a record of its own on the chain of exception handlers meanwhile, so that a
//   C++ exception thrown by that function is noticed.
// In: except, the exception; registration, the record of the function being looked at;
//   context, the processor state; dispatcher, not used; funcInfo, its table; catchDepth, how
//   deep blocks are nested; marker, where the search started: on the stack (the normal C
//   convention).
// Out: eax is 1 if the program goes on after an exception inside the translator, 0 if the
//   translator returned.
// Changes: eax, ecx, edx and the flags, as any C function may.
// Uses: x86.
// Replace with: nothing by hand. It is a part of exceptions as this compiler and Windows
//   build them; a port's compiler brings its own.
// Evidence: the compiler library's own symbol,
//   ?_CallSETranslator@@YAHPAUEHExceptionRecord@@PAUEHRegistrationNode@@PAX2PBU_s_FuncInfo@@H1@Z:
//   the code of trnsctrl.obj in LIBCMT.LIB is the code here.
// HYPOTHESIS: short of exact because the library compiled this one function without global
//   optimization (it is entered again at goOn with the registers lost). With the compiler's
//   optimize pragma, which this repository does not use, the text below gives the original's bytes.
// FUNCTION: STARFLEETOP 0x00735fbb
int _CallSETranslator(EHExceptionRecord *except, EHRegistrationNode *registration, void *context, void *dispatcher,
	const _s_FuncInfo *funcInfo, int catchDepth, EHRegistrationNode *marker)
{
	TranslatorGuardRN guard = { 0, (void *)TranslatorGuardHandler, (void *)funcInfo, registration, catchDepth, marker, 0, 0, 0, 0 };
	int didTranslate;
	void *pointers[2];

	__asm
	{
		// Where to go on, and with which stack and frame, if the translator throws.
		mov guard.continuation, offset goOn
		mov guard.stackPointer, esp
		mov guard.framePointer, ebp
		// Put the record first on the chain of handlers.
		mov eax, fs:[0]
		mov guard.next, eax
		lea eax, guard
		mov fs:[0], eax
	}
	didTranslate = 1;
	pointers[0] = except;
	pointers[1] = context;
	(*(tTranslator_00735fbb *)(fn_0073c023() + 0x68))(*(unsigned long *)except, pointers);
	didTranslate = 0;
goOn:
	if (guard.didUnwind)
	{
		__asm
		{
			// The first record of the chain is another one now: put this one's place in order
			// and make it the first.
			mov ebx, fs:[0]
			mov eax, [ebx]
			mov ebx, guard.next
			mov [ebx], eax
			mov fs:[0], ebx
		}
	}
	else
	{
		__asm
		{
			// Take the record off again.
			mov eax, guard.next
			mov fs:[0], eax
		}
	}
	return didTranslate;
}
