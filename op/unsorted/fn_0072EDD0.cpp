// Unit:      unsorted/fn_0072EDD0.cpp
// Functions: 0x0072edd0 to 0x0072efa0, 11 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   sdk-release (harness/units.json)

// The classes are in headers of their own; empty lines keep the line numbers.
#include "unsorted/fn_0072edd0_owner.h"
#include "unsorted/fn_0072ede0_owner.h"







// FUNCTION: STARFLEETOP 0x0072edd0
int * fn_0072edd0_owner::fn_0072edd0()
{
	return &m_3c;
}











// FUNCTION: STARFLEETOP 0x0072ede0
int * fn_0072ede0_owner::fn_0072ede0()
{
	return &m_84;
}

#include <stdlib.h>

extern unsigned long g_0088e2b8;
extern char *g_00c7fe34;
char *__stdcall fn_0072fff0(char *pool, unsigned long size, unsigned long flags);
int fn_00731340(unsigned int size, int mode);

int __stdcall fn_00730740(char *block);

// FUNCTION: STARFLEETOP 0x0072eec0
void __cdecl operator delete(void *p)
{
	if (p)
		fn_00730740((char *)p);
}

// FUNCTION: STARFLEETOP 0x0072eed0
extern "C" void *__cdecl malloc(size_t size)
{
	int clear = 0;
	if (g_0088e2b8 & 8)
		clear = 1;
	if (!size)
		size = 4;
	else
		size = (size + 3) & ~3U;
	void *block;
	while (!(block = fn_0072fff0(g_00c7fe34, size, clear)) && fn_00731340(size, 1))
		;
	return block;
}

// FUNCTION: STARFLEETOP 0x0072ef40
extern "C" void *__cdecl calloc(size_t count, size_t elementSize)
{
	size_t size = count * elementSize;
	if (!size)
		size = 4;
	else
		size = (size + 3) & ~3U;
	void *block;
	while (!(block = fn_0072fff0(g_00c7fe34, size, 1)) && fn_00731340(size, 1))
		;
	return block;
}
