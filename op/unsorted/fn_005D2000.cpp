// Unit:      unsorted/fn_005D2000.cpp
// Functions: 0x005d212f to 0x005d23c3, 6 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)

extern "C" int atexit(void (*func)(void));

// HYPOTHESIS: the atexit registration of a global; the destructor wrapper at 0x004bd431 is not defined in a unit yet.
void fn_004bd431();

// FUNCTION: STARFLEETOP 0x005d239f
void fn_005d239f()
{
	atexit(fn_004bd431);
}

// HYPOTHESIS: the atexit registration of a global; the destructor wrapper at 0x004bd431 is not defined in a unit yet.
void fn_004bd431();

// FUNCTION: STARFLEETOP 0x005d23ab
void fn_005d23ab()
{
	atexit(fn_004bd431);
}

// HYPOTHESIS: the atexit registration of a global; the destructor wrapper at 0x004bd431 is not defined in a unit yet.
void fn_004bd431();

// FUNCTION: STARFLEETOP 0x005d23b7
void fn_005d23b7()
{
	atexit(fn_004bd431);
}

#include "unsorted/tRelay.h"

// HYPOTHESIS: the object at +0xd0 of tInfoRelayS (0x1c4 bytes, built by 0x005d16fe); its class
// is not recovered.
class fn_005d16fe_object
{
public:
	fn_005d16fe_object();
	char field_00[0x1c4];
};

// HYPOTHESIS: the constructor of tInfoRelayS (vftable 0x007b493c, the class declared in
// unsorted/tInfoRelayS.cpp); a stand-in derived from tRelay, as for 0x005d0426.
class fn_005d23c3_owner : public tRelay
{
public:
	fn_005d23c3_owner();
	virtual ~fn_005d23c3_owner();
	virtual bool fn_slot3( void );

	fn_005d16fe_object *field_d0;
};

// FUNCTION: STARFLEETOP 0x005d23c3
fn_005d23c3_owner::fn_005d23c3_owner()
	: field_d0( new fn_005d16fe_object )
{
}
