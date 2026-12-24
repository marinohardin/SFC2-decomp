// Unit:      unsorted/fn_005ED000.cpp
// Functions: 0x005ed3af to 0x005ed7ac, 13 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)

#include "unsorted/tMetaClientMissionPanelCreator.h"
#include "unsorted/fn_00727690_objm30.h"
#include "unsorted/fn_005ed4c3_owner.h"
// The class is in unsorted/fn_005ed4c3_owner.h; empty lines keep the line numbers.

// HYPOTHESIS: this, 0x005ed4d9 and 0x005ed6d1 are tMetaClientMissionPanel's, from the offsets they
// use (+0xb8, +0xd8, +0x154, +0x158, +0x1a4).
// FUNCTION: STARFLEETOP 0x005ed469
void tMetaClientMissionPanel::fn_005ed469( nSwitch::tAddress address, int32u param_2 )
{
	// MATCH-ONLY: 0x00716ff0, the address's assignment as far as known, under the one declaration
	// it has.
	reinterpret_cast<fn_00727690_objm30*>( &field_158 )->fn_00716ff0( reinterpret_cast<int>( &address ) );
	field_1a0 = param_2;
}








// FUNCTION: STARFLEETOP 0x005ed4c3
char fn_005ed4c3_owner::fn_005ed4c3()
{
	return m_154;
}

// HYPOTHESIS: the owner and the callees are unknown; the shape is the only evidence.
class fn_005ed4ca_owner
{
public:
	char fn_005ed4ca();

	char	pad00[0x1a4];
	char	m_1a4;
};

// FUNCTION: STARFLEETOP 0x005ed4ca
char fn_005ed4ca_owner::fn_005ed4ca()
{
	return m_1a4;
}

// The class is in unsorted/fn_005ed4d1_owner.h; empty lines keep the line numbers.
#include "unsorted/fn_005ed4d1_owner.h"








// FUNCTION: STARFLEETOP 0x005ed4d1
void fn_005ed4d1_owner::fn_005ed4d1()
{
	m_1a4 = 0;
}

// FUNCTION: STARFLEETOP 0x005ed4d9
void tMetaClientMissionPanel::fn_005ed4d9()
{
	field_d8.fn_005ef969();
	field_154 = false;
	field_1a4 = false;
}

// MATCH-ONLY: the SDK's inline guard destructor, which Optex.h only declares.
inline tOptex::tGuard::~tGuard()
{
	if( fNeedToLeave )
	{
		fOptex->Leave();
	}
}

// FUNCTION: STARFLEETOP 0x005ed6d1
void tMetaClientMissionPanel::fn_005ed6d1()
{
	tOptex::tGuard guard( &field_b8 );
	fn_005ed4d9();
	guard.Leave();
}
