// Unit:      unsorted/fn_0058B394.cpp
// Functions: 0x0058b394 to 0x0058b75f, 8 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)

#include <vector>
#include "Common/DataStore/Streamable.h"
#include "unsorted/tSpecEntry.h"
#include "unsorted/tFighterSpecEntry.h"
#include "unsorted/tMetaSpecLoader.h"

// The two vector destructors are claimed in unsorted/fn_00588205.cpp.
template<> std::vector< tSpecEntry >::~vector();
template<> std::vector< tFighterSpecEntry >::~vector();

#include "unsorted/fn_0058b434_owner.h"
// The member's class and the owner's, below, are in that header; the blank lines keep the line
// numbers.








#include "unsorted/tCurrentTime.h"

#include "unsorted/fn_0058b4b8_owner.h"
// The class is in the header above; empty lines keep the line numbers.





















// FUNCTION: STARFLEETOP 0x0058b434
fn_0058b434_owner::~fn_0058b434_owner()
{
}

// HYPOTHESIS: the setter of the same position; the table names no class for it.
// FUNCTION: STARFLEETOP 0x0058b484
void fn_0058b4b8_owner::fn_0058b484( tCurrentTime value )
{
	m_20 = value;
}

// FUNCTION: STARFLEETOP 0x0058b4b8
tCurrentTime fn_0058b4b8_owner::fn_0058b4b8()
{
	return m_20;
}
