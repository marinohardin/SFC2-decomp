// Unit:      unsorted/tCharacterWatchdog.cpp
// Functions: 0x0059c489 to 0x0059c57a, 4 in op/UNITS.tsv
// Evidence:  class (functions of this class outside every evidenced unit; original file unknown)
// Profile:   game-release (harness/units.json)

#include "unsorted/tServerWatchdog.h"

#include <typeinfo.h>

#include "unsorted/tCharacterRelayS.h"

// Name from the exe's RTTI (.?AVtCharacterWatchdog@@, derived from tServerWatchdog). It adds no member.
class tCharacterWatchdog : public tServerWatchdog
{
public:
	tCharacterWatchdog();
	virtual ~tCharacterWatchdog();
	// HYPOTHESIS: the signature of the base's pure slot 2, which 0x0059c57a fills.
	virtual void	vfunction3( void );
	// HYPOTHESIS: the body in slot 2 returns the new object, which slot 1 hands back, but the base
	// declares the slot void; so it is defined here under its address.
	void*			fn_0059c57a( void );
};

// FUNCTION: STARFLEETOP 0x0059c489
tCharacterWatchdog::tCharacterWatchdog()
	: tServerWatchdog( "CharacterServer", typeid( tCharacterRelayS ) )
{
}

// FUNCTION: STARFLEETOP 0x0059c553
// FUNCTION: STARFLEETOP 0x0059c56f
tCharacterWatchdog::~tCharacterWatchdog()
{
}

// FUNCTION: STARFLEETOP 0x0059c57a
void* tCharacterWatchdog::fn_0059c57a( void )
{
	return new tCharacterRelayS;
}
