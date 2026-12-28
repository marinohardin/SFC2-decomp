// Unit:      unsorted/fn_00739000.cpp
// Functions: 0x0073908a to 0x00739f4d, 40 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   sdk-release (harness/units.json)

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
