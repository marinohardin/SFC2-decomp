// Unit:      unsorted/fn_00737479.cpp
// Functions: 0x00737479 to 0x007379ce, 14 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)

// HYPOTHESIS: the fourth argument selects the unsigned conversion.
unsigned long fn_007374ca(const char* text, char** end, int base, int flags);

extern "C" __declspec(dllimport) void __stdcall RaiseException(unsigned long code, unsigned long flags,
	unsigned long count, const unsigned long* arguments);

// HYPOTHESIS: the exception record handed to the system, its three arguments last.
struct fn_00737479_record
{
	unsigned long code;
	unsigned long flags;
	void* record;
	void* address;
	unsigned long count;
	unsigned long magic;
	void* object;
	const void* info;
};

// FUNCTION: STARFLEETOP 0x00737479
extern "C" void __stdcall _CxxThrowException(void* object, _ThrowInfo* info)
{
	static const fn_00737479_record pattern = { 0xe06d7363, 1, 0, 0, 3, 0x19930520, 0, 0 };
	fn_00737479_record thrown = pattern;
	thrown.object = object;
	thrown.info = info;
	RaiseException(thrown.code, thrown.flags, thrown.count, (const unsigned long*)&thrown.magic);
}

// FUNCTION: STARFLEETOP 0x007374b3
extern "C" long __cdecl strtol(const char* text, char** end, int base)
{
	return (long)fn_007374ca(text, end, base, 0);
}

#include <errno.h>
#include <limits.h>

extern int g_0088eddc;
extern const unsigned short* g_0088ebd0;
extern "C" int __cdecl _isctype(int, int);
extern "C" int __cdecl toupper(int value);

// HYPOTHESIS: 0x007374b3 requests signed bounds and 0x007376cf passes
// bit 0 for unsigned bounds. Keep scanning after an overflow.
// FUNCTION: STARFLEETOP 0x007374ca
unsigned long fn_007374ca(const char* text, char** end, int base, int flags)
{
	unsigned long result = 0;
	const char* p = text;
	char ch = *p++;
	while (g_0088eddc > 1 ? _isctype((unsigned char)ch, 8) : g_0088ebd0[(unsigned char)ch] & 8)
		ch = *p++;
	if (ch == '-')
	{
		flags |= 2;
		ch = *p++;
	}
	else if (ch == '+')
		ch = *p++;
	if (base < 0 || base == 1 || base > 36)
	{
		if (end)
			*end = (char*)text;
		return 0;
	}
	if (base == 0)
	{
		if (ch != '0')
			base = 10;
		else if (*p == 'x' || *p == 'X')
			base = 16;
		else
			base = 8;
	}
	if (base == 16 && ch == '0' && (*p == 'x' || *p == 'X'))
	{
		++p;
		ch = *p++;
	}
	unsigned long cutoff = ULONG_MAX / base;
	for (;;)
	{
		unsigned int digit;
		if (g_0088eddc > 1 ? _isctype((unsigned char)ch, 4) : g_0088ebd0[(unsigned char)ch] & 4)
			digit = ch - '0';
		else if (g_0088eddc > 1 ? _isctype((unsigned char)ch, 0x103) : g_0088ebd0[(unsigned char)ch] & 0x103)
			digit = toupper(ch) - 'A' + 10;
		else
			break;
		if (digit >= (unsigned int)base)
			break;
		flags |= 8;
		if (result < cutoff || (result == cutoff && digit <= ULONG_MAX % base))
			result = result * base + digit;
		else
			flags |= 4;
		ch = *p++;
	}
	--p;
	if (!(flags & 8))
	{
		if (end)
			p = text;
		result = 0;
	}
	else if ((flags & 4) || (!(flags & 1) &&
		(((flags & 2) && result > (unsigned long)LONG_MAX + 1) ||
		 (!(flags & 2) && result > (unsigned long)LONG_MAX))))
	{
		errno = ERANGE;
		if (flags & 1)
			result = ULONG_MAX;
		else
			result = (flags & 2) ? (unsigned long)LONG_MAX + 1 : LONG_MAX;
	}
	if (end)
		*end = (char*)p;
	if (flags & 2)
		result = (unsigned long)-(long)result;
	return result;
}

// FUNCTION: STARFLEETOP 0x007376cf
extern "C" unsigned long __cdecl strtoul(const char* text, char** end, int base)
{
	return fn_007374ca(text, end, base, 1);
}

// HYPOTHESIS: 45 pairs of OS errors and CRT errors occupy 0x0088e928 to 0x0088ea90.
extern unsigned long g_0088e928[45][2];
unsigned long* fn_00737762();

// FUNCTION: STARFLEETOP 0x007376e6
void fn_007376e6(unsigned long error)
{
	*fn_00737762() = error;
	for (unsigned int i = 0; i < 45; ++i)
	{
		if (error == g_0088e928[i][0])
		{
			errno = (int)g_0088e928[i][1];
			return;
		}
	}
	if (error >= 19 && error <= 36)
		errno = EACCES;
	else if (error >= 188 && error <= 202)
		errno = ENOEXEC;
	else
		errno = EINVAL;
}

// HYPOTHESIS: the shared per-thread object is viewed as bytes here.
unsigned char* fn_0073c023();

// FUNCTION: STARFLEETOP 0x00737759
extern "C" int* __cdecl _errno()
{
	return (int*)(fn_0073c023() + 8);
}

// HYPOTHESIS: an unsigned long error slot follows the int at +8.
// FUNCTION: STARFLEETOP 0x00737762
unsigned long* fn_00737762()
{
	return (unsigned long*)(fn_0073c023() + 12);
}

#include <locale.h>

extern lconv* g_0088eac8;

// FUNCTION: STARFLEETOP 0x0073776b
extern "C" lconv* __cdecl localeconv()
{
    return g_0088eac8;
}

#include <stdarg.h>
#include <stdio.h>
#include <string.h>

int fn_0073cb5b(FILE* stream, const char* format, va_list args);

// FUNCTION: STARFLEETOP 0x00737771
extern "C" int __cdecl sscanf(const char* text, const char* format, ...)
{
	FILE stream;
	stream._flag = 0x49;
	stream._ptr = stream._base = (char*)text;
	stream._cnt = strlen(text);
	va_list args;
	va_start(args, format);
	int result = fn_0073cb5b(&stream, format, args);
	va_end(args);
	return result;
}

// X86-ASSEMBLY: a port to any other processor must replace this function.
// Does: The last three steps of strchr when the character is found before the address is
//   divisible by 4: returns its address. It is a piece of that function which the library
//   keeps in front of it, not a function of its own.
// In: edx is one past the character found; the ebx of strchr's caller is on top of the stack.
// Out: eax is the address of the character.
// Changes: ebx, which gets its old value back.
// Uses: x86.
// Replace with: nothing of its own: goes away with strchr (0x007377c0).
// Layout: strchr jumps back to here by a short distance. That fits only with this piece 16
//   bytes before the start of strchr; the original has 11 bytes of filling between them.
// Evidence: the first bytes of strchr.obj in LIBCMT.LIB are the code here. The library gives
//   the place no symbol; the name is this repository's.
extern "C" __declspec(naked)
// FUNCTION: STARFLEETOP 0x007377b0
void __cdecl strchr_foundAligning()
{
	__asm
	{
		lea eax, [edx - 1]
		pop ebx
		ret
	}
}

// X86-ASSEMBLY: a port to any other processor must replace this function.
// Does: Finds the first place of a character in a string.
// In: string, ended by a zero byte, and character, whose lowest byte is used, on the stack
//   (the normal C convention).
// Out: eax is the address of the character, or 0 if the string does not have it.
// Changes: eax, ecx, edx and the flags, as any C function may.
// Uses: x86.
// Replace with: strchr from the standard C library (<string.h>).
// Layout: jumps back by a short distance to the piece at 0x007377b0, 16 bytes before its
//   start; strstr (0x00738870) jumps to its seventh byte.
// Evidence: the compiler library's own symbol, _strchr: the code of strchr.obj in LIBCMT.LIB
//   is the code here.
extern "C" __declspec(naked)
// FUNCTION: STARFLEETOP 0x007377c0
char* __cdecl strchr(const char* string, int character)
{
	__asm
	{
		// al = character.
		xor eax, eax
		mov al, byte ptr [esp + 8]
		// strstr joins here (the library calls the place ___from_strstr_to_strchr). edx =
		// string; one character at a time until the address is divisible by 4.
		push ebx
		mov ebx, eax
		shl eax, 8
		mov edx, dword ptr [esp + 8]
		test edx, 3
		je aligned
	lead:
		mov cl, byte ptr [edx]
		inc edx
		_emit 0x38		// cmp cl, bl
		_emit 0xd9
		// Found: to the piece in front of this function.
		_emit 0x74		// je to 0x007377b0
		_emit 0xd1
		test cl, cl
		je none
		test edx, 3
		jne lead
	aligned:
		// Repeat the character in all four bytes of ebx.
		or ebx, eax
		push edi
		mov eax, ebx
		shl ebx, 0x10
		push esi
		or ebx, eax
	four:
		// Four characters at once, with two tests: is one of them the wanted one, and is one
		// of them 0?
		mov ecx, dword ptr [edx]
		mov edi, 0x7efefeff
		mov eax, ecx
		mov esi, edi
		xor ecx, ebx
		add esi, eax
		add edi, ecx
		xor ecx, 0xffffffff
		xor eax, 0xffffffff
		xor ecx, edi
		xor eax, esi
		add edx, 4
		and ecx, 0x81010100
		jne which
		and eax, 0x81010100
		je four
		and eax, 0x1010100
		jne nonePop
		and esi, 0x80000000
		jne four
	nonePop:
		pop esi
		pop edi
	none:
		pop ebx
		xor eax, eax
		ret
	which:
		// Which came first, the character or the end? If neither, go on.
		mov eax, dword ptr [edx - 4]
		_emit 0x38		// cmp al, bl
		_emit 0xd8
		je at0
		test al, al
		je nonePop
		_emit 0x38		// cmp ah, bl
		_emit 0xdc
		je at1
		test ah, ah
		je nonePop
		shr eax, 0x10
		_emit 0x38		// cmp al, bl
		_emit 0xd8
		je at2
		test al, al
		je nonePop
		_emit 0x38		// cmp ah, bl
		_emit 0xdc
		je at3
		test ah, ah
		je nonePop
		jmp four
	at3:
		pop esi
		pop edi
		lea eax, [edx - 1]
		pop ebx
		ret
	at2:
		lea eax, [edx - 2]
		pop esi
		pop edi
		pop ebx
		ret
	at1:
		lea eax, [edx - 3]
		pop esi
		pop edi
		pop ebx
		ret
	at0:
		lea eax, [edx - 4]
		pop esi
		pop edi
		pop ebx
		ret
	}
}

int fn_0073d60c(FILE* stream, const char* format, va_list args);
int fn_0073c1e1(int ch, FILE* stream);

// FUNCTION: STARFLEETOP 0x0073787c
extern "C" int __cdecl sprintf(char* text, const char* format, ...)
{
	FILE stream;
	va_list args;
	va_start(args, format);
	stream._flag = 0x42;
	stream._ptr = stream._base = text;
	stream._cnt = 0x7fffffff;
	int result = fn_0073d60c(&stream, format, args);
	if (--stream._cnt >= 0)
		*stream._ptr = 0;
	else
		fn_0073c1e1(0, &stream);
	return result;
}

// X86-ASSEMBLY: a port to any other processor must replace this function.
// Does: Copies at most count characters of a string, and fills up with zero bytes to exactly
//   count. If the string is as long as count or longer, the copy has no zero byte at its end.
// In: to, from, a string ended by a zero byte, and count, on the stack (the normal C
//   convention).
// Out: eax is to.
// Changes: eax, ecx, edx and the flags, as any C function may.
// Uses: x86.
// Replace with: strncpy from the standard C library (<string.h>).
// Evidence: the compiler library's own symbol, _strncpy: the code of strncpy.obj in
//   LIBCMT.LIB is the code here.
extern "C" __declspec(naked)
// FUNCTION: STARFLEETOP 0x007378d0
char* __cdecl strncpy(char* to, const char* from, size_t count)
{
	__asm
	{
		// ecx = count; none: return at once.
		mov ecx, dword ptr [esp + 0xc]
		push edi
		test ecx, ecx
		je nothing
		push esi
		push ebx
		mov ebx, ecx
		// esi = from, edi = to. ebx keeps the count.
		mov esi, dword ptr [esp + 0x14]
		test esi, 3
		mov edi, dword ptr [esp + 0x10]
		jne lead
		shr ecx, 2
		jne four
		jmp single
	lead:
		// One character at a time until the address of from is divisible by 4.
		mov al, byte ptr [esi]
		inc esi
		mov byte ptr [edi], al
		inc edi
		dec ecx
		je done
		test al, al
		je padLead
		test esi, 3
		jne lead
		mov ebx, ecx
		shr ecx, 2
		jne four
	few:
		// The 0 to 3 characters left.
		and ebx, 3
		je done
	single:
		mov al, byte ptr [esi]
		inc esi
		mov byte ptr [edi], al
		inc edi
		test al, al
		je padNext
		dec ebx
		jne single
	done:
		// count is used up. Return to; there may be no zero byte.
		mov eax, dword ptr [esp + 0x10]
		pop ebx
		pop esi
		pop edi
		ret
	padLead:
		// The string ended: fill what is left of count with zero bytes, single ones first.
		test edi, 3
		je padWords
	padByte:
		mov byte ptr [edi], al
		inc edi
		dec ecx
		je finish
		test edi, 3
		jne padByte
	padWords:
		mov ebx, ecx
		shr ecx, 2
		jne padFour
	padLast:
		mov byte ptr [edi], al
		inc edi
	padNext:
		dec ebx
		jne padLast
		pop ebx
		pop esi
	nothing:
		mov eax, dword ptr [esp + 8]
		pop edi
		ret
	storeFour:
		// None of the four is 0: store them.
		mov dword ptr [edi], edx
		add edi, 4
		dec ecx
		je few
	four:
		// Read four characters at once: adding 0x7efefeff and comparing the carries tells
		// whether one of them may be 0.
		mov edx, 0x7efefeff
		mov eax, dword ptr [esi]
		add edx, eax
		xor eax, 0xffffffff
		xor eax, edx
		mov edx, dword ptr [esi]
		add esi, 4
		test eax, 0x81010100
		je storeFour
		// One may be: clear everything after it and store the word.
		test dl, dl
		je lastOne
		test dh, dh
		je lastTwo
		test edx, 0xff0000
		je lastThree
		test edx, 0xff000000
		jne storeFour
		mov dword ptr [edi], edx
		jmp padAfter
	lastThree:
		and edx, 0xffff
		mov dword ptr [edi], edx
		jmp padAfter
	lastTwo:
		and edx, 0xff
		mov dword ptr [edi], edx
		jmp padAfter
	lastOne:
		xor edx, edx
		mov dword ptr [edi], edx
	padAfter:
		add edi, 4
		xor eax, eax
		dec ecx
		je padRest
	padFour:
		// Fill with whole words of zeros.
		xor eax, eax
	padStore:
		mov dword ptr [edi], eax
		add edi, 4
		dec ecx
		jne padStore
	padRest:
		and ebx, 3
		jne padLast
	finish:
		mov eax, dword ptr [esp + 0x10]
		pop ebx
		pop esi
		pop edi
		ret
	}
}

// HYPOTHESIS: the caller supplies 24 bytes and consumes only the double at +16.
struct fn_0073de16_result
{
	unsigned char field_00[16];
	double field_10;
};

fn_0073de16_result* fn_0073de16(fn_0073de16_result* result, const char* text, unsigned int length, int a, int b);

// FUNCTION: STARFLEETOP 0x007379ce
extern "C" double __cdecl atof(const char* text)
{
	fn_0073de16_result result;
	while (g_0088eddc > 1 ? _isctype((unsigned char)*text, 8)
		: g_0088ebd0[(unsigned char)*text] & 8)
		++text;
	return fn_0073de16(&result, text, strlen(text), 0, 0)->field_10;
}
