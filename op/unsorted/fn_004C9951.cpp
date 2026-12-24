// Unit:      unsorted/fn_004C9951.cpp
// Functions: 0x004c9951 to 0x004c9a43, 4 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)

#include "unsorted/fn_004c9951_owner.h"
#include "unsorted/tA3WeaponButton.h"
#include "unsorted/tButtonAsset.h"
#include "unsorted/tUIStage.h"
#include "unsorted/tListBox_Base.h"	// g_00c69100

extern tUIStage g_0092e4a0;


// FUNCTION: STARFLEETOP 0x004c9951
int fn_004c9951_owner::fn_004c9951(int a1)
{
	return fn_004c9962(a1, "A3_WEAPONARC");
}

// HYPOTHESIS: the original returns nothing (no path sets eax); 0x004c9951 is declared as returning
// this function's value, so the type stays int here and the error for the missing return is off.
#pragma warning( disable : 4716 )
// HYPOTHESIS: 0x004d4687 takes the name and returns the asset's id; tUIStage.h declares both with
// other types.
// FUNCTION: STARFLEETOP 0x004c9962
int fn_004c9951_owner::fn_004c9962( int a1, const char *name )
{
	tAsset *asset = (tAsset *)g_00c69100.fn_00677060( (int)g_0092e4a0.fn_004d4687( (long)name ) );
	tValueBtnAsset *btn = dynamic_cast< tValueBtnAsset * >( asset );
	if ( btn )
	{
		vfunction15( false );
		field_140 = btn->field_118;
		field_144.fn_004c99f4( &btn->field_11C );
		field_144.fn_006860f0( this );
		field_144.fn_00685fc0( this );
		vfunction21( a1 );
		vfunction49( false );
	}
}
#pragma warning( default : 4716 )

// FUNCTION: STARFLEETOP 0x004c9a43
tA3WpPnlBtn* fn_004c9a43()
{
	return new tA3WpPnlBtn;
}
