// Unit:      unsorted/tVarImageBtn_004D4DE4.cpp
// Functions: 0x004d4de4 to 0x004d4de4, 1 in op/UNITS.tsv
// Evidence:  marker (functions with no unit or class evidence from an object start the exe shows; original file unknown)
// Profile:   game-release (harness/units.json)

#include "Tiger/tvectormath.h"
#include "unsorted/tVarImageBtn.h"
#include "unsorted/tButtonAsset.h"
#include "unsorted/tUIStage.h"
#include "unsorted/tListBox_Base.h"	// g_00c69100

extern tUIStage g_0092e4a0;

extern "C" int atexit(void (*func)(void));
void fn_004bd431();

// HYPOTHESIS: the exit registration VC6 writes for a global object with an empty destructor
// (the lone `ret` at 0x004bd431). Written as a function: the object's empty initializer has no
// address of its own, so the definition cannot carry the claim.
// FUNCTION: STARFLEETOP 0x004d4dc1
void fn_004d4dc1()
{
	atexit( fn_004bd431 );
}

// HYPOTHESIS: a global tMatrix at 0x0092ea28; its name is not known.
// FUNCTION: STARFLEETOP 0x004d4dd2
tMatrix g_0092ea28;

// HYPOTHESIS: 0x004d4687 returns the asset's id; tUIStage.h declares it with another type.
// FUNCTION: STARFLEETOP 0x004d4de4
void tVarImageBtn::vfunction48( int arg )
{
	if ( arg )
	{
		int id = (int)g_0092e4a0.fn_004d4687( arg );
		tAsset *asset = (tAsset *)g_00c69100.fn_00677060( id );
		tValueBtnAsset *btn = dynamic_cast< tValueBtnAsset * >( asset );
		if ( btn )
		{
			field_48 = id;
			vfunction49( false );
			vfunction15( false );
			field_140 = btn->field_118;
			field_144.fn_004c99f4( &btn->field_11C );
			field_144.fn_006860f0( this );
			field_144.fn_00685fc0( this );
			fn_0045f4c2();
		}
	}
	else
	{
		fn_0045f4c2();
		field_17c = true;
		tControl::vfunction18();
		vfunction15( true );
	}
}
