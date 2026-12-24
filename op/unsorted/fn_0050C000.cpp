// Unit:      unsorted/fn_0050C000.cpp
// Functions: 0x0050c35e to 0x0050c7c6, 8 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)
#include "unsorted/tIndividualShipSystem.h"
#include "unsorted/tObject_0092deb4.h"

// HYPOTHESIS: a list of up to 25 pairs and its count; the exe gives no names.
struct fn_0050c35e_entry
{
	long field_0;
	long field_4;
};

extern long g_009691d8;
extern fn_0050c35e_entry g_009691e0[];
extern char g_0096932c;
extern const double g_007aa650;

// FUNCTION: STARFLEETOP 0x0050c35e
bool fn_0050c35e( long param_1, long param_2 )
{
	if ( g_009691d8 < 25 )
	{
		fn_0050c35e_entry entry = { param_1, param_2 };
		g_009691e0[ g_009691d8 ] = entry;
		g_009691d8++;
		return true;
	}
	return false;
}

// FUNCTION: STARFLEETOP 0x0050c5df
void fn_0050c5df()
{
	switch ( gObject_0092deb4->vfunction39() )
	{
	case 1:
		fn_0050c35e( 2, 0x16 );
		break;
	case 2:
		fn_0050c35e( 2, 0x25 );
		break;
	case 3:
		fn_0050c35e( 2, 0x19 );
		break;
	case 4:
		fn_0050c35e( 2, 0xf );
		break;
	case 5:
		fn_0050c35e( 2, 0xc );
		break;
	case 6:
		fn_0050c35e( 2, 0x13 );
		break;
	case 7:
		fn_0050c35e( 2, 0x1f );
		break;
	case 8:
	case 9:
	case 10:
	case 11:
	case 12:
	case 13:
	case 14:
	case 15:
		fn_0050c35e( 2, 0x21 );
		break;
	case 0:
		fn_0050c35e( 2, 9 );
		break;
	default:
		fn_0050c35e( 2, 9 );
		break;
	}
}

// FUNCTION: STARFLEETOP 0x0050c644
void fn_0050c644( long param_1 )
{
	switch ( param_1 )
	{
	case 1:
		fn_0050c35e( 2, 0x14 );
		break;
	case 2:
		fn_0050c35e( 2, 0x23 );
		break;
	case 3:
		fn_0050c35e( 2, 0x17 );
		break;
	case 4:
		fn_0050c35e( 2, 0xd );
		break;
	case 5:
		fn_0050c35e( 2, 0xa );
		break;
	case 6:
		fn_0050c35e( 2, 0x11 );
		break;
	case 7:
		fn_0050c35e( 2, 0x1d );
		break;
	case 16:
		fn_0050c35e( 2, 0x21 );
		break;
	case 17:
		fn_0050c35e( 2, 0x26 );
		break;
	case 0:
		fn_0050c35e( 2, 7 );
		break;
	default:
		fn_0050c35e( 2, 7 );
		break;
	}
}

// FUNCTION: STARFLEETOP 0x0050c6a0
void fn_0050c6a0( long param_1 )
{
	switch ( param_1 )
	{
	case 1:
		fn_0050c35e( 2, 0x15 );
		break;
	case 2:
		fn_0050c35e( 2, 0x24 );
		break;
	case 3:
		fn_0050c35e( 2, 0x18 );
		break;
	case 4:
		fn_0050c35e( 2, 0xe );
		break;
	case 5:
		fn_0050c35e( 2, 0xb );
		break;
	case 6:
		fn_0050c35e( 2, 0x12 );
		break;
	case 7:
		fn_0050c35e( 2, 0x1e );
		break;
	case 16:
		fn_0050c35e( 2, 0x22 );
		break;
	case 0:
		fn_0050c35e( 2, 8 );
		break;
	default:
		fn_0050c35e( 2, 8 );
		break;
	}
}

// FUNCTION: STARFLEETOP 0x0050c6f5
void fn_0050c6f5()
{
	g_0096932c = 0;
	g_0084b47c->vfunction22( g_007aa650, 0 );
}
