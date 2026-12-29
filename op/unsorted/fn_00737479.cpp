// Unit:      unsorted/fn_00737479.cpp
// Functions: 0x00737479 to 0x007379ce, 14 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)

// HYPOTHESIS: the fourth argument selects the unsigned conversion.
unsigned long fn_007374ca(const char* text, char** end, int base, int flags);

// FUNCTION: STARFLEETOP 0x007374b3
extern "C" long __cdecl strtol(const char* text, char** end, int base)
{
	return (long)fn_007374ca(text, end, base, 0);
}

#include <errno.h>
#include <limits.h>

extern int g_0088eddc;
extern const unsigned short* g_0088ebd0;
int fn_0073a6d1(int value, int mask);
extern "C" int __cdecl toupper(int value);

// HYPOTHESIS: 0x007374b3 requests signed bounds and 0x007376cf passes
// bit 0 for unsigned bounds. Keep scanning after an overflow.
// FUNCTION: STARFLEETOP 0x007374ca
unsigned long fn_007374ca(const char* text, char** end, int base, int flags)
{
	unsigned long result = 0;
	const char* p = text;
	char ch = *p++;
	while (g_0088eddc > 1 ? fn_0073a6d1((unsigned char)ch, 8) : g_0088ebd0[(unsigned char)ch] & 8)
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
		if (g_0088eddc > 1 ? fn_0073a6d1((unsigned char)ch, 4) : g_0088ebd0[(unsigned char)ch] & 4)
			digit = ch - '0';
		else if (g_0088eddc > 1 ? fn_0073a6d1((unsigned char)ch, 0x103) : g_0088ebd0[(unsigned char)ch] & 0x103)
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
	while (g_0088eddc > 1 ? fn_0073a6d1((unsigned char)*text, 8)
		: g_0088ebd0[(unsigned char)*text] & 8)
		++text;
	return fn_0073de16(&result, text, strlen(text), 0, 0)->field_10;
}
