// Unit:      unsorted/tQuickTipMgr_SFC_004C7A6B.cpp
// Functions: 0x004c7a6b to 0x004c7a85, 2 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)

#include "unsorted/tQuickTipMgr_SFC.h"
#include "unsorted/fn_0046b742_Owner.h"

// FUNCTION: STARFLEETOP 0x004c7a6b
void tQuickTipMgr_SFC::vfunction4()
{
	if ( field_4 && g_00c690d0 )
		g_00c690d0->vfunction6( field_4, true );
}
