// Unit:      unsorted/fn_004EBBD0.cpp
// Functions: 0x004ebbd0 to 0x004ebbd0, 1 in op/UNITS.tsv
// Evidence:  marker (functions with no unit or class evidence from an object start the exe shows; original file unknown)
// Profile:   game-release (harness/units.json)
#define tvectormath_destructor
#include "Tiger/tvectormath.h"
#include "unsorted/tWeaponMgr__tWeaponCreator.h"
#include "unsorted/tBaseWeapon.h"

int fn_0040f9ea(char *a, char *b);

// HYPOTHESIS: a global tMatrix at 0x0092f280; its name is not known.
// FUNCTION: STARFLEETOP 0x004ebbad
// FUNCTION: STARFLEETOP 0x004ebbbe
tMatrix g_0092f280;

// HYPOTHESIS: a member of tWeaponMgr: both callers load the object at 0x0092f278 into ecx, though
// the body reads only the static list head. The argument names are not known: the first and the last go to the creator, the third is the slot number
// plus one, the fourth and the fifth go to two of the weapon's slots.
// FUNCTION: STARFLEETOP 0x004ebbd0
tBaseWeapon* tWeaponMgr::fn_004ebbd0( int param_1, char* name, int param_3, int param_4, int param_5, int param_6 )
{
	for( tWeaponMgr::tWeaponCreator* creator = tWeaponMgr::tWeaponCreator::s_0092f27c; creator; creator = creator->field_04 )
	{
		if( fn_0040f9ea( creator->vfunction3(), name ) == 0 )
		{
			tBaseWeapon* weapon = creator->vfunction2( param_1, param_6 );
			weapon->vfunction105( param_3 - 1 );
			weapon->vfunction127( param_4 );
			weapon->fn_004d74f6();
			*(int*)( (char*)weapon + 0xc4 ) = param_5;
			weapon->vfunction124( 0 );
			return weapon;
		}
	}
	return 0;
}
