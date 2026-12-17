// Unit:      unsorted/fn_00672000.cpp
// Functions: 0x00672130 to 0x006729c0, 21 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   sdk-release (harness/units.json)

#include <windows.h>
#include <mmsystem.h>

#include "unsorted/tScrollBar.h"	// fn_00672870

extern "C" int atexit(void (*func)(void));

extern unsigned long g_00c68b9c;
extern unsigned long g_00c68ba0;
extern unsigned long g_00c68ba4;

// HYPOTHESIS: the _Min of a tree: a node starts with its left pointer and has its nil flag at
// +0x11; the node's value type is not known.
// FUNCTION: STARFLEETOP 0x00672510
char **fn_00672510(char **node)
{
	while (!(*node)[0x11])
		node = (char **)*node;
	return node;
}

// HYPOTHESIS: notes the time and the value given; the type of the value is not known.
// FUNCTION: STARFLEETOP 0x006728a0
void fn_006728a0(unsigned long value)
{
	g_00c68ba0 = timeGetTime();
	g_00c68b9c = value;
}

// FUNCTION: STARFLEETOP 0x006728c0
void fn_006728c0()
{
	g_00c68ba4 = fn_00672870();
}

// FUNCTION: STARFLEETOP 0x006728d0
void fn_006728d0()
{
	if (g_00c68ba4)
	{
		fn_006728a0(g_00c68ba4);
		g_00c68ba4 = 0;
	}
}

// HYPOTHESIS: only the default constructor and the destructor the global's startup code uses
// are declared; the layout is not known.
class tTigerQ3BltPart
{
public:
	tTigerQ3BltPart();
	~tTigerQ3BltPart();
};

// HYPOTHESIS: only the default constructor and the destructor the global's startup code uses
// are declared; the layout is not known.
class tQBoxRectListEx
{
public:
	tQBoxRectListEx();
	~tQBoxRectListEx();
};

// HYPOTHESIS: only the default constructor and the destructor the global's startup code uses
// are declared; the layout is not known.
class tSysMemSurf
{
public:
	tSysMemSurf();
	~tSysMemSurf();
};

// FUNCTION: STARFLEETOP 0x00672930
tTigerQ3BltPart g_00c68c68;

// HYPOTHESIS: the atexit registration of a global; the destructor wrapper at 0x00672950 is not defined in a unit yet.
void fn_00672950();

// FUNCTION: STARFLEETOP 0x00672940
void fn_00672940()
{
	atexit(fn_00672950);
}

// FUNCTION: STARFLEETOP 0x00672970
tQBoxRectListEx g_00c68c10;

// HYPOTHESIS: the atexit registration of a global; the destructor wrapper at 0x00672990 is not defined in a unit yet.
void fn_00672990();

// FUNCTION: STARFLEETOP 0x00672980
void fn_00672980()
{
	atexit(fn_00672990);
}

// FUNCTION: STARFLEETOP 0x006729b0
tSysMemSurf g_00c68ba8;

// HYPOTHESIS: the atexit registration of a global; the destructor wrapper at 0x006729d0 is not defined in a unit yet.
void fn_006729d0();

// FUNCTION: STARFLEETOP 0x006729c0
void fn_006729c0()
{
	atexit(fn_006729d0);
}
