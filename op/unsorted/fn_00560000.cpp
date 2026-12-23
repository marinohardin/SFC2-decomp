// Unit:      unsorted/fn_00560000.cpp
// Functions: 0x00560116 to 0x005602ac, 5 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)

#include "Common/Callback.h"

namespace nDataStore
{
	class tBuffer;
}

// The SDK's template body, which Common/Callback.h leaves to the units that instantiate it.
template< typename tnResult >
tCallback<tnResult>::~tCallback()
{}

// The deleting destructor of tCallback<const nDataStore::tBuffer*>.
// ~tCallback is expanded in it, so no source line leads to it.
// FUNCTION: STARFLEETOP 0x005602ac ??_G?$tCallback@PBVtBuffer@nDataStore@@@@UAEPAXI@Z

// MATCH-ONLY: serves the function above, which VC6 emits with the class's vftable.
template class tCallback< const nDataStore::tBuffer* >;
