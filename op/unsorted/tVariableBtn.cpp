// unsorted/tVariableBtn.cpp: tVariableBtn.
// Evidence:  class (functions of this class outside every evidenced unit; original file unknown)

#include "unsorted/tVarImageBtn.h"
#include "unsorted/tIndividualShipSystem.h"
#include "unsorted/tBaseWeapon.h"
#include "unsorted/tShadowBase.h"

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

// FUNCTION: STARFLEETOP 0x004d50a0
void tVariableBtn::vfunction1( long param_1 )
{
	switch ( param_1 )
	{
	case 1:
		vfunction15( false );
		break;
	case 2:
		vfunction15( true );
		return;
	case 3:
		break;
	default:
		return;
	}
	tValueIntStat *stat = dynamic_cast<tValueIntStat *>( field_0x4 );
	if ( stat )
	{
		// HYPOTHESIS: the first value is read through a pointer to the stat and the second from
		// a copy of it (the original copies all 0x10 bytes to the stack for the one field).
		tInternalStat *value = &stat->m18;
		vfunction55( value->m00 );
		vfunction21( ( (tInternalStat)*stat ).m08 );
		if ( field_184 == 1 )
		{
			if ( ( stat->m18.m0c > 0.8 && stat->m18.m00 != 0x59 ) || stat->m18.m0c > 0.99 )
			{
				vfunction49( true );
				field_190 = 0xd;
				vfunction54( 0xd );
			}
			else
			{
				vfunction54( stat->m18.m04 );
			}
		}
		else
		{
			vfunction54( stat->m18.m04 );
		}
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

// FUNCTION: STARFLEETOP 0x004d53b7
void tVariableBtn::vfunction54( int n )
{
	if ( n != field_190 || field_194 == 1 )
	{
		if ( field_194 )
		{
			field_194 = 0;
		}
		field_190 = n;
		if ( n <= 6 && field_198 != -1 )
		{
			vfunction49( false );
		}
		else
		{
			vfunction49( true );
		}
		fn_0045f4c2();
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
