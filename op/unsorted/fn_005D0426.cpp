// Unit:      unsorted/fn_005D0426.cpp
// Functions: 0x005d0426 to 0x005d0426, 1 in op/UNITS.tsv
// Evidence:  marker (functions with no unit or class evidence from an object start the exe shows; original file unknown)
// Profile:   game-release (harness/units.json)

#include "unsorted/tRelay.h"

// HYPOTHESIS: the object at +0xd0 of tSecurityRelayS (0x34 bytes, built by 0x005cfed3); its class
// is not recovered.
class fn_005d0426_object
{
public:
	fn_005d0426_object();
	char field_00[0x34];
};

// HYPOTHESIS: the constructor of tSecurityRelayS (vftable 0x007b485c, defined with the class in
// unsorted/tSecurityRelayS.cpp); a stand-in derived from tRelay, since no header declares the class.
class fn_005d0426_owner : public tRelay
{
public:
	fn_005d0426_owner();
	virtual ~fn_005d0426_owner();
	virtual bool fn_slot3( void );

	fn_005d0426_object *field_d0;
};

// FUNCTION: STARFLEETOP 0x005d0426
fn_005d0426_owner::fn_005d0426_owner()
	: field_d0( new fn_005d0426_object )
{
}
