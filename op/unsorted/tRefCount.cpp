// Unit:      unsorted/tRefCount.cpp
// Functions: 0x00702d50 to 0x00702d90, 4 in op/UNITS.tsv
// Evidence:  class (functions of this class outside every evidenced unit; original file unknown)
// Profile:   sdk-release (harness/units.json)

#include "Common/SmartPtr.h"
#include <windows.h>

// FUNCTION: STARFLEETOP 0x00702d50
tRefCount::tRefCount()
	: fRefCount( 0 )
{
}

// The deleting destructor's call to 0x00702d80 does not verify: the library matches also name that
// address as another class's destructor.
// FUNCTION: STARFLEETOP 0x00702d60
// FUNCTION: STARFLEETOP 0x00702d80
tRefCount::~tRefCount()
{
}

// FUNCTION: STARFLEETOP 0x00702d90
void tRefCount::AddRef() const
{
	InterlockedIncrement( &fRefCount );
}
