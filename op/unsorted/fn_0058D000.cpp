// Unit:      unsorted/fn_0058D000.cpp
// Functions: 0x0058d097 to 0x0058d68d, 13 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)

#include <new>

#include "unsorted/tFighterSpecEntry.h"
#include "unsorted/tSpecEntry.h"

extern "C" int atexit(void (*func)(void));

// HYPOTHESIS: the library allocator's construct() instantiation for tSpecEntry.
// FUNCTION: STARFLEETOP 0x0058d097
void fn_0058d097(tSpecEntry* _P, const tSpecEntry& _V)
{
	new ((void*)_P) tSpecEntry(_V);
}

// HYPOTHESIS: the same instantiation for tFighterSpecEntry, whose copy constructor it calls. The
// symbol table's name for the address carries the placeholder element class of
// unsorted/fn_0058C000.cpp.
// FUNCTION: STARFLEETOP 0x0058d0c4
void fn_0058d0c4(tFighterSpecEntry* _P, const tFighterSpecEntry& _V)
{
	new ((void*)_P) tFighterSpecEntry(_V);
}

// MATCH-ONLY: never called; makes VC6 emit the implicit assignment 0x0058d0f1 out of line.
void fn_0058d0f1_use(tFighterSpecEntry* to, const tFighterSpecEntry& from)
{
	*to = from;
}

// FUNCTION: STARFLEETOP 0x0058d0f1 ??4tFighterSpecEntry@@QAEAAV0@ABV0@@Z

// HYPOTHESIS: the atexit registration of a global; the destructor wrapper at 0x004bd431 is not defined in a unit yet.
void fn_004bd431();

// FUNCTION: STARFLEETOP 0x0058d3ee
void fn_0058d3ee()
{
	atexit(fn_004bd431);
}

// HYPOTHESIS: the atexit registration of a global; the destructor wrapper at 0x004bd431 is not defined in a unit yet.
void fn_004bd431();

// FUNCTION: STARFLEETOP 0x0058d3fa
void fn_0058d3fa()
{
	atexit(fn_004bd431);
}

// HYPOTHESIS: the atexit registration of a global; the destructor wrapper at 0x004bd431 is not defined in a unit yet.
void fn_004bd431();

// FUNCTION: STARFLEETOP 0x0058d406
void fn_0058d406()
{
	atexit(fn_004bd431);
}

// HYPOTHESIS: the atexit registration of a global; the destructor wrapper at 0x004bd431 is not defined in a unit yet.
void fn_004bd431();

// FUNCTION: STARFLEETOP 0x0058d412
void fn_0058d412()
{
	atexit(fn_004bd431);
}
