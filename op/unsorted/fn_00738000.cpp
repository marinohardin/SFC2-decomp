// Unit:      unsorted/fn_00738000.cpp
// Functions: 0x00738040 to 0x00738dcf, 38 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)

#include <stdio.h>

void fn_0073a9ef(void* stream);
void fn_0073aa41(void* stream);
#include <stdarg.h>

int fn_0073e253(FILE* stream);
void fn_0073e2e0(int temporary, FILE* stream);
int fn_0073d60c(FILE* stream, const char* format, va_list args);

// The compiler's runtime library, floating-point mathematics. Its shared helpers are in
// unsorted/fn_0073E000.cpp and unsorted/fn_00740000.cpp.
extern "C" void _checkTOS_withFB();
extern "C" void _fload_withFB();		// 0x0073e0b5
extern "C" void _convertTOStoQNaN();
extern "C" void _fast_exit();
extern "C" void _math_exit();			// 0x0073e11b
extern "C" void _startOneArgErrorHandling();	// 0x0073e217
extern "C" int __fastflag;			// 0x00c7fea4, not 0: skip the checks of results
extern "C" void _load_CW();
extern "C" unsigned short _DEFAULT_CW_in_mem;	// 0x007bbec8, the usual x87 settings
extern "C" char _pi_by_2_to_61[10];		// 0x007bbeca, a large multiple of pi, 10-byte float
extern "C" char _indefinite[10];		// 0x0088f170, "not a number", 10-byte float
extern "C" double __cdecl sqrt(double x);
extern char g_0088eb40[];			// "sqrt"

// X86-ASSEMBLY: a port to any other processor must replace this function.
// Does: Turns a floating-point number into a whole number, cutting off the fraction. The
//   compiler calls it for every conversion such as (int)x (639 calls in the game).
// In: st(0) is the number.
// Out: edx:eax is the 64-bit whole number (eax the lower half); the number is taken off the
//   x87 stack. Beyond 64 bits it is 0x8000000000000000, whose lower half is 0.
// Changes: the flags.
// Uses: x86, x87.
// Replace with: nothing by hand: a port's compiler converts by itself. Only numbers that do
//   not fit the target type can come out differently. The original makes a 64-bit number and
//   the program uses its lower 32 bits, so (int)5000000000.0 gives 705032704 here; other
//   processors may give the largest or smallest int instead. So can a negative number turned
//   into an unsigned one.
// Evidence: the compiler library's own symbol, __ftol: the code of ftol.obj in LIBCMT.LIB is
//   the code here.
extern "C" __declspec(naked)
// FUNCTION: STARFLEETOP 0x00738040
void __cdecl _ftol()
{
	__asm
	{
		// Room for the settings and the whole number.
		push ebp
		mov ebp, esp
		add esp, -0xc
		// Keep the floating-point settings, and set rounding to "toward zero", as C asks for.
		fstcw word ptr [ebp - 2]
		wait
		mov ax, word ptr [ebp - 2]
		or ah, 0xc
		mov word ptr [ebp - 4], ax
		fldcw word ptr [ebp - 4]
		// Store as a 64-bit whole number and restore the settings.
		fistp qword ptr [ebp - 0xc]
		fldcw word ptr [ebp - 2]
		mov eax, dword ptr [ebp - 0xc]
		mov edx, dword ptr [ebp - 8]
		leave
		ret
	}
}

// X86-ASSEMBLY: a port to any other processor must replace this function.
// Does: Computes the square root of a number the caller already holds in a floating-point
//   register: x.
// In: st(0), the top of the x87 floating-point stack, is x. Not the normal convention:
//   nothing is on the machine stack.
// Out: st(0) is the result.
// Changes: eax, ecx, edx, the flags, and the x87 stack slot of x.
// Uses: x86, x87.
// Replace with: nothing. Only the compiler calls it, for sqrt() under some optimisation
//   settings, and nothing in this game does. A port's compiler has its own.
// Layout: calls 9 bytes into sqrt, past its first two instructions.
// Evidence: the compiler library's own symbol, __CIsqrt: the code of sqrt.obj in LIBCMT.LIB
//   is the code here.
extern "C" __declspec(naked)
// FUNCTION: STARFLEETOP 0x00738070
void __cdecl _CIsqrt()
{
	__asm
	{
		// Copy x to the stack as an 8-byte double, where the shared body looks for it.
		sub esp, 8
		fst qword ptr [esp]
		// Is x an infinity or not a number? The answer is left in eax and the flags.
		call _checkTOS_withFB
		// Enter sqrt after its own two instructions, which load x: here it is loaded.
		call sqrt + 9
		add esp, 8
		ret
	}
}

// X86-ASSEMBLY: a port to any other processor must replace this function.
// Does: Computes the square root of x.
// In: x, a double, on the stack (the normal C convention).
// Out: st(0) is the result, as C returns a double.
// Changes: eax, ecx, edx and the flags, as any C function may.
// Uses: x86, x87.
// Replace with: sqrt from the standard C library (<math.h>).
// Evidence: the compiler library's own symbol, _sqrt: the code of sqrt.obj in LIBCMT.LIB is
//   the code here.
// Unclaimed (STARFLEETOP 0x00738084): the function list cuts this function in pieces
// (0x00738084 and 0x0073808d), so the harness cannot compare it whole. The bytes are the
// original's 166.
extern "C" __declspec(naked)
double __cdecl sqrt(double x)
{
	__asm
	{
		// Load x. The flags say whether it is an infinity or not a number.
		lea edx, [esp + 4]
		call _fload_withFB
		// Keep the floating-point settings on the stack.
		push edx
		fstcw word ptr [esp]
		// eax = the upper half of x: sign, exponent and the first bits of the fraction.
		mov eax, dword ptr [esp + 0xc]
		je special
		// If the floating-point settings are not the usual ones, load the usual ones (round to
		// nearest, no traps) for this function. The old ones stay on the stack.
		cmp word ptr [esp], 0x27f
		je masked
		call _load_CW
	masked:
		// Negative numbers have no root.
		test eax, 0x80000000
		jne negative
		fsqrt
	leaving:
		// Done. If the program asked for fast mathematics, leave without checking the result;
		// otherwise go through the check for lost precision (edx is the number of this
		// function, ecx its name, for an error report).
		cmp dword ptr [__fastflag], 0
		jne _fast_exit
		mov edx, 5
		lea ecx, [g_0088eb40]
		jmp _math_exit
	negative:
		// The sign is set: only minus zero is allowed, and it is its own root.
		test eax, 0x7ff00000
		jne invalid
		test eax, 0xfffff
		jne invalid
		cmp dword ptr [esp + 8], 0
		jne invalid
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
		// The root of plus infinity is itself.
		and eax, 0x80000000
		je leaving
	invalid:
		// No root: the result is "not a number", error 1.
		fstp st(0)
		fld tbyte ptr [_indefinite]
		mov eax, 1
	failed:
		// Report the error in eax (1 = argument outside the domain) unless fast mathematics is
		// on.
		cmp dword ptr [__fastflag], 0
		jne _fast_exit
		mov edx, 5
		lea ecx, [g_0088eb40]
		call _startOneArgErrorHandling
		pop edx
		ret
	}
}

// FUNCTION: STARFLEETOP 0x0073812a
extern "C" int __cdecl fprintf(FILE* stream, const char* format, ...)
{
	fn_0073a9ef(stream);
	int temporary = fn_0073e253(stream);
	va_list args;
	va_start(args, format);
	int result = fn_0073d60c(stream, format, args);
	va_end(args);
	fn_0073e2e0(temporary, stream);
	fn_0073aa41(stream);
	return result;
}

FILE* fn_0073e47a();
FILE* fn_0073e30a(const char* path, const char* mode, int sharing, FILE* stream);

// HYPOTHESIS: 0x0073e47a reserves a locked stream before the open.
// FUNCTION: STARFLEETOP 0x00738166
FILE* fn_00738166(const char* path, const char* mode, int sharing)
{
	FILE* stream = fn_0073e47a();
	if (!stream)
		return 0;
	FILE* result = fn_0073e30a(path, mode, sharing, stream);
	fn_0073aa41(stream);
	return result;
}

// FUNCTION: STARFLEETOP 0x00738197
extern "C" FILE* __cdecl fopen(const char* path, const char* mode)
{
	return fn_00738166(path, mode, 0x40);
}

extern "C" double __cdecl cos(double x);
extern char g_0088eb50[];			// "cos"

// X86-ASSEMBLY: a port to any other processor must replace this function.
// Does: Computes the cosine of a number the caller already holds in a floating-point
//   register: x in radians.
// In: st(0), the top of the x87 floating-point stack, is x. Not the normal convention:
//   nothing is on the machine stack.
// Out: st(0) is the result.
// Changes: eax, ecx, edx, the flags, and the x87 stack slot of x.
// Uses: x86, x87.
// Replace with: nothing. Only the compiler calls it, for cos() under some optimisation
//   settings, and nothing in this game does. A port's compiler has its own.
// Layout: calls 9 bytes into cos, past its first two instructions.
// Evidence: the compiler library's own symbol, __CIcos: the code of cos.obj in LIBCMT.LIB is
//   the code here.
extern "C" __declspec(naked)
// FUNCTION: STARFLEETOP 0x007381b0
void __cdecl _CIcos()
{
	__asm
	{
		// Copy x to the stack as an 8-byte double, where the shared body looks for it.
		sub esp, 8
		fst qword ptr [esp]
		// Is x an infinity or not a number? The answer is left in eax and the flags.
		call _checkTOS_withFB
		// Enter cos after its own two instructions, which load x: here it is loaded.
		call cos + 9
		add esp, 8
		ret
	}
}

// X86-ASSEMBLY: a port to any other processor must replace this function.
// Does: Computes the cosine of x, x in radians.
// In: x, a double, on the stack (the normal C convention).
// Out: st(0) is the result, as C returns a double.
// Changes: eax, ecx, edx and the flags, as any C function may.
// Uses: x86, x87.
// Replace with: cos from the standard C library (<math.h>).
// Evidence: the compiler library's own symbol, _cos: the code of cos.obj in LIBCMT.LIB is the
//   code here.
// Unclaimed (STARFLEETOP 0x007381c4): the function list cuts this function in pieces
// (0x007381c4 and 0x007381cd), so the harness cannot compare it whole. The bytes are the
// original's 154.
extern "C" __declspec(naked)
double __cdecl cos(double x)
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
		// The cosine. The processor refuses numbers of 2 to the 63rd and more: then reduce
		// first.
		fcos
		fstsw ax
		sahf
		jp reduce
	leaving:
		// Done. If the program asked for fast mathematics, leave without checking the result;
		// otherwise go through the check for lost precision (edx is the number of this
		// function, ecx its name, for an error report).
		cmp dword ptr [__fastflag], 0
		jne _fast_exit
		mov edx, 0x12
		lea ecx, [g_0088eb50]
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
		fcos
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
		// An infinity has no cosine: the result is "not a number", error 1.
		fstp st(0)
		fld tbyte ptr [_indefinite]
		mov eax, 1
	failed:
		// Report the error in eax (1 = argument outside the domain) unless fast mathematics is
		// on.
		cmp dword ptr [__fastflag], 0
		jne _fast_exit
		mov edx, 0x12
		lea ecx, [g_0088eb50]
		call _startOneArgErrorHandling
		pop edx
		ret
	}
}

#include <windows.h>

extern long g_00c81d4c;
extern int g_00c81d48;
void fn_0073b130(int index);
void fn_0073b191(int index);
extern unsigned long g_00c7ffdc;
int fn_007382cd(int value);

// FUNCTION: STARFLEETOP 0x0073825e
extern "C" int __cdecl tolower(int value)
{
	if (!g_00c7ffdc)
	{
		if (value >= 'A' && value <= 'Z')
			value += 'a' - 'A';
		return value;
	}
	int locked = 0;
	InterlockedIncrement(&g_00c81d4c);
	if (g_00c81d48)
	{
		InterlockedDecrement(&g_00c81d4c);
		fn_0073b130(19);
		locked = 1;
	}
	value = fn_007382cd(value);
	if (locked)
		fn_0073b191(19);
	else
		InterlockedDecrement(&g_00c81d4c);
	return value;
}

extern int g_0088eddc;
extern const unsigned short* g_0088ebd0;
extern "C" int __cdecl _isctype(int, int);
int fn_0073ebbb(unsigned long locale, unsigned long flags, const char* src,
	int size, char* dest, int capacity, int page, int check);

// HYPOTHESIS: the caller already holds the locale lock. The high byte
// starts a double-byte character only when its classification has bit 15.
// FUNCTION: STARFLEETOP 0x007382cd
int fn_007382cd(int value)
{
	if (!g_00c7ffdc)
		return value >= 'A' && value <= 'Z' ? value + 32 : value;
	if (value < 256)
	{
		if (!(g_0088eddc > 1 ? _isctype(value, 1) : g_0088ebd0[value] & 1))
			return value;
	}
	char input[3];
	unsigned char output[3];
	int size;
	if (g_0088ebd0[(unsigned char)(value >> 8)] & 0x8000)
	{
		input[0] = (char)(value >> 8);
		input[1] = (char)value;
		input[2] = 0;
		size = 2;
	}
	else
	{
		input[0] = (char)value;
		input[1] = 0;
		size = 1;
	}
	int n = fn_0073ebbb(g_00c7ffdc, 0x100, input, size, (char*)output, 3, 0, 1);
	if (!n)
		return value;
	else
		return n == 1 ? output[0] : ((output[1] << 8) | output[0]);
}

extern unsigned long g_00c7ffd4[];		// the current locale; entry 2 is 0 for the plain "C" locale
void fn_0073b130(int lock);
void fn_0073b191(int lock);

// X86-ASSEMBLY: a port to any other processor must replace this function.
// Does: Compares two strings without regard to upper and lower case, for any length.
// In: a and b, two strings ended by a zero byte, on the stack (the normal C convention).
// Out: eax is 0 if they are the same, below 0 if a comes first, above 0 if b does.
// Changes: eax, ecx, edx and the flags, as any C function may.
// Uses: x86.
// Replace with: a comparison that turns both characters to lower case before comparing:
//   _stricmp or strcasecmp in most C libraries. It must give 0 for strings that differ in
//   case alone.
// Evidence: the compiler library's own symbol, __stricmp: the code of stricmp.obj in
//   LIBCMT.LIB is the code here.
// Note: the older name stricmp, which the game's code writes, is another name for this
//   function.
extern "C" __declspec(naked)
// FUNCTION: STARFLEETOP 0x007383a0
int __cdecl _stricmp(const char* a, const char* b)
{
	__asm
	{
		push ebp
		mov ebp, esp
		push edi
		push esi
		push ebx
		// esi = b, edi = a.
		mov esi, dword ptr [ebp + 0xc]
		mov edi, dword ptr [ebp + 8]
		// Does the program use another locale than the plain "C" one?
		lea eax, [g_00c7ffd4]
		cmp dword ptr [eax + 8], 0
		jne withLocale
		// No. Walk both strings while they agree. al starts as anything but 0; it is then the
		// character of b.
		mov al, 0xff
		mov edi, edi
	next:
		or al, al
		je done
		mov al, byte ptr [esi]
		inc esi
		mov ah, byte ptr [edi]
		inc edi
		_emit 0x38		// cmp ah, al
		_emit 0xc4
		je next
		// They differ: make both lower case (add 32 to A to Z) and compare again.
		sub al, 0x41
		cmp al, 0x1a
		sbb cl, cl
		and cl, 0x20
		add al, cl
		add al, 0x41
		xchg ah, al
		sub al, 0x41
		cmp al, 0x1a
		sbb cl, cl
		and cl, 0x20
		add al, cl
		add al, 0x41
		_emit 0x38		// cmp al, ah
		_emit 0xe0
		je next
		// Still different: -1 or 1.
		sbb al, al
		sbb al, 0xff
	done:
		movsx eax, al
		jmp leaving
	withLocale:
		// Another locale: its tables must not change meanwhile. Say that a reader is at work
		// or, if the locale is being changed, take lock 19 (0x13) instead. What was done, 0 or
		// 1, stays on the stack.
		lock inc dword ptr [g_00c81d4c]
		cmp dword ptr [g_00c81d48], 0
		jg useLock
		push 0
		jmp start
	useLock:
		lock dec dword ptr [g_00c81d4c]
		push 0x13
		call fn_0073b130
		mov dword ptr [esp], 1
	start:
		// The same walk, with the locale's own rule for lower case.
		mov eax, 0xff
		xor ebx, ebx
		nop
	localeNext:
		or al, al
		je localeDone
		mov al, byte ptr [esi]
		inc esi
		mov bl, byte ptr [edi]
		inc edi
		_emit 0x38		// cmp al, bl
		_emit 0xd8
		je localeNext
		push eax
		push ebx
		call fn_007382cd
		mov ebx, eax
		add esp, 4
		call fn_007382cd
		add esp, 4
		_emit 0x38		// cmp bl, al
		_emit 0xc3
		je localeNext
		sbb eax, eax
		sbb eax, -1
	localeDone:
		// Undo what was done above: count the reader out, or release the lock.
		mov ebx, eax
		pop eax
		or eax, eax
		jne releaseLock
		lock dec dword ptr [g_00c81d4c]
		jmp haveResult
	releaseLock:
		push 0x13
		call fn_0073b191
		add esp, 4
	haveResult:
		mov eax, ebx
	leaving:
		pop ebx
		pop esi
		pop edi
		leave
		ret
	}
}

// X86-ASSEMBLY: a port to any other processor must replace this function.
// Does: Finds the last place of a character in a string.
// In: string, ended by a zero byte, and character, whose lowest byte is used, on the stack
//   (the normal C convention).
// Out: eax is the address of the character, or 0 if the string does not have it.
// Changes: eax, ecx, edx and the flags, as any C function may.
// Uses: x86.
// Replace with: strrchr from the standard C library (<string.h>).
// Evidence: the compiler library's own symbol, _strrchr: the code of strrchr.obj in
//   LIBCMT.LIB is the code here.
extern "C" __declspec(naked)
// FUNCTION: STARFLEETOP 0x00738470
char* __cdecl strrchr(const char* string, int character)
{
	__asm
	{
		push ebp
		mov ebp, esp
		push edi
		// Find the end of the string: ecx = its length with the zero byte.
		mov edi, dword ptr [ebp + 8]
		xor eax, eax
		or ecx, 0xffffffff
		repne scasb
		inc ecx
		neg ecx
		dec edi
		// Search backwards from there for the character.
		mov al, byte ptr [ebp + 0xc]
		std
		repne scasb
		inc edi
		// Did the search stop at the character, or only run out of string?
		_emit 0x38		// cmp byte ptr [edi], al
		_emit 0x07
		je found
		xor eax, eax
		jmp done
	found:
		mov eax, edi
	done:
		// String instructions run upwards again.
		cld
		pop edi
		leave
		ret
	}
}

// X86-ASSEMBLY: a port to any other processor must replace this function.
// Does: Compares at most count characters of two strings.
// In: a and b, two strings ended by a zero byte, and count, on the stack (the normal C
//   convention).
// Out: eax is 0 if they are the same, -1 if a comes first, 1 if b does. The bytes count as
//   numbers from 0 to 255.
// Changes: eax, ecx, edx and the flags, as any C function may.
// Uses: x86.
// Replace with: strncmp from the standard C library (<string.h>).
// Evidence: the compiler library's own symbol, _strncmp: the code of strncmp.obj in
//   LIBCMT.LIB is the code here.
extern "C" __declspec(naked)
// FUNCTION: STARFLEETOP 0x007384a0
int __cdecl strncmp(const char* a, const char* b, size_t count)
{
	__asm
	{
		push ebp
		mov ebp, esp
		push edi
		push esi
		push ebx
		// ecx = count. Nothing to compare: the result is 0.
		mov ecx, dword ptr [ebp + 0x10]
		jecxz done
		mov ebx, ecx
		// ecx = the length of a with its zero byte, but at most count.
		mov edi, dword ptr [ebp + 8]
		mov esi, edi
		xor eax, eax
		repne scasb
		neg ecx
		add ecx, ebx
		// Compare that many bytes, edi = a, esi = b, and look at the last pair compared.
		mov edi, esi
		mov esi, dword ptr [ebp + 0xc]
		repe cmpsb
		mov al, byte ptr [esi - 1]
		xor ecx, ecx
		cmp al, byte ptr [edi - 1]
		ja setSign
		je done
		// b is lower: 1. b is higher: -1.
		dec ecx
		dec ecx
	setSign:
		not ecx
	done:
		mov eax, ecx
		pop ebx
		pop esi
		pop edi
		leave
		ret
	}
}

// X86-ASSEMBLY: a port to any other processor must replace this function.
// Does: Counts the characters at the start of a string that are not in a given set: the
//   distance to the first one that is.
// In: string and set, two strings ended by a zero byte, on the stack (the normal C
//   convention).
// Out: eax is the count; the length of the string if none is in the set.
// Changes: eax, ecx, edx and the flags, as any C function may.
// Uses: x86.
// Replace with: strcspn from the standard C library (<string.h>).
// Evidence: the compiler library's own symbol, _strcspn: the code of strcspn.obj in
//   LIBCMT.LIB is the code here.
extern "C" __declspec(naked)
// FUNCTION: STARFLEETOP 0x007384e0
size_t __cdecl strcspn(const char* string, const char* set)
{
	__asm
	{
		push ebp
		mov ebp, esp
		push esi
		// A table of 256 bits on the stack, one for each character, all 0.
		xor eax, eax
		push eax
		push eax
		push eax
		push eax
		push eax
		push eax
		push eax
		push eax
		// Set the bit of every character of the set.
		mov edx, dword ptr [ebp + 0xc]
		_emit 0x8d		// lea ecx, [ecx]
		_emit 0x49
		_emit 0x00
	mark:
		mov al, byte ptr [edx]
		or al, al
		je search
		inc edx
		bts dword ptr [esp], eax
		jmp mark
	search:
		// Count the characters of the string until one has its bit set, or the string ends.
		mov esi, dword ptr [ebp + 8]
		or ecx, 0xffffffff
		nop
	next:
		inc ecx
		mov al, byte ptr [esi]
		or al, al
		je done
		inc esi
		bt dword ptr [esp], eax
		jae next
	done:
		mov eax, ecx
		add esp, 0x20
		pop esi
		leave
		ret
	}
}

#include <math.h>

unsigned int fn_0073f623(unsigned int control, unsigned int mask);
int fn_0073f4eb(double value);
double fn_0073ee0a(int operation, double value, unsigned int control);
double fn_0073ee5e(int flags, int operation, double value, double result, unsigned int control);

// HYPOTHESIS: operation 21 distinguishes fabs in the error handler.
// Non-finite inputs use the classifier at 0x0073f4eb.
// FUNCTION: STARFLEETOP 0x0073851e
extern "C" double __cdecl fabs(double value)
{
	unsigned int control = fn_0073f623(0x133f, 0xffff);
	if ((((unsigned short*)&value)[3] & 0x7ff0) == 0x7ff0)
	{
		switch (fn_0073f4eb(value))
		{
		case 1:
			fn_0073f623(control, 0xffff);
			return value;
		case 2:
			return (fn_0073f623(control, 0xffff), -value);
		case 3:
			return fn_0073ee0a(21, value, control);
		default:
			return fn_0073ee5e(8, 21, value, value + 1.0, control);
		}
	}
	double result;
	((unsigned long*)&result)[1] = ((unsigned long*)&value)[1] & 0x7fffffff;
	((unsigned long*)&result)[0] = ((unsigned long*)&value)[0];
	fn_0073f623(control, 0xffff);
	return result;
}

#include <stdlib.h>

// FUNCTION: STARFLEETOP 0x007385d3
extern "C" int __cdecl abs(int value)
{
	return value < 0 ? -value : value;
}

// HYPOTHESIS: the shared per-thread object is viewed as bytes here.
unsigned char* fn_0073c023();

// FUNCTION: STARFLEETOP 0x007385de
extern "C" void __cdecl srand(unsigned int seed)
{
	*(unsigned int*)(fn_0073c023() + 0x14) = seed;
}

int fn_0073867c(int value);

// FUNCTION: STARFLEETOP 0x0073860d
extern "C" int __cdecl toupper(int value)
{
	if (!g_00c7ffdc)
	{
		if (value >= 'a' && value <= 'z')
			value -= 'a' - 'A';
		return value;
	}
	int locked = 0;
	InterlockedIncrement(&g_00c81d4c);
	if (g_00c81d48)
	{
		InterlockedDecrement(&g_00c81d4c);
		fn_0073b130(19);
		locked = 1;
	}
	value = fn_0073867c(value);
	if (locked)
		fn_0073b191(19);
	else
		InterlockedDecrement(&g_00c81d4c);
	return value;
}

int fn_0073ebbb(unsigned long locale, unsigned long flags, const char* src,
	int size, char* dest, int capacity, int page, int check);

// HYPOTHESIS: the caller already holds the locale lock. The high byte
// starts a double-byte character only when its classification has bit 15.
// FUNCTION: STARFLEETOP 0x0073867c
int fn_0073867c(int value)
{
	if (!g_00c7ffdc)
	{
		if (value >= 'a' && value <= 'z')
			value -= 'a' - 'A';
		return value;
	}
	if (value < 256)
	{
		int lower = g_0088eddc > 1 ? _isctype(value, 2) : g_0088ebd0[value] & 2;
		if (!lower)
			return value;
	}
	char input[3];
	unsigned char output[3];
	int size;
	if (g_0088ebd0[(unsigned char)(value >> 8)] & 0x8000)
	{
		input[0] = (char)(value >> 8);
		input[1] = (char)value;
		input[2] = 0;
		size = 2;
	}
	else
	{
		input[0] = (char)value;
		input[1] = 0;
		size = 1;
	}
	int n = fn_0073ebbb(g_00c7ffdc, 0x200, input, size, (char*)output, 3, 0, 1);
	if (!n)
		return value;
	else
		return n == 1 ? output[0] : ((output[1] << 8) | output[0]);
}

void fn_007376e6(unsigned long error);

// FUNCTION: STARFLEETOP 0x00738748
int fn_00738748(const char* path)
{
	DWORD error;
	if (!DeleteFileA(path))
		error = GetLastError();
	else
		error = 0;
	if (error)
	{
		fn_007376e6(error);
		return -1;
	}
	return 0;
}

int fn_0073c52d(FILE* stream);

// FUNCTION: STARFLEETOP 0x00738772
extern "C" char* __cdecl fgets(char* dest, int count, FILE* stream)
{
	char* next = dest;
	char* result = dest;
	if (count <= 0)
		return 0;
	fn_0073a9ef(stream);
	while (--count)
	{
		int ch = --stream->_cnt >= 0 ? (unsigned char)*stream->_ptr++ : fn_0073c52d(stream);
		if (ch == EOF)
		{
			if (next == dest)
			{
				result = 0;
				goto unlock;
			}
			break;
		}
		*next++ = (char)ch;
		if ((char)ch == '\n')
			break;
	}
	*next = 0;
unlock:
	fn_0073aa41(stream);
	return result;
}

// X86-ASSEMBLY: a port to any other processor must replace this function.
// Does: Compares two strings, byte by byte.
// In: a and b, two strings ended by a zero byte, on the stack (the normal C convention).
// Out: eax is 0 if they are the same, -1 if a comes first, 1 if b does. The bytes count as
//   numbers from 0 to 255.
// Changes: eax, ecx, edx and the flags, as any C function may.
// Uses: x86.
// Replace with: strcmp from the standard C library (<string.h>).
// Evidence: the compiler library's own symbol, _strcmp: the code of strcmp.obj in LIBCMT.LIB
//   is the code here.
extern "C" __declspec(naked)
// FUNCTION: STARFLEETOP 0x007387e0
int __cdecl strcmp(const char* a, const char* b)
{
	__asm
	{
		// edx = a, ecx = b. Compare single characters until a is at an address divisible by 4.
		mov edx, dword ptr [esp + 4]
		mov ecx, dword ptr [esp + 8]
		test edx, 3
		jne toBoundary
	four:
		// Read four characters of a at once and compare them one by one; stop at a zero byte.
		mov eax, dword ptr [edx]
		cmp al, byte ptr [ecx]
		jne different
		or al, al
		je same
		cmp ah, byte ptr [ecx + 1]
		jne different
		or ah, ah
		je same
		shr eax, 0x10
		cmp al, byte ptr [ecx + 2]
		jne different
		or al, al
		je same
		cmp ah, byte ptr [ecx + 3]
		jne different
		add ecx, 4
		add edx, 4
		or ah, ah
		jne four
		mov edi, edi
	same:
		// The same: 0.
		xor eax, eax
		ret
		nop
	different:
		// Different: -1 if the byte of a is lower, 1 if it is higher.
		sbb eax, eax
		shl eax, 1
		inc eax
		ret
		mov edi, edi
	toBoundary:
		// The start: one character if the address of a is odd, then two if it is still not
		// divisible by 4.
		test edx, 1
		je two
		mov al, byte ptr [edx]
		inc edx
		cmp al, byte ptr [ecx]
		jne different
		inc ecx
		or al, al
		je same
		test edx, 2
		je four
	two:
		mov ax, word ptr [edx]
		add edx, 2
		cmp al, byte ptr [ecx]
		jne different
		or al, al
		je same
		cmp ah, byte ptr [ecx + 1]
		jne different
		or ah, ah
		je same
		add ecx, 2
		jmp four
	}
}

extern "C" char* __cdecl strchr(const char* string, int character);

// X86-ASSEMBLY: a port to any other processor must replace this function.
// Does: Finds the first place of a string inside another one.
// In: string, to look in, and wanted, to look for, two strings ended by a zero byte, on the
//   stack (the normal C convention).
// Out: eax is the address where wanted starts, or 0 if it is not there.
// Changes: eax, ecx, edx and the flags, as any C function may.
// Uses: x86.
// Replace with: strstr from the standard C library (<string.h>).
// Layout: ends with a jump to the seventh byte of strchr (0x007377c0), so it needs that
//   function as the original has it.
// Evidence: the compiler library's own symbol, _strstr: the code of strstr.obj in LIBCMT.LIB
//   is the code here.
extern "C" __declspec(naked)
// FUNCTION: STARFLEETOP 0x00738870
char* __cdecl strstr(const char* string, const char* wanted)
{
	__asm
	{
		// edi = string, ecx = wanted; dl and dh are its first two characters.
		mov ecx, dword ptr [esp + 8]
		push edi
		push ebx
		push esi
		mov dl, byte ptr [ecx]
		mov edi, dword ptr [esp + 0x10]
		test dl, dl
		je empty
		mov dh, byte ptr [ecx + 1]
		test dh, dh
		je oneCharacter
	start:
		// Look for the first character.
		mov esi, edi
		mov ecx, dword ptr [esp + 0x14]
		mov al, byte ptr [edi]
		inc esi
		_emit 0x38		// cmp al, dl
		_emit 0xd0
		je second
		test al, al
		je none
	scan:
		mov al, byte ptr [esi]
		inc esi
	first:
		_emit 0x38		// cmp al, dl
		_emit 0xd0
		je second
		test al, al
		jne scan
	none:
		// The string ended: 0.
		pop esi
		pop ebx
		pop edi
		xor eax, eax
		ret
	second:
		// Found it. Is the next one the second character?
		mov al, byte ptr [esi]
		inc esi
		_emit 0x38		// cmp al, dh
		_emit 0xf0
		jne first
		// edi = the second character of this place. Compare the rest, two at a time; on a
		// difference start again one further.
		lea edi, [esi - 1]
	rest:
		mov ah, byte ptr [ecx + 2]
		test ah, ah
		je found
		mov al, byte ptr [esi]
		add esi, 2
		_emit 0x38		// cmp al, ah
		_emit 0xe0
		jne start
		mov al, byte ptr [ecx + 3]
		test al, al
		je found
		mov ah, byte ptr [esi - 1]
		add ecx, 2
		_emit 0x38		// cmp al, ah
		_emit 0xe0
		je rest
		jmp start
	oneCharacter:
		// wanted has one character: the same as strchr. Go there, past the steps that fetch
		// the character from the stack.
		xor eax, eax
		pop esi
		pop ebx
		pop edi
		mov al, dl
		jmp strchr + 6
	found:
		lea eax, [edi - 1]
		pop esi
		pop ebx
		pop edi
		ret
	empty:
		// wanted is empty: the answer is the string itself.
		mov eax, edi
		pop esi
		pop ebx
		pop edi
		ret
	}
}

// X86-ASSEMBLY: a port to any other processor must replace this function.
// Does: Compares at most count characters of two strings without regard to upper and lower
//   case.
// In: a and b, two strings ended by a zero byte, and count, on the stack (the normal C
//   convention).
// Out: eax is 0 if they are the same, below 0 if a comes first, above 0 if b does.
// Changes: eax, ecx, edx and the flags, as any C function may.
// Uses: x86.
// Replace with: a comparison that turns both characters to lower case before comparing, and
//   stops after count of them: _strnicmp or strncasecmp in most C libraries.
// Evidence: the compiler library's own symbol, __strnicmp: the code of strnicmp.obj in
//   LIBCMT.LIB is the code here.
// Note: the older name strnicmp, which the game's code writes, is another name for this
//   function.
extern "C" __declspec(naked)
// FUNCTION: STARFLEETOP 0x007388f0
int __cdecl _strnicmp(const char* a, const char* b, size_t count)
{
	__asm
	{
		push ebp
		mov ebp, esp
		push edi
		push esi
		push ebx
		// ecx = count. Nothing to compare: the result is 0.
		mov ecx, dword ptr [ebp + 0x10]
		or ecx, ecx
		je leaving
		// esi = a, edi = b.
		mov esi, dword ptr [ebp + 8]
		mov edi, dword ptr [ebp + 0xc]
		// Does the program use another locale than the plain "C" one?
		lea eax, [g_00c7ffd4]
		cmp dword ptr [eax + 8], 0
		jne withLocale
		// No. bh = "A", bl = "Z", dh = 32, the distance from an upper case letter to its lower
		// case one.
		mov bh, 0x41
		mov bl, 0x5a
		mov dh, 0x20
		_emit 0x8d		// lea ecx, [ecx]
		_emit 0x49
		_emit 0x00
	next:
		// Take one character of each string; stop at the end of either.
		mov ah, byte ptr [esi]
		or ah, ah
		mov al, byte ptr [edi]
		je ended
		or al, al
		je ended
		inc esi
		inc edi
		// Make both lower case and compare.
		_emit 0x38		// cmp ah, bh
		_emit 0xfc
		jb lowerB
		_emit 0x38		// cmp ah, bl
		_emit 0xdc
		ja lowerB
		add ah, dh
	lowerB:
		_emit 0x38		// cmp al, bh
		_emit 0xf8
		jb compare
		_emit 0x38		// cmp al, bl
		_emit 0xd8
		ja compare
		add al, dh
	compare:
		_emit 0x38		// cmp ah, al
		_emit 0xc4
		jne different
		dec ecx
		jne next
	ended:
		// One string ended, or the count is used up. The same: 0.
		xor ecx, ecx
		_emit 0x38		// cmp ah, al
		_emit 0xc4
		je leaving
	different:
		// Different: -1 or 1.
		mov ecx, 0xffffffff
		jb leaving
		neg ecx
		jmp leaving
	withLocale:
		// Another locale: its tables must not change meanwhile. Say that a reader is at work
		// or, if the locale is being changed, take lock 19 (0x13) instead. What was done, 0 or
		// 1, stays on the stack.
		lock inc dword ptr [g_00c81d4c]
		cmp dword ptr [g_00c81d48], 0
		jg useLock
		push 0
		jmp start
	useLock:
		lock dec dword ptr [g_00c81d4c]
		mov ebx, ecx
		push 0x13
		call fn_0073b130
		mov dword ptr [esp], 1
		mov ecx, ebx
	start:
		// The same walk, with the locale's own rule for lower case.
		xor eax, eax
		xor ebx, ebx
		mov edi, edi
	localeNext:
		mov al, byte ptr [esi]
		or eax, eax
		mov bl, byte ptr [edi]
		je localeEnded
		or ebx, ebx
		je localeEnded
		inc esi
		inc edi
		push ecx
		push eax
		push ebx
		call fn_007382cd
		mov ebx, eax
		add esp, 4
		call fn_007382cd
		add esp, 4
		pop ecx
		cmp eax, ebx
		jne localeDifferent
		dec ecx
		jne localeNext
	localeEnded:
		xor ecx, ecx
		cmp eax, ebx
		je localeDone
	localeDifferent:
		mov ecx, 0xffffffff
		jb localeDone
		neg ecx
	localeDone:
		// Undo what was done above: count the reader out, or release the lock.
		pop eax
		or eax, eax
		jne releaseLock
		lock dec dword ptr [g_00c81d4c]
		jmp leaving
	releaseLock:
		mov ebx, ecx
		push 0x13
		call fn_0073b191
		add esp, 4
		mov ecx, ebx
	leaving:
		mov eax, ecx
		pop ebx
		pop esi
		pop edi
		leave
		ret
	}
}

// FUNCTION: STARFLEETOP 0x007389f1
extern "C" int __cdecl isdigit(int value)
{
	return g_0088eddc > 1 ? _isctype(value, 4) : g_0088ebd0[value] & 4;
}

// FUNCTION: STARFLEETOP 0x00738a19
extern "C" int __cdecl isspace(int value)
{
	return g_0088eddc > 1 ? _isctype(value, 8) : g_0088ebd0[value] & 8;
}

// FUNCTION: STARFLEETOP 0x00738a41
extern "C" int __cdecl isalnum(int value)
{
	return g_0088eddc > 1 ? _isctype(value, 0x107) : g_0088ebd0[value] & 0x107;
}

#include <string.h>

extern unsigned char g_00c81c41[];
char* fn_0073faa0(char* dest, const char* src, size_t n);

// HYPOTHESIS: split a path at its last separator and its final extension.
// 0x00537bc2 declares the C linkage. A lead byte consumes the next byte.
// FUNCTION: STARFLEETOP 0x00738a6f
extern "C" void fn_00738a6f(const char* path, char* drive, char* dir, char* name, char* extension)
{
	const char* dot = 0;
	if (strlen(path) >= 1 && path[1] == ':')
	{
		if (drive)
		{
			fn_0073faa0(drive, path, 2);
			drive[2] = 0;
		}
		path += 2;
	}
	else if (drive)
		*drive = 0;
	const char* leaf = 0;
	const char* p = path;
	const size_t maximum = 255;
	for (; *p; ++p)
	{
		if (g_00c81c41[(unsigned char)*p] & 4)
			++p;
		else if (*p == '/' || *p == '\\')
			leaf = p + 1;
		else if (*p == '.')
			dot = p;
	}
	if (leaf)
	{
		if (dir)
		{
			size_t n = (size_t)(leaf - path) < maximum ? leaf - path : maximum;
			fn_0073faa0(dir, path, n);
			dir[n] = 0;
		}
		path = leaf;
	}
	else if (dir)
		*dir = 0;
	if (dot && dot >= path)
	{
		if (name)
		{
			size_t n = (size_t)(dot - path) < maximum ? dot - path : maximum;
			fn_0073faa0(name, path, n);
			name[n] = 0;
		}
		if (extension)
		{
			size_t n = (size_t)(p - dot) < maximum ? p - dot : maximum;
			fn_0073faa0(extension, dot, n);
			extension[n] = 0;
		}
	}
	else
	{
		if (name)
		{
			size_t n = (size_t)(p - path) < maximum ? p - path : maximum;
			fn_0073faa0(name, path, n);
			name[n] = 0;
		}
		if (extension)
			*extension = 0;
	}
}

void fn_0073b130(int lock);
void fn_0073b191(int lock);
char* fn_00738bdd(int drive, char* buffer, int length);

// FUNCTION: STARFLEETOP 0x00738bb6
extern "C" char* __cdecl getcwd(char* buffer, int length)
{
	fn_0073b130(12);
	char* result = fn_00738bdd(0, buffer, length);
	fn_0073b191(12);
	return result;
}

#include <errno.h>

int fn_00738cb2(int drive);
unsigned long* fn_00737762();

// HYPOTHESIS: 0x00738bb6 requests the current directory with drive zero.
// Without a destination, length is the minimum allocation.
// FUNCTION: STARFLEETOP 0x00738bdd
char* fn_00738bdd(int drive, char* buffer, int length)
{
	char path[MAX_PATH];
	char* tail;
	unsigned int size;
	if (drive)
	{
		if (!fn_00738cb2(drive))
		{
			*fn_00737762() = ERROR_INVALID_DRIVE;
			errno = EACCES;
			return 0;
		}
		char name[4];
		name[0] = (char)(drive + '@');
		name[1] = ':';
		name[2] = '.';
		name[3] = 0;
		size = GetFullPathNameA(name, MAX_PATH, path, &tail);
	}
	else
		size = GetCurrentDirectoryA(MAX_PATH, path);
	if (!size || ++size > MAX_PATH)
		return 0;
	if (!buffer)
	{
		buffer = (char*)malloc((int)size > length ? (int)size : length);
		if (!buffer)
		{
			errno = ENOMEM;
			return 0;
		}
	}
	else if ((int)size > length)
	{
		errno = ERANGE;
		return 0;
	}
	return strcpy(buffer, path);
}

// HYPOTHESIS: drive zero means the current drive. Other drives start at one.
// FUNCTION: STARFLEETOP 0x00738cb2
int fn_00738cb2(int drive)
{
	if (!drive)
		return 1;
	char root[4];
	root[0] = (char)('@' + drive);
	root[1] = ':';
	root[2] = '\\';
	root[3] = 0;
	UINT type = GetDriveTypeA(root);
	return type != DRIVE_UNKNOWN && type != DRIVE_NO_ROOT_DIR;
}

// FUNCTION: STARFLEETOP 0x00738ce9
int fn_00738ce9(const char* from, const char* to)
{
	DWORD error;
	if (!MoveFileA(from, to))
		error = GetLastError();
	else
		error = 0;
	if (error)
	{
		fn_007376e6(error);
		return -1;
	}
	return 0;
}

#include <mbstring.h>
#include <sys/stat.h>

// HYPOTHESIS: 0x00738dcf maps file attributes and a path to the mode
// reported by stat. A drive root must be marked as a directory.
// FUNCTION: STARFLEETOP 0x00738d17
int fn_00738d17(unsigned int attributes, const char* path)
{
	attributes &= 0xff;
	const char* name = path;
	if (name[1] == ':')
		name += 2;
	unsigned int mode = ((*name == '\\' || *name == '/') && !name[1]) ||
		(attributes & 0x10) || !*name ? _S_IFDIR | _S_IEXEC : _S_IFREG;
	mode |= (((unsigned char)~attributes & 1) | 2) << 7;
	const unsigned char* ext = _mbsrchr((const unsigned char*)path, '.');
	if (ext && (!_mbsicmp(ext, (const unsigned char*)".exe") ||
		!_mbsicmp(ext, (const unsigned char*)".cmd") ||
		!_mbsicmp(ext, (const unsigned char*)".bat") ||
		!_mbsicmp(ext, (const unsigned char*)".com")))
		mode |= _S_IEXEC;
	mode |= (mode >> 3) & 070;
	mode |= (mode >> 6) & 07;
	return mode;
}

#include <time.h>

char* fn_0073fef4(const char* text, const char* chars);
int fn_0073fe79(int ch);
int fn_0073fe36();
char* fn_0073fd91(char* dest, const char* path, size_t capacity);
int fn_0073908a(const char* path);
time_t fn_0073fccf(int year, int month, int day, int hour, int minute, int second, int dst);

// HYPOTHESIS: a drive or share root can succeed when FindFirstFile fails.
// Its three timestamps all use midnight on 1 January 1980.
// FUNCTION: STARFLEETOP 0x00738dcf
int fn_00738dcf(const char* path, struct _stat* info)
{
	int drive;
	if (fn_0073fef4(path, "?*"))
	{
		errno = ENOENT;
		*fn_00737762() = ERROR_FILE_NOT_FOUND;
		return -1;
	}
	if (path[1] == ':')
	{
		if (path[0] && !path[2])
		{
			errno = ENOENT;
			*fn_00737762() = ERROR_FILE_NOT_FOUND;
			return -1;
		}
		drive = fn_0073fe79(path[0]) - 'a' + 1;
	}
	else
		drive = fn_0073fe36();
	WIN32_FIND_DATAA data;
	HANDLE handle = FindFirstFileA(path, &data);
	SYSTEMTIME parts;
	FILETIME local;
	if (handle == INVALID_HANDLE_VALUE)
	{
		char buffer[MAX_PATH];
		char* full;
		if (fn_0073fef4(path, "./\\") &&
			(full = fn_0073fd91(buffer, path, MAX_PATH)) &&
			(strlen(full) == 3 || fn_0073908a(full)) && GetDriveTypeA(full) > 1)
		{
			data.dwFileAttributes = FILE_ATTRIBUTE_DIRECTORY;
			data.nFileSizeLow = data.nFileSizeHigh = 0;
			data.cFileName[0] = 0;
			info->st_ctime = info->st_atime = info->st_mtime = fn_0073fccf(1980, 1, 1, 0, 0, 0, -1);
		}
		else
		{
			errno = ENOENT;
			*fn_00737762() = ERROR_FILE_NOT_FOUND;
			return -1;
		}
	}
	else
	{
		if (!FileTimeToLocalFileTime(&data.ftLastWriteTime, &local) || !FileTimeToSystemTime(&local, &parts))
		{
			fn_007376e6(GetLastError());
			FindClose(handle);
			return -1;
		}
		info->st_mtime = fn_0073fccf(parts.wYear, parts.wMonth, parts.wDay, parts.wHour, parts.wMinute, parts.wSecond, -1);
		if (data.ftLastAccessTime.dwLowDateTime || data.ftLastAccessTime.dwHighDateTime)
		{
			if (!FileTimeToLocalFileTime(&data.ftLastAccessTime, &local) || !FileTimeToSystemTime(&local, &parts))
			{
				fn_007376e6(GetLastError());
				FindClose(handle);
				return -1;
			}
			info->st_atime = fn_0073fccf(parts.wYear, parts.wMonth, parts.wDay, parts.wHour, parts.wMinute, parts.wSecond, -1);
		}
		else
			info->st_atime = info->st_mtime;
		if (data.ftCreationTime.dwLowDateTime || data.ftCreationTime.dwHighDateTime)
		{
			if (!FileTimeToLocalFileTime(&data.ftCreationTime, &local) || !FileTimeToSystemTime(&local, &parts))
			{
				fn_007376e6(GetLastError());
				FindClose(handle);
				return -1;
			}
			info->st_ctime = fn_0073fccf(parts.wYear, parts.wMonth, parts.wDay, parts.wHour, parts.wMinute, parts.wSecond, -1);
		}
		else
			info->st_ctime = info->st_mtime;
		FindClose(handle);
	}
	info->st_mode = (unsigned short)fn_00738d17(data.dwFileAttributes, path);
	info->st_size = data.nFileSizeLow;
	info->st_rdev = info->st_dev = drive - 1;
	info->st_nlink = 1;
	info->st_uid = info->st_gid = info->st_ino = 0;
	return 0;
}
