// Unit:      unsorted/tMetaMapDesc_00538C59.cpp
// Functions: 0x00538c59 to 0x00538cc5, 6 in op/UNITS.tsv
// Evidence:  marker (functions with no unit or class evidence from an object start the exe shows; original file unknown)
// Profile:   game-release (harness/units.json)

#include "Common/Database/DatabaseObject.h"
#include "Common/DataStore/DataStoreOutput.h"
#include "Common/DataStore/DataStoreInput.h"
#include "unsorted/tMetaMapDesc.h"

extern "C" int atexit(void (*func)(void));

void fn_004bd431();

// HYPOTHESIS: the atexit registration of a global whose empty destructor is folded to 0x004bd431;
// the global itself is not identified.
// FUNCTION: STARFLEETOP 0x00538c43
void fn_00538c43()
{
	atexit( fn_004bd431 );
}

// HYPOTHESIS: the allocator of tMetaMapDesc at 0x00c3845c; its name is not known.
// FUNCTION: STARFLEETOP 0x00538c6f
// FUNCTION: STARFLEETOP 0x00538c63
// FUNCTION: STARFLEETOP 0x00538c59
tClassAllocator<tMetaMapDesc> g_00c3845c;

// FUNCTION: STARFLEETOP 0x00538c7e
tMetaMapDesc::tMetaMapDesc()
	: m_48( 0 ),
	  m_4c( 0 ),
	  m_50( false )
{
	// HYPOTHESIS: version 1, as the three-argument constructor (0x00538cca) sets it.
	fObjectVersion = 1;
}

// FUNCTION: STARFLEETOP 0x00538ca9 ??_GtMetaMapDesc@@UAEPAXI@Z
