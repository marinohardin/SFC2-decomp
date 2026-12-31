// Unit:      unsorted/tMyHud3D_004B09A2.cpp
// Functions: 0x004b09a2 to 0x004b09f9, 4 in op/UNITS.tsv
// Evidence:  marker (functions with no unit or class evidence from an object start the exe shows; original file unknown)
// Profile:   game-release (harness/units.json)

#define tvectormath_destructor
#include "Tiger/tvectormath.h"
#include "unsorted/tMyHud3D.h"
#include "unsorted/fn_009199c8_object.h"

// HYPOTHESIS: a global matrix that tMyHud3D's drawing hands to the view.
// FUNCTION: STARFLEETOP 0x004b0975
// FUNCTION: STARFLEETOP 0x004b0986
tMatrix gObject_009199f0;

// HYPOTHESIS: a global tMyHud3D at 0x009199d0; its name is not known.
// FUNCTION: STARFLEETOP 0x004b09b8
// FUNCTION: STARFLEETOP 0x004b09ac
// FUNCTION: STARFLEETOP 0x004b09a2
tMyHud3D g_009199d0;

// MATCH-ONLY: an inline call, so that the address is stored at startup.
inline fn_009199c8_object *fn_emit_004b09c7( tMyHud3D *hud ) { return (fn_009199c8_object *)hud; }
#define g_009199c8_VALUE fn_emit_004b09c7( &g_009199d0 )
// HYPOTHESIS: the object the overlays are drawn through is the global tMyHud3D.
// FUNCTION: STARFLEETOP 0x004b09c7
fn_009199c8_object *g_009199c8 = g_009199c8_VALUE;

// FUNCTION: STARFLEETOP 0x004b09d2
tMyHud3D::tMyHud3D()
{
	field_0x8 = 0;
	field_0xc = -1;
	field_0x4 = 1;
	field_0x10.mSet(0.0f, 0.0f, 0.0f);
}

// FUNCTION: STARFLEETOP 0x004b09f9
// MATCH-ONLY: the scalar deleting destructor is compiler-generated and nothing here defines a
// destructor to stack it on, so it is written out as a member. It calls tHud3D's destructor.
tMyHud3D* tMyHud3D::scalar_deleting_destructor( unsigned char flags )
{
	this->tHud3D::~tHud3D();
	if( flags & 1 )
		::operator delete( this );
	return this;
}
