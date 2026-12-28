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
