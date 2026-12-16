// unsorted/tVariableBtn.cpp: tVariableBtn.
// Evidence:  class (functions of this class outside every evidenced unit; original file unknown)

#include "unsorted/tVarImageBtn.h"
#include "unsorted/tIndividualShipSystem.h"
#include "unsorted/tBaseWeapon.h"

// FUNCTION: STARFLEETOP 0x004d5084
void tVariableBtn::vfunction8( const tRect *area )
{
	if ( !field_17c )
	{
		tObjBase::vfunction8( area );
	}
	else
	{
		tControl::vfunction18();
	}
}

// FUNCTION: STARFLEETOP 0x004d5254
void tVariableBtn::vfunction51( tIndividualShipSystem *system )
{
	field_180 = system;
	field_188 = dynamic_cast<tBaseWeapon *>( system );
}

// FUNCTION: STARFLEETOP 0x004d5282
void tVariableBtn::vfunction43( tPoint pt )
{
	field_74.fn_0067f090( (tVisGroup *)this, 2, 0 );
	vfunction42();
	if ( field_180 )
	{
		vfunction53();
	}
}

// FUNCTION: STARFLEETOP 0x004d540d
void tVariableBtn::vfunction55( int n )
{
	if ( field_198 != n )
	{
		field_198 = n;
		if ( n == -1 )
		{
			vfunction49( true );
		}
	}
}
