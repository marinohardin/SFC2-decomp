// Unit:      unsorted/fn_00598E77.cpp
// Functions: 0x00598e77 to 0x00598f0a, 5 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)

#include "Common/Object.h"
#include "Common/Thread/Optex.h"

inline tOptex::tGuard::~tGuard()
{
	if( fNeedToLeave )
	{
		fOptex->Leave();
	}
}

#include "unsorted/fn_00598e8d_owner.h"
// The class is in the header above; empty lines keep the line numbers.









// FUNCTION: STARFLEETOP 0x00598e8d
int *fn_00598e8d_owner::fn_00598e8d()
{
	tOptex::tGuard guard( &m_8 );

	return &m_1c;
}

// FUNCTION: STARFLEETOP 0x00598eaa
void fn_00598e8d_owner::fn_00598eaa( void* )
{
	tOptex::tGuard guard( &m_8 );
	// HYPOTHESIS: the class is a tObject; its base is not recovered.
	tIntegrityCheck( (const tObject*)this );
	guard.Leave();
}
