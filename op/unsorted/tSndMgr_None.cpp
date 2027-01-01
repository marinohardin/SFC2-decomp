// Unit:      unsorted/tSndMgr_None.cpp
// Functions: 0x0048402c to 0x00484057, 4 in op/UNITS.tsv
// Evidence:  class (functions of this class outside every evidenced unit; original file unknown)
// Profile:   game-release (harness/units.json)

#include "unsorted/tSndMgr_None.h"

// The dynamic initializer; the constructor it jumps to follows it, at 0x00484036.
// FUNCTION: STARFLEETOP 0x0048409c
// FUNCTION: STARFLEETOP 0x00484090
// FUNCTION: STARFLEETOP 0x0048402c
tSndMgr_None g_00915608;

// FUNCTION: STARFLEETOP 0x00484036
tSndMgr_None::tSndMgr_None()
{
	field_4 = 100;
	field_8 = 100;
	field_c = 100;
}

// FUNCTION: STARFLEETOP 0x0048404b
long tSndMgr_None::vfunction7( long param_1, long param_2 )
{
	return 1;
}

// FUNCTION: STARFLEETOP 0x00484051
long tSndMgr_None::vfunction13( long param_1 )
{
	return 1;
}

// The destructor adds nothing: it stores only tSndMgr_Base's vftable, whose empty destructor it
// expands. The deleting destructor calls it (0x0050ed4b).
// MATCH-ONLY: the empty definition only carries the claims; the original may have left the
// destructor implicit.
// FUNCTION: STARFLEETOP 0x00484057
// FUNCTION: STARFLEETOP 0x0050ed4b
tSndMgr_None::~tSndMgr_None()
{
}
