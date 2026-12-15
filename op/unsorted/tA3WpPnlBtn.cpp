// Unit:      unsorted/tA3WpPnlBtn.cpp
// Evidence:  class (functions of this class outside every evidenced unit; original file unknown)

#include "unsorted/tA3WeaponButton.h"

// HYPOTHESIS: the class of the object at tA3WpPnlBtn +0x184, which 0x004d6863 is called on; neither
// the symbol table nor RTTI names it. The argument's type is not known.
class fn_004d6863_owner
{
public:
	void fn_004d6863( int n );
};

// FUNCTION: STARFLEETOP 0x004c9a98
void tA3WpPnlBtn::vfunction51( int n )
{
	vfunction21( n );
}

// FUNCTION: STARFLEETOP 0x004c9b48
void tA3WpPnlBtn::vfunction43( tPoint pt )
{
	if ( field_184 && !field_17c )
	{
		field_184->fn_004d6863( field_180 );
	}
}
