// Unit:      unsorted/fn_007368B5.cpp
// Functions: 0x007368b5 to 0x00736fd6, 22 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   sdk-release (harness/units.json)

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
