// Unit:      unsorted/fn_00739000.cpp
// Functions: 0x0073908a to 0x00739f4d, 40 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)

#include <string.h>

// HYPOTHESIS: 0x00738dcf accepts a network share root with one optional trailing separator.
// FUNCTION: STARFLEETOP 0x0073908a
int fn_0073908a(const char* path)
{
	if (strlen(path) < 5 || (path[0] != '\\' && path[0] != '/') ||
		(path[1] != '\\' && path[1] != '/'))
		return 0;
	const char* p = path + 3;
	while (*p && *p != '\\' && *p != '/')
		++p;
	if (!*p || !p[1])
		return 0;
	++p;
	while (*p && *p != '\\' && *p != '/')
		++p;
	if (*p && p[1])
		return 0;
	return 1;
}

#include <windows.h>
#include <time.h>

extern SYSTEMTIME g_00c7feb8;
extern int g_00c7feb0;
time_t fn_0073fccf(int year, int month, int day, int hour, int minute, int second, int dst);

// HYPOTHESIS: the cached daylight-saving flag is valid within one UTC minute.
// FUNCTION: STARFLEETOP 0x007390fa
extern "C" time_t __cdecl time(time_t* out)
{
	SYSTEMTIME local;
	SYSTEMTIME utc;
	TIME_ZONE_INFORMATION zone;
	GetLocalTime(&local);
	GetSystemTime(&utc);
	int dst;
	if (utc.wMinute == g_00c7feb8.wMinute && utc.wHour == g_00c7feb8.wHour &&
		utc.wDay == g_00c7feb8.wDay && utc.wMonth == g_00c7feb8.wMonth &&
		utc.wYear == g_00c7feb8.wYear)
		dst = g_00c7feb0;
	else
	{
		DWORD state = GetTimeZoneInformation(&zone);
		if (state != TIME_ZONE_ID_INVALID)
		{
			if (state == TIME_ZONE_ID_DAYLIGHT && zone.DaylightDate.wMonth && zone.DaylightBias)
				dst = 1;
			else
				dst = 0;
		}
		else
			dst = -1;
		g_00c7feb8 = utc;
		g_00c7feb0 = dst;
	}
	time_t result = fn_0073fccf(local.wYear, local.wMonth, local.wDay, local.wHour, local.wMinute, local.wSecond, dst);
	if (out)
		*out = result;
	return result;
}

// FUNCTION: STARFLEETOP 0x007391d6
extern "C" double __cdecl difftime(time_t time1, time_t time0)
{
	return (double)(time1 - time0);
}

#include <stddef.h>

// FUNCTION: STARFLEETOP 0x007391e7
extern "C" size_t __cdecl wcslen(const wchar_t* text)
{
	const wchar_t* end = text;
	while (*end++)
		;
	return end - text - 1;
}

void fn_00739231(unsigned long value, char* text, unsigned int radix, int negative);

// FUNCTION: STARFLEETOP 0x00739204
extern "C" char* __cdecl _itoa(int value, char* text, int radix)
{
	if (radix == 10 && value < 0)
		fn_00739231(value, text, 10, 1);
	else
		fn_00739231(value, text, radix, 0);
	return text;
}

// FUNCTION: STARFLEETOP 0x00739231
void fn_00739231(unsigned long value, char* text, unsigned int radix, int negative)
{
	if (negative)
	{
		*text++ = '-';
		value = -value;
	}
	char* first = text;
	do
	{
		unsigned int digit = (unsigned int)(value % radix);
		value /= radix;
		if (digit > 9)
			*text++ = (char)('a' + digit - 10);
		else
			*text++ = (char)('0' + digit);
	} while (value > 0);
	*text = 0;
	--text;
	do
	{
		char temp = *text;
		*text = *first;
		*first = temp;
		--text;
		++first;
	} while (first < text);
}

// The compiler's runtime library, floating-point mathematics. Its shared helpers are in
// unsorted/fn_0073E000.cpp and unsorted/fn_00740000.cpp.
extern "C" void _checkTOS_withFB();
extern "C" void _fload_withFB();		// 0x0073e0b5
extern "C" void _convertTOStoQNaN();
extern "C" void _load_CW();
extern "C" void _fast_exit();
extern "C" void _math_exit();			// 0x0073e11b
extern "C" void _startOneArgErrorHandling();	// 0x0073e217
extern "C" int __fastflag;			// 0x00c7fea4, not 0: skip the checks of results
extern "C" unsigned short _DEFAULT_CW_in_mem;	// 0x007bbec8, the usual x87 settings
extern "C" char _pi_by_2_to_61[10];		// 0x007bbeca, a large multiple of pi, 10-byte float
extern "C" char _indefinite[10];		// 0x0088f170, "not a number", 10-byte float
extern "C" char _piby2[10];			// 0x0088f17a, half of pi, 10-byte float
extern "C" char _infinity[10];			// 0x0088f510, infinity, 10-byte float
extern "C" double __cdecl asin(double x);
extern char g_0088eb60[];			// "asin"

// X86-ASSEMBLY: a port to any other processor must replace this function.
// Does: Computes the arc sine of a number the caller already holds in a floating-point
//   register: the angle, in radians, whose sine is x.
// In: st(0), the top of the x87 floating-point stack, is x. Not the normal convention:
//   nothing is on the machine stack.
// Out: st(0) is the result.
// Changes: eax, ecx, edx, the flags, and the x87 stack slot of x.
// Uses: x86, x87.
// Replace with: nothing. Only the compiler calls it, for asin() under some optimisation
//   settings, and nothing in this game does. A port's compiler has its own.
// Layout: calls 9 bytes into asin, past its first two instructions.
// Evidence: the compiler library's own symbol, __CIasin: the code of asin.obj in LIBCMT.LIB
//   is the code here.
extern "C" __declspec(naked)
// FUNCTION: STARFLEETOP 0x00739290
void __cdecl _CIasin()
{
	__asm
	{
		// Copy x to the stack as an 8-byte double, where the shared body looks for it.
		sub esp, 8
		fst qword ptr [esp]
		// Is x an infinity or not a number? The answer is left in eax and the flags.
		call _checkTOS_withFB
		// Enter asin after its own two instructions, which load x: here it is loaded.
		call asin + 9
		add esp, 8
		ret
	}
}

// X86-ASSEMBLY: a port to any other processor must replace this function.
// Does: Computes the arc sine of x, in radians.
// In: x, a double, on the stack (the normal C convention).
// Out: st(0) is the result, as C returns a double.
// Changes: eax, ecx, edx and the flags, as any C function may.
// Uses: x86, x87.
// Replace with: asin from the standard C library (<math.h>).
// Evidence: the compiler library's own symbol, _asin: the code of asin.obj in LIBCMT.LIB is
//   the code here.
extern "C" __declspec(naked)
// FUNCTION: STARFLEETOP 0x007392a4
double __cdecl asin(double x)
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
		call _load_CW
	masked:
		// Is x between -1 and 1? Its exponent (in eax, without the sign) tells.
		cmp eax, 0x3ff00000
		jae large
		// The angle whose tangent is x divided by the square root of (1 + x) * (1 - x).
		fld1
		fadd st(0), st(1)
		fld1
		fsub st(0), st(2)
		fmulp st(1), st(0)
		fsqrt
		fpatan
	leaving:
		// Done. If the program asked for fast mathematics, leave without checking the result;
		// otherwise go through the check for lost precision (edx is the number of this
		// function, ecx its name, for an error report).
		cmp dword ptr [__fastflag], 0
		jne _fast_exit
		mov edx, 0xe
		lea ecx, [g_0088eb60]
		jmp _math_exit
	large:
		// Not between: only exactly 1 and -1 have an arc sine, half of pi and minus that.
		ja invalid
		mov eax, dword ptr [esp + 0xc]
		mov ecx, eax
		and eax, 0xfffff
		or eax, dword ptr [esp + 8]
		jne invalid
		and ecx, 0x80000000
		fstp st(0)
		fld tbyte ptr [_piby2]
		je leaving
		fchs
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
	invalid:
		// No arc sine: the result is "not a number", error 1.
		fstp st(0)
		fld tbyte ptr [_indefinite]
		mov eax, 1
	failed:
		// Report the error in eax (1 = argument outside the domain) unless fast mathematics is
		// on.
		cmp dword ptr [__fastflag], 0
		jne _fast_exit
		mov edx, 0xe
		lea ecx, [g_0088eb60]
		call _startOneArgErrorHandling
		pop edx
		ret
	}
}

extern "C" double __cdecl tan(double x);
extern char g_0088eb70[];			// "tan"

// X86-ASSEMBLY: a port to any other processor must replace this function.
// Does: Computes the tangent of a number the caller already holds in a floating-point
//   register: x in radians.
// In: st(0), the top of the x87 floating-point stack, is x. Not the normal convention:
//   nothing is on the machine stack.
// Out: st(0) is the result.
// Changes: eax, ecx, edx, the flags, and the x87 stack slot of x.
// Uses: x86, x87.
// Replace with: nothing. Only the compiler calls it, for tan() under some optimisation
//   settings, and nothing in this game does. A port's compiler has its own.
// Layout: calls 9 bytes into tan, past its first two instructions.
// Evidence: the compiler library's own symbol, __CItan: the code of tan.obj in LIBCMT.LIB is
//   the code here.
extern "C" __declspec(naked)
// FUNCTION: STARFLEETOP 0x00739360
void __cdecl _CItan()
{
	__asm
	{
		// Copy x to the stack as an 8-byte double, where the shared body looks for it.
		sub esp, 8
		fst qword ptr [esp]
		// Is x an infinity or not a number? The answer is left in eax and the flags.
		call _checkTOS_withFB
		// Enter tan after its own two instructions, which load x: here it is loaded.
		call tan + 9
		add esp, 8
		ret
	}
}

// X86-ASSEMBLY: a port to any other processor must replace this function.
// Does: Computes the tangent of x, x in radians.
// In: x, a double, on the stack (the normal C convention).
// Out: st(0) is the result, as C returns a double.
// Changes: eax, ecx, edx and the flags, as any C function may.
// Uses: x86, x87.
// Replace with: tan from the standard C library (<math.h>).
// Evidence: the compiler library's own symbol, _tan: the code of tan.obj in LIBCMT.LIB is the
//   code here.
extern "C" __declspec(naked)
// FUNCTION: STARFLEETOP 0x00739374
double __cdecl tan(double x)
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
		// The tangent. The processor also leaves the number 1 on top, which is dropped, and
		// refuses numbers of 2 to the 63rd and more: then reduce first.
		fptan
		fstsw ax
		sahf
		jp reduce
		fstp st(0)
	leaving:
		// Done. If the program asked for fast mathematics, leave without checking the result;
		// otherwise go through the check for lost precision (edx is the number of this
		// function, ecx its name, for an error report).
		cmp dword ptr [__fastflag], 0
		jne _fast_exit
		mov edx, 0x20
		lea ecx, [g_0088eb70]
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
		fptan
		fstp st(0)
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
		// An infinity has no tangent: the result is "not a number", error 1.
		fstp st(0)
		fld tbyte ptr [_indefinite]
		mov eax, 1
	failed:
		// Report the error in eax (1 = argument outside the domain) unless fast mathematics is
		// on.
		cmp dword ptr [__fastflag], 0
		jne _fast_exit
		mov edx, 0x20
		lea ecx, [g_0088eb70]
		call _startOneArgErrorHandling
		pop edx
		ret
	}
}

#include <stdlib.h>

void fn_007395b4(char* first, char* second, unsigned int width);
void fn_00739566(char* low, char* high, unsigned int width,
	int (__cdecl *compare)(const void*, const void*));

// The 0x78 bytes between the stack bases allow 30 pending ranges.
// Each high pointer denotes the last element of its range.
// FUNCTION: STARFLEETOP 0x00739412
extern "C" void __cdecl qsort(void* base, size_t count, size_t width,
	int (__cdecl *compare)(const void*, const void*))
{
	char* lows[30];
	char* highs[30];
	if (count < 2 || !width)
		return;
	int level = 0;
	char* low = (char*)base;
	char* high = low + (count - 1) * width;
	for (;;)
	{
		size_t n = (high - low) / width + 1;
		if (n <= 8)
			fn_00739566(low, high, width, compare);
		else
		{
			fn_007395b4(low + (n / 2) * width, low, width);
			char* left = low;
			char* right = high + width;
			for (;;)
			{
				do
					left += width;
				while (left <= high && compare(left, low) <= 0);
				do
					right -= width;
				while (right > low && compare(right, low) >= 0);
				if (right < left)
					break;
				fn_007395b4(left, right, width);
			}
			fn_007395b4(low, right, width);
			if (right - low - 1 >= high - left)
			{
				if (low + width < right)
				{
					lows[level] = low;
					highs[level] = right - width;
					++level;
				}
				if (left < high)
				{
					low = left;
					continue;
				}
			}
			else
			{
				if (left < high)
				{
					lows[level] = left;
					highs[level] = high;
					++level;
				}
				if (low + width < right)
				{
					high = right - width;
					continue;
				}
			}
		}
		if (--level < 0)
			return;
		low = lows[level];
		high = highs[level];
	}
}

// The high argument addresses the last element, not the end of the array.
// FUNCTION: STARFLEETOP 0x00739566
void fn_00739566(char* low, char* high, unsigned int width, int (__cdecl *compare)(const void*, const void*))
{
	while (high > low)
	{
		char* best = low;
		for (char* p = low + width; p <= high; p += width)
			if (compare(p, best) > 0)
				best = p;
		fn_007395b4(best, high, width);
		high -= width;
	}
}

// 0x00739412 passes two element addresses and the element width.
// FUNCTION: STARFLEETOP 0x007395b4
void fn_007395b4(char* first, char* second, unsigned int width)
{
	if (first != second)
		while (width--)
		{
			char saved = *first;
			*first++ = *second;
			*second++ = saved;
		}
}

extern "C" double __cdecl atan(double x);
extern char g_0088eb80[];			// "atan"

// X86-ASSEMBLY: a port to any other processor must replace this function.
// Does: Computes the arc tangent of a number the caller already holds in a floating-point
//   register: the angle, in radians, whose tangent is x.
// In: st(0), the top of the x87 floating-point stack, is x. Not the normal convention:
//   nothing is on the machine stack.
// Out: st(0) is the result.
// Changes: eax, ecx, edx, the flags, and the x87 stack slot of x.
// Uses: x86, x87.
// Replace with: nothing. Only the compiler calls it, for atan() under some optimisation
//   settings, and nothing in this game does. A port's compiler has its own.
// Layout: calls 9 bytes into atan, past its first two instructions.
// Evidence: the compiler library's own symbol, __CIatan: the code of atan.obj in LIBCMT.LIB
//   is the code here.
extern "C" __declspec(naked)
// FUNCTION: STARFLEETOP 0x007395e0
void __cdecl _CIatan()
{
	__asm
	{
		// Copy x to the stack as an 8-byte double, where the shared body looks for it.
		sub esp, 8
		fst qword ptr [esp]
		// Is x an infinity or not a number? The answer is left in eax and the flags.
		call _checkTOS_withFB
		// Enter atan after its own two instructions, which load x: here it is loaded.
		call atan + 9
		add esp, 8
		ret
	}
}

// X86-ASSEMBLY: a port to any other processor must replace this function.
// Does: Computes the arc tangent of x, in radians, between minus and plus half of pi.
// In: x, a double, on the stack (the normal C convention).
// Out: st(0) is the result, as C returns a double.
// Changes: eax, ecx, edx and the flags, as any C function may.
// Uses: x86, x87.
// Replace with: atan from the standard C library (<math.h>).
// Evidence: the compiler library's own symbol, _atan: the code of atan.obj in LIBCMT.LIB is
//   the code here.
extern "C" __declspec(naked)
// FUNCTION: STARFLEETOP 0x007395f4
double __cdecl atan(double x)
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
		// The angle whose tangent is x divided by 1.
		fld1
		fpatan
	leaving:
		// Done. If the program asked for fast mathematics, leave without checking the result;
		// otherwise go through the check for lost precision (edx is the number of this
		// function, ecx its name, for an error report).
		cmp dword ptr [__fastflag], 0
		jne _fast_exit
		mov edx, 0xf
		lea ecx, [g_0088eb80]
		jmp _math_exit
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
		// An infinity: half of pi, with the sign of x.
		fstp st(0)
		fld tbyte ptr [_piby2]
		test eax, 0x80000000
		je leaving
		fchs
		jmp leaving
		// Nothing jumps here; kept because the original has it.
		mov eax, 1
	failed:
		// Report the error in eax (1 = argument outside the domain) unless fast mathematics is
		// on.
		cmp dword ptr [__fastflag], 0
		jne _fast_exit
		mov edx, 0xf
		lea ecx, [g_0088eb80]
		call _startOneArgErrorHandling
		pop edx
		ret
	}
}

extern unsigned int g_0088eb88;			// the floating-point settings floor works with
unsigned int fn_0073f623(unsigned int control, unsigned int mask);
int fn_0073f4eb(double value);
double fn_0073ee0a(int operation, double value, unsigned int control);
double fn_0073ee5e(int flags, int operation, double value, double result, unsigned int control);
extern "C" double __cdecl _frnd(double value);

// Rounds down, by rounding with the settings in g_0088eb88. The error handler knows floor as
// operation 11; fabs (0x0073851e) has the same frame.
// HYPOTHESIS: two things differ. The original stores the rounded number and loads it back (fstp, fld)
// where this body gives one fst, as at 0x00740357; and it tests control & 0x20 after the first block
// that restores the settings, jumping back to that block, where this body tests it before.
// A volatile result, a goto, one joined condition and long double casts do not change either.
// FUNCTION: STARFLEETOP 0x0073967f
extern "C" double __cdecl floor(double value)
{
	unsigned int control = fn_0073f623(g_0088eb88, 0xffff);
	if ((((unsigned short*)&value)[3] & 0x7ff0) == 0x7ff0)
	{
		switch (fn_0073f4eb(value))
		{
		case 1:
		case 2:
			fn_0073f623(control, 0xffff);
			return value;
		case 3:
			return fn_0073ee0a(11, value, control);
		default:
			return fn_0073ee5e(8, 11, value, value + 1.0, control);
		}
	}
	double result = _frnd(value);
	if (result == value)
	{
		fn_0073f623(control, 0xffff);
		return result;
	}
	if (control & 0x20)
	{
		fn_0073f623(control, 0xffff);
		return result;
	}
	return fn_0073ee5e(16, 11, value, result, control);
}

extern "C" double __cdecl pow(double x, double y);

// X86-ASSEMBLY: a port to any other processor must replace this function.
// Does: Computes x to the power y, for two numbers the caller already holds in floating-point
//   registers.
// In: st(1) is x and st(0) is y, on the x87 floating-point stack. Not the normal convention:
//   nothing is on the machine stack.
// Out: st(0) is the result; x and y are gone from the x87 stack.
// Changes: eax, ecx, edx and the flags.
// Uses: x86, x87.
// Replace with: nothing by hand: it is pow() as the compiler calls it. Write pow(x, y) and a
//   port's compiler does the rest. The game calls it from 0x006b1d00 (three times).
// Layout: calls 9 bytes into pow, past its first two instructions.
// Evidence: the compiler library's own symbol, __CIpow: the code of pow.obj in LIBCMT.LIB is
//   the code here.
extern "C" __declspec(naked)
// FUNCTION: STARFLEETOP 0x00739750
void __cdecl _CIpow()
{
	__asm
	{
		// Copy x and then y to the stack as doubles, x first, and leave y in the register.
		sub esp, 0x10
		fxch st(1)
		fstp qword ptr [esp]
		fst qword ptr [esp + 8]
		// eax = the upper half of y.
		mov eax, dword ptr [esp + 0xc]
		// Enter pow after its own two instructions, which load y: here it is loaded.
		call pow + 9
		add esp, 0x10
		ret
	}
}

extern "C" void _twoToTOS();
extern "C" void _check_range_exit();
extern "C" void _startTwoArgErrorHandling();
int __cdecl fn_00740227(double x, double y, double* result);
extern "C" double _half;			// 0x0088eb90, 0.5
extern char g_0088eb98[];			// "pow"

// X86-ASSEMBLY: a port to any other processor must replace this function.
// Does: Computes x to the power y.
// In: x and y, two doubles, on the stack (the normal C convention).
// Out: st(0) is the result, as C returns a double.
// Changes: eax, ecx, edx and the flags, as any C function may.
// Uses: x86, x87.
// Replace with: pow from the standard C library (<math.h>).
// Evidence: the compiler library's own symbol, _pow: the code of pow.obj in LIBCMT.LIB is the
//   code here.
extern "C" __declspec(naked)
// FUNCTION: STARFLEETOP 0x00739769
double __cdecl pow(double x, double y)
{
	__asm
	{
		// Load y. eax = the exponent bits of y, or its whole upper half if it is an infinity
		// or not a number.
		lea edx, [esp + 0xc]
		call _fload_withFB
		// Keep eax, and the floating-point settings on the stack; load the usual settings for
		// this function.
		mov ecx, eax
		push eax
		fstcw word ptr [esp]
		cmp word ptr [esp], 0x27f
		je masked
		call _load_CW
	masked:
		// Set aside the cases where y, then x, is an infinity, not a number, or (x) zero or
		// nearly so.
		and ecx, 0x7ff00000
		lea edx, [esp + 8]
		cmp ecx, 0x7ff00000
		je yNotFinite
		call _fload_withFB
		je xNotFinite
		test eax, 0x7ff00000
		je xTiny
	ordinary:
		// cl = 0 for a positive x; a negative one needs a whole-number y.
		mov cl, byte ptr [esp + 0xf]
		and cl, 0x80
		jne xNegative
	compute:
		// x to the power y is 2 to the power (y * log2 x). For a negative x and an odd y,
		// change the sign.
		fyl2x
		call _twoToTOS
		cmp cl, 1
		jne leaving
		fchs
	leaving:
		// Done. If the program asked for fast mathematics, leave; otherwise check for a result
		// too large or too small (edx is the number of this function, ecx its name, for an
		// error report).
		cmp dword ptr [__fastflag], 0
		jne _fast_exit
		lea ecx, [g_0088eb98]
		mov edx, 0x1d
		jmp _check_range_exit
	failed:
		// Report the error in eax (1 = outside the domain, 2 = division by zero, 7 = see
		// below) unless fast mathematics is on.
		cmp dword ptr [__fastflag], 0
		jne _fast_exit
		lea ecx, [g_0088eb98]
		mov edx, 0x1d
		call _startTwoArgErrorHandling
		pop edx
		ret
	yNotANumber:
		// y is not a number: the result is x + y, which is not a number either. The error is 1
		// if the "quiet" bit of y is set.
		lea edx, [esp + 8]
		call _fload_withFB
		test byte ptr [esp + 0x16], 8
		jne code1
		inc ecx
		jmp infinite
	code1:
		faddp st(1), st(0)
		mov eax, 1
		jmp failed
	xNotANumber:
		// x is not a number: the same, with the "quiet" bit of x.
		test byte ptr [esp + 0xe], 8
		jne code1
	code7:
		// Otherwise the error is 7.
		faddp st(1), st(0)
		mov eax, 7
		jmp failed
	xNotFinite:
		xor ecx, ecx
		jmp infinite
	yNotFinite:
		// Is y an infinity, or not a number?
		xor ecx, ecx
		and eax, 0xfffff
		or eax, dword ptr [esp + 0x10]
		jne yNotANumber
		lea edx, [esp + 8]
		call _fload_withFB
	infinite:
		// One of the two is not finite. Is x not a number?
		mov eax, dword ptr [esp + 0xc]
		mov edx, eax
		and eax, 0x7ff00000
		and edx, 0xfffff
		cmp eax, 0x7ff00000
		jne noNan
		or edx, dword ptr [esp + 8]
		jne xNotANumber
	noNan:
		// An infinity among them and no "not a number": save the whole state of the floating-
		// point unit, let the C function at 0x00740227 decide by cases, and restore the state.
		test ecx, ecx
		jne code7
		sub esp, 0x74
		mov ecx, esp
		push ecx
		sub esp, 0x10
		fstp qword ptr [esp]
		fstp qword ptr [esp + 8]
		fsave [ecx + 8]
		call fn_00740227
		add esp, 0x10
		pop ecx
		frstor [ecx + 8]
		fld qword ptr [ecx]
		add esp, 0x74
		test eax, eax
		je _fast_exit
		// It found no answer: error 1.
		mov eax, 1
		jmp failed
	xTiny:
		// The exponent of x is zero: x is zero, or so small that the ordinary way still works.
		mov eax, dword ptr [esp + 0xc]
		and eax, 0xfffff
		or eax, dword ptr [esp + 8]
		jne ordinary
		// x is zero. If y is not, the result is zero for a positive y and infinity for a
		// negative one; it is negative if x is minus zero and y is odd.
		fstp st(0)
		mov eax, dword ptr [esp + 0x14]
		test eax, 0x7ff00000
		je zeroPower
		call oddOrEven
		mov ch, byte ptr [esp + 0xf]
		shr ch, 7
		test dword ptr [esp + 0x17], 0x80
		je zero
		fld tbyte ptr [_infinity]
		test cl, ch
		je code2
		fchs
	code2:
		// Zero to a negative power: error 2.
		mov eax, 2
		jmp failed
	zero:
		fldz
		test cl, ch
		je _fast_exit
		fchs
		jmp _fast_exit
	zeroPower:
		// Zero to the power zero is 1. If y is only nearly zero, the result here is zero.
		fstp st(0)
		and eax, 0xfffff
		or eax, dword ptr [esp + 0x10]
		jne zeroResult
		fld1
		jmp _fast_exit
	zeroResult:
		fldz
		jmp _fast_exit
	xNegative:
		// x is negative. If y is a whole number go on with x made positive; otherwise there is
		// no result, error 1.
		fld st(1)
		call oddOrEven
		fchs
		test cl, cl
		jne compute
		fstp st(0)
		fstp st(0)
		fld tbyte ptr [_indefinite]
		mov eax, 1
		jmp failed
	oddOrEven:
		// A small routine of its own: is the number in st(0) whole? cl = 0 no, 1 odd, 2 even.
		// It takes the number off the x87 stack.
		fld st(0)
		frndint
		fcomp st(1)
		mov cl, 0
		fstsw ax
		sahf
		jne fraction
		fmul qword ptr [_half]
		inc cl
		fld st(0)
		frndint
		fcompp
		fstsw ax
		sahf
		jne known
		inc cl
	known:
		ret
	fraction:
		fstp st(0)
		ret
	}
}

extern long g_00c81d4c;
extern int g_00c81d48;
void fn_0073b130(int index);
void fn_0073b191(int index);
extern unsigned long g_00c7ffdc;
unsigned short fn_007399e7(unsigned short wc);

// HYPOTHESIS: the same locale lock as 0x0073825e, with wide-character input.
// FUNCTION: STARFLEETOP 0x0073996d
unsigned short fn_0073996d(unsigned short wc)
{
	if (wc == 0xffff)
		return 0xffff;
	if (!g_00c7ffdc)
	{
		if (wc >= 'A' && wc <= 'Z')
			wc += 'a' - 'A';
		return wc;
	}
	int locked = 0;
	InterlockedIncrement(&g_00c81d4c);
	if (g_00c81d48)
	{
		InterlockedDecrement(&g_00c81d4c);
		fn_0073b130(19);
		locked = 1;
	}
	wc = fn_007399e7(wc);
	if (locked)
		fn_0073b191(19);
	else
		InterlockedDecrement(&g_00c81d4c);
	return wc;
}

int fn_007405f5(unsigned short wc, int mask);
int fn_007403bc(unsigned long locale, unsigned long flags, const unsigned short* src,
	int length, unsigned short* dest, int capacity, int page);

// HYPOTHESIS: unlocked lowercase conversion. A failed locale mapping leaves wc unchanged.
// FUNCTION: STARFLEETOP 0x007399e7
unsigned short fn_007399e7(unsigned short wc)
{
	if (wc == 0xffff)
		return wc;
	if (!g_00c7ffdc)
	{
		if (wc >= 'A' && wc <= 'Z')
			wc += 'a' - 'A';
		return wc;
	}
	if (wc < 256 && !fn_007405f5(wc, 1))
		return wc;
	unsigned short result[1];
	if (!fn_007403bc(g_00c7ffdc, 0x100, &wc, 1, result, 1, 0))
		result[0] = wc;
	return result[0];
}

extern "C" void _ctrandisp2();
extern "C" void _cintrindisp2();		// 0x00740700
extern "C" char _OP_ATAN2jmptab[];		// 0x0088f570

// X86-ASSEMBLY: a port to any other processor must replace this function.
// Does: Computes the angle, in radians, of the point (x, y) seen from the origin. The work is
//   done by _ctrandisp2, which looks up the kind of the argument (ordinary, zero, infinity,
//   not a number) in a table and goes to the routine the table names for it.
// In: y and x, two doubles, on the stack (the normal C convention).
// Out: st(0) is the result, as C returns a double.
// Changes: eax, ecx, edx and the flags, as any C function may.
// Uses: x86.
// Replace with: atan2 from the standard C library (<math.h>).
// Layout: ends with a jump to _ctrandisp2.
// Evidence: the compiler library's own symbol, _atan2: the code of 87ctriga.obj in LIBCMT.LIB
//   is the code here.
// Note: The table at the address loaded here holds the name "atan2", which tells this code
//   from the identical code of exp.
extern "C" __declspec(naked)
// FUNCTION: STARFLEETOP 0x00739a60
double __cdecl atan2(double y, double x)
{
	__asm
	{
		// edx = the table of this function; the shared code does the rest and returns to the
		// caller.
		mov edx, offset _OP_ATAN2jmptab
		jmp _ctrandisp2
	}
}

// X86-ASSEMBLY: a port to any other processor must replace this function.
// Does: Computes the angle, in radians, of the point (x, y) seen from the origin, for a
//   number or numbers the caller already holds in floating-point registers.
// In: the arguments in st(0) and, for two, st(1), the second argument on top. Not the normal
//   convention: nothing is on the machine stack.
// Out: st(0) is the result.
// Changes: eax, ecx, edx, the flags and the x87 stack slots of the arguments.
// Uses: x86.
// Replace with: nothing. Only the compiler calls it, for atan2() under some optimisation
//   settings, and nothing in this game does. A port's compiler has its own.
// Layout: ends with a jump to _cintrindisp2.
// Evidence: the compiler library's own symbol, __CIatan2: the code of 87ctriga.obj in
//   LIBCMT.LIB is the code here.
extern "C" __declspec(naked)
// FUNCTION: STARFLEETOP 0x00739a6a
void __cdecl _CIatan2()
{
	__asm
	{
		// As above, for numbers already in floating-point registers.
		mov edx, offset _OP_ATAN2jmptab
		jmp _cintrindisp2
	}
}

#include <stdio.h>

void fn_0073a9ef(void* stream);
void fn_0073aa41(void* stream);
size_t fn_00739aa3(void* buffer, size_t size, size_t count, FILE* stream);

// FUNCTION: STARFLEETOP 0x00739a74
extern "C" size_t __cdecl fread(void* buffer, size_t size, size_t count, FILE* stream)
{
	fn_0073a9ef(stream);
	size_t n = fn_00739aa3(buffer, size, count, stream);
	fn_0073aa41(stream);
	return n;
}

int fn_0074096a(int fd, void* dest, unsigned int size);
int fn_0073c52d(FILE* stream);

// HYPOTHESIS: this is the unlocked helper called by fread. Read whole
// buffers directly and fall back to the byte refill for a short tail.
// FUNCTION: STARFLEETOP 0x00739aa3
size_t fn_00739aa3(void* buffer, size_t size, size_t count, FILE* stream)
{
	char* dest = (char*)buffer;
	size_t total = size * count;
	size_t remaining = total;
	if (!remaining)
		return 0;
	size_t block = (stream->_flag & 0x10c) ? stream->_bufsiz : 4096;
	while (remaining)
	{
		if ((stream->_flag & 0x10c) && stream->_cnt)
		{
			size_t n = remaining < (size_t)stream->_cnt ? remaining : stream->_cnt;
			memcpy(dest, stream->_ptr, n);
			remaining -= n;
			stream->_cnt -= n;
			stream->_ptr += n;
			dest += n;
		}
		else if (remaining >= block)
		{
			size_t n = block ? remaining - remaining % block : remaining;
			int read = fn_0074096a(stream->_file, dest, n);
			if (!read)
			{
				stream->_flag |= 0x10;
				return (total - remaining) / size;
			}
			if (read == -1)
			{
				stream->_flag |= 0x20;
				return (total - remaining) / size;
			}
			remaining -= read;
			dest += read;
		}
		else
		{
			int ch = fn_0073c52d(stream);
			if (ch == EOF)
				return (total - remaining) / size;
			*dest++ = (char)ch;
			--remaining;
			block = stream->_bufsiz;
		}
	}
	return count;
}

long fn_00739bad(FILE* stream);

// FUNCTION: STARFLEETOP 0x00739b8b
extern "C" long __cdecl ftell(FILE* stream)
{
	fn_0073a9ef(stream);
	long offset = fn_00739bad(stream);
	fn_0073aa41(stream);
	return offset;
}

#include <errno.h>

extern unsigned char* g_00c81a20[];
long fn_0073c7c1(int fd, long offset, int origin);

// HYPOTHESIS: 0x00739b8b reports a byte offset in the file. Count the
// removed carriage returns on text streams, including a partial last block.
// FUNCTION: STARFLEETOP 0x00739bad
long fn_00739bad(FILE* stream)
{
	int fd = stream->_file;
	if (stream->_cnt < 0)
		stream->_cnt = 0;
	long pos = fn_0073c7c1(fd, 0, SEEK_CUR);
	if (pos < 0)
		return -1;
	if (!(stream->_flag & 0x108))
		return pos - stream->_cnt;
	long offset = stream->_ptr - stream->_base;
	if (stream->_flag & 3)
	{
		if (g_00c81a20[fd >> 5][(fd & 31) * 36 + 4] & 0x80)
			for (char* p = stream->_base; p < stream->_ptr; ++p)
				if (*p == '\n')
					++offset;
	}
	else if (!(stream->_flag & 0x80))
	{
		errno = EINVAL;
		return -1;
	}
	if (!pos)
		return offset;
	if (stream->_flag & 1)
	{
		if (!stream->_cnt)
			offset = 0;
		else
		{
			unsigned int buffered = stream->_ptr - stream->_base + stream->_cnt;
			if (g_00c81a20[fd >> 5][(fd & 31) * 36 + 4] & 0x80)
			{
				if (fn_0073c7c1(fd, 0, SEEK_END) == pos)
				{
					char* end = stream->_base + buffered;
					for (char* p = stream->_base; p < end; ++p)
						if (*p == '\n')
							++buffered;
					if (stream->_flag & 0x2000)
						++buffered;
				}
				else
				{
					fn_0073c7c1(fd, pos, SEEK_SET);
					if (buffered <= 512 && (stream->_flag & 8) && !(stream->_flag & 0x400))
						buffered = 512;
					else
						buffered = stream->_bufsiz;
					if (g_00c81a20[fd >> 5][(fd & 31) * 36 + 4] & 4)
						++buffered;
				}
			}
			pos -= buffered;
		}
	}
	return pos + offset;
}

// X86-ASSEMBLY: a port to any other processor must replace this function.
// Does: Divides one 64-bit whole number by another, both with a sign, and cuts off the
//   fraction.
// In: a, then b, each a 64-bit number in two halves on the stack, the lower half first. The
//   function takes them off the stack itself, unlike a normal C function.
// Out: edx:eax is the quotient (eax the lower half).
// Changes: ecx and the flags.
// Uses: x86.
// Replace with: nothing by hand: the C++ code says a / b. The compiler calls this function
//   because this processor's registers hold 32 bits; a port's compiler does it in its own
//   way.
// Evidence: the compiler library's own symbol, __alldiv: the code of lldiv.obj in LIBCMT.LIB
//   is the code here.
extern "C" __declspec(naked)
// FUNCTION: STARFLEETOP 0x00739d10
void _alldiv()
{
	__asm
	{
		push edi
		push esi
		push ebx
		// edi counts the negative numbers. Make a positive. Its halves are at 0x10 and 0x14
		// above the stack pointer, those of b at 0x18 and 0x1c.
		xor edi, edi
		mov eax, dword ptr [esp + 0x14]
		or eax, eax
		jge aDone
		inc edi
		mov edx, dword ptr [esp + 0x10]
		neg eax
		neg edx
		sbb eax, 0
		mov dword ptr [esp + 0x14], eax
		mov dword ptr [esp + 0x10], edx
	aDone:
		// The same for b.
		mov eax, dword ptr [esp + 0x1c]
		or eax, eax
		jge bDone
		inc edi
		mov edx, dword ptr [esp + 0x18]
		neg eax
		neg edx
		sbb eax, 0
		mov dword ptr [esp + 0x1c], eax
		mov dword ptr [esp + 0x18], edx
	bDone:
		// Does b fit 32 bits? Then divide in two steps, the upper half first.
		or eax, eax
		jne large
		mov ecx, dword ptr [esp + 0x18]
		mov eax, dword ptr [esp + 0x14]
		xor edx, edx
		div ecx
		mov ebx, eax
		mov eax, dword ptr [esp + 0x10]
		div ecx
		mov edx, ebx
		jmp setSign
	large:
		// b has more than 32 bits. Halve both numbers until it has not, and divide: that gives
		// the answer or one too many.
		mov ebx, eax
		mov ecx, dword ptr [esp + 0x18]
		mov edx, dword ptr [esp + 0x14]
		mov eax, dword ptr [esp + 0x10]
	halve:
		shr ebx, 1
		rcr ecx, 1
		shr edx, 1
		rcr eax, 1
		or ebx, ebx
		jne halve
		div ecx
		mov esi, eax
		// Multiply back and compare with a; if it is larger, take one less.
		mul dword ptr [esp + 0x1c]
		mov ecx, eax
		mov eax, dword ptr [esp + 0x18]
		mul esi
		add edx, ecx
		jb oneLess
		cmp edx, dword ptr [esp + 0x14]
		ja oneLess
		jb quotient
		cmp eax, dword ptr [esp + 0x10]
		jbe quotient
	oneLess:
		dec esi
	quotient:
		xor edx, edx
		mov eax, esi
	setSign:
		// Exactly one of the two was negative: change the sign.
		dec edi
		jne done
		neg edx
		neg eax
		sbb edx, 0
	done:
		pop ebx
		pop esi
		pop edi
		ret 0x10
	}
}

extern long g_0088f5e4;
extern int g_0088f5e8;
extern long g_0088f5ec;
void fn_00740d64();
struct tm* fn_0073ad48(const time_t* value);
int fn_00741019(struct tm* value);

// HYPOTHESIS: work in seconds except near the ends of the time_t range.
// The boundary case adjusts fields after conversion to avoid overflow.
// FUNCTION: STARFLEETOP 0x00739dba
extern "C" struct tm* __cdecl localtime(const time_t* clock)
{
	if (*clock < 0)
		return 0;
	fn_00740d64();
	time_t adjusted;
	struct tm* value;
	if (*clock > 3 * 86400 && *clock < 0x7fffffff - 3 * 86400)
	{
		adjusted = *clock - g_0088f5e4;
		value = fn_0073ad48(&adjusted);
		if (g_0088f5e8 && fn_00741019(value))
		{
			adjusted -= g_0088f5ec;
			value = fn_0073ad48(&adjusted);
			value->tm_isdst = 1;
		}
		return value;
	}
	value = fn_0073ad48(clock);
	if (fn_00741019(value))
		adjusted = value->tm_sec - g_0088f5ec;
	else
		adjusted = value->tm_sec;
	adjusted -= g_0088f5e4;
	value->tm_sec = adjusted % 60;
	if (value->tm_sec < 0)
	{
		value->tm_sec += 60;
		adjusted -= 60;
	}
	adjusted = adjusted / 60 + value->tm_min;
	value->tm_min = adjusted % 60;
	if (value->tm_min < 0)
	{
		value->tm_min += 60;
		adjusted -= 60;
	}
	adjusted = adjusted / 60 + value->tm_hour;
	value->tm_hour = adjusted % 24;
	if (value->tm_hour < 0)
	{
		value->tm_hour += 24;
		adjusted -= 24;
	}
	adjusted /= 24;
	if (adjusted > 0)
	{
		value->tm_wday = (value->tm_wday + adjusted) % 7;
		value->tm_mday += adjusted;
		value->tm_yday += adjusted;
	}
	else if (adjusted < 0)
	{
		value->tm_wday = (value->tm_wday + adjusted + 7) % 7;
		value->tm_mday += adjusted;
		if (value->tm_mday <= 0)
		{
			value->tm_mday += 31;
			--value->tm_year;
			value->tm_yday = 364;
			value->tm_mon = 11;
		}
		else
			value->tm_yday += adjusted;
	}
	return value;
}

extern "C" void _ctrandisp1();			// 0x007408fb
extern "C" void _cintrindisp1();		// 0x0074073e
extern "C" char _OP_EXPjmptab[];		// 0x0088f54a

// X86-ASSEMBLY: a port to any other processor must replace this function.
// Does: Computes the number e to the power x. The work is done by _ctrandisp1, which looks up
//   the kind of the argument (ordinary, zero, infinity, not a number) in a table and goes to
//   the routine the table names for it.
// In: x, a double, on the stack (the normal C convention).
// Out: st(0) is the result, as C returns a double.
// Changes: eax, ecx, edx and the flags, as any C function may.
// Uses: x86.
// Replace with: exp from the standard C library (<math.h>).
// Layout: ends with a jump to _ctrandisp1.
// Evidence: the compiler library's own symbol, _exp: the code of 87ctran.obj in LIBCMT.LIB is
//   the code here.
// Note: The table at the address loaded here holds the name "exp", which tells this code from
//   the identical code of atan2.
extern "C" __declspec(naked)
// FUNCTION: STARFLEETOP 0x00739f20
double __cdecl exp(double x)
{
	__asm
	{
		// edx = the table of this function; the shared code does the rest and returns to the
		// caller.
		mov edx, offset _OP_EXPjmptab
		jmp _ctrandisp1
	}
}

// X86-ASSEMBLY: a port to any other processor must replace this function.
// Does: Computes the number e to the power x, for a number or numbers the caller already
//   holds in floating-point registers.
// In: the arguments in st(0) and, for two, st(1), the second argument on top. Not the normal
//   convention: nothing is on the machine stack.
// Out: st(0) is the result.
// Changes: eax, ecx, edx, the flags and the x87 stack slots of the arguments.
// Uses: x86.
// Replace with: nothing. Only the compiler calls it, for exp() under some optimisation
//   settings, and nothing in this game does. A port's compiler has its own.
// Layout: ends with a jump to _cintrindisp1.
// Evidence: the compiler library's own symbol, __CIexp: the code of 87ctran.obj in LIBCMT.LIB
//   is the code here.
extern "C" __declspec(naked)
// FUNCTION: STARFLEETOP 0x00739f2a
void __cdecl _CIexp()
{
	__asm
	{
		// As above, for numbers already in floating-point registers.
		mov edx, offset _OP_EXPjmptab
		jmp _cintrindisp1
	}
}

char* fn_00741326(const struct tm*);

// FUNCTION: STARFLEETOP 0x00739f34
extern "C" char* __cdecl ctime(const time_t* clock)
{
	struct tm* local = localtime(clock);
	return local ? fn_00741326(local) : 0;
}

#include <sys/timeb.h>

extern unsigned long g_00c7fec8;
extern int g_0088eba0;

// HYPOTHESIS: the daylight check is cached by minute. Convert 100 ns
// intervals since 1601 to seconds since 1970 and a millisecond remainder.
// FUNCTION: STARFLEETOP 0x00739f4d
extern "C" void __cdecl _ftime(struct _timeb* out)
{
	FILETIME now;
	TIME_ZONE_INFORMATION zone;
	fn_00740d64();
	out->timezone = (short)(g_0088f5e4 / 60);
	GetSystemTimeAsFileTime(&now);
	unsigned __int64& ticks = *(unsigned __int64*)&now;
	unsigned long minute = (unsigned long)(ticks / 600000000);
	if (minute != g_00c7fec8)
	{
		DWORD state = GetTimeZoneInformation(&zone);
		if (state != TIME_ZONE_ID_INVALID)
		{
			if (state == TIME_ZONE_ID_DAYLIGHT && zone.DaylightDate.wMonth && zone.DaylightBias)
				g_0088eba0 = 1;
			else
				g_0088eba0 = 0;
		}
		else
			g_0088eba0 = -1;
		g_00c7fec8 = minute;
	}
	out->dstflag = (short)g_0088eba0;
	out->millitm = (unsigned short)((ticks / 10000) % 1000);
	out->time = (long)((ticks - 116444736000000000ui64) / 10000000);
}
