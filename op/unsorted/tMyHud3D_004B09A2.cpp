// Unit:      unsorted/tMyHud3D_004B09A2.cpp
// Functions: 0x004b09a2 to 0x004b09f9, 4 in op/UNITS.tsv
// Evidence:  marker (functions with no unit or class evidence from an object start the exe shows; original file unknown)
// Profile:   game-release (harness/units.json)

#include "unsorted/tMyHud3D.h"

extern "C" int atexit(void (*func)(void));

// HYPOTHESIS: a global tMyHud3D at 0x009199d0; its name is not known.
// FUNCTION: STARFLEETOP 0x004b09a2
tMyHud3D g_009199d0;

// HYPOTHESIS: the atexit registration of a global; the destructor wrapper at 0x004b09b8 is not defined in a unit yet.
void fn_004b09b8();

// FUNCTION: STARFLEETOP 0x004b09ac
void fn_004b09ac()
{
	atexit(fn_004b09b8);
}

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
