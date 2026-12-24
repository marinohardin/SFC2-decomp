// Unit:      unsorted/fn_0059E000.cpp
// Functions: 0x0059e8bf to 0x0059efe8, 8 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)

#include <vector>

#include "unsorted/c_00546027.h"
#include "unsorted/tCompressedPosition.h"
#include "unsorted/tShip.h"

// HYPOTHESIS: the class that owns 0x0059eb2f and 0x0059ebbe; its name is unknown.
class fn_0059eb2f_owner
{
public:
	void fn_0059eb2f( std::vector<tShip>& ships, tCompressedPosition position );
	void fn_0059ebbe( tShip* ship, tCompressedPosition position );
};

// HYPOTHESIS: 0x005462de and 0x00546264 are tShip's (the element size and layout agree), but they
// are claimed on c_00546027, so the calls go through that class. The first returns the damage
// state at +0x90; only the low byte of the second's result is tested.
// FUNCTION: STARFLEETOP 0x0059eb2f
void fn_0059eb2f_owner::fn_0059eb2f( std::vector<tShip>& ships, tCompressedPosition position )
{
	for ( std::vector<tShip>::iterator ship = ships.begin(); ship != ships.end(); ++ship )
	{
		tDamageState* damage = reinterpret_cast<tDamageState*>( reinterpret_cast<c_00546027*>( ship )->fn_005462de() );
		if ( !damage->field_0x25[14] && (int8u) reinterpret_cast<c_00546027*>( ship )->fn_00546264() )
			fn_0059ebbe( ship, position );
	}
}
