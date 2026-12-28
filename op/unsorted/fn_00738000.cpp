// Unit:      unsorted/fn_00738000.cpp
// Functions: 0x00738040 to 0x00738dcf, 38 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   sdk-release (harness/units.json)

#include <stdio.h>

void fn_0073a9ef(void* stream);
void fn_0073aa41(void* stream);
#include <stdarg.h>

int fn_0073e253(FILE* stream);
void fn_0073e2e0(int temporary, FILE* stream);
int fn_0073d60c(FILE* stream, const char* format, va_list args);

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
