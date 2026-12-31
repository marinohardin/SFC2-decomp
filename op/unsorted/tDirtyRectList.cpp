// Unit:      unsorted/tDirtyRectList.cpp
// Functions: 0x006940a0 to 0x006940c0, 2 in op/UNITS.tsv
// Evidence:  class (functions of this class outside every evidenced unit; original file unknown)
// Profile:   sdk-release (harness/units.json)

#include "unsorted/tDirtyRectList.h"

// HYPOTHESIS: the original's deleting destructor (0x006940c0) expands this body and the rebuilt
// one calls it, so the original declares it inline somewhere that also emits it out of line.
// FUNCTION: STARFLEETOP 0x006940c0
// FUNCTION: STARFLEETOP 0x006940a0
tDirtyRectList::~tDirtyRectList()
{
	field_04.mSet( 0, 0, 0, 0 );
	field_0c = 0;
}

// HYPOTHESIS: a global with an empty destructor and no constructor; the original code shows
// only its exit registration, so neither its class nor its name is known.
struct g_00694120_Type
{
	~g_00694120_Type() {}
};

// FUNCTION: STARFLEETOP 0x00694120 _$E3
g_00694120_Type g_00694120;
