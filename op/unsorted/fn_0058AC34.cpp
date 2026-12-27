// Unit:      unsorted/fn_0058AC34.cpp
// Functions: 0x0058ac34 to 0x0058ac45, 2 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)

#include "unsorted/tMetaSpecLoader.h"

void fn_005d80e0( void * );

// FUNCTION: STARFLEETOP 0x0058ac34
void tMetaSpecLoader::tMetaSpecSettings::fn_0058ac34()
{
	// MATCH-ONLY: the empty body at 0x005d80e0, called with the object in ecx.
	typedef void (__fastcall *fn_005d80e0_Call)( void * );
	((fn_005d80e0_Call)fn_005d80e0)( this );
	fn_0058ac45();
}
