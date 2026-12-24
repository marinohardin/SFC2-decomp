// Unit:      unsorted/fn_0050C000.cpp
// Functions: 0x0050c35e to 0x0050c7c6, 8 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)
#include "unsorted/tIndividualShipSystem.h"
#include "unsorted/tObject_0092deb4.h"
#include "unsorted/tBaseWeapon.h"
#include "unsorted/fn_0050bf7e_Self.h"
#include "unsorted/tEntityMgr.h"

#include <math.h>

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
extern const float g_00798368;
extern tEntityMgr g_008e1060;
extern int g_008587a4;
extern int g_008587a8;

// HYPOTHESIS: four timers; the exe gives no names.
extern fn_0050bf7e_Self g_009692a8;
extern fn_0050bf7e_Self g_009692b8;
extern fn_0050bf7e_Self g_009692c8;
extern fn_0050bf7e_Self g_009692d8;

void fn_0050bfaa( void );
void __fastcall fn_0050bf7e( fn_0050bf7e_Self *self, int unused, float v );
bool __fastcall fn_0050bfae( fn_0050bf7e_Self *self );
bool fn_0050bfcd( int *aClass, int *aReason );

// The timer's functions, as this unit calls them: the object in ecx, and edx not set.
#define TIMER_START( t, v )	( (void (__fastcall *)( fn_0050bf7e_Self *, float ))fn_0050bf7e )( &t, v )
#define TIMER_CLEAR( t )	( (void (__fastcall *)( fn_0050bf7e_Self * ))fn_0050bfaa )( &t )
#define TIMER_RUNS( t )		fn_0050c38a_runs( &t )

// MATCH-ONLY: serves 0x0050c38a. The shared getter is claimed on another class; with the cast at
// the call itself VC6 does not reuse the register that holds the timer's address.
inline unsigned char fn_0050c38a_runs( fn_0050bf7e_Self *timer )
{
	return ( (fn_004d77ec_type *)timer )->fn_005da49d();
}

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

// FUNCTION: STARFLEETOP 0x0050c38a
void fn_0050c38a()
{
	int shipClass;
	int reason;
	bool done;

	while ( g_009691d8 != 0 )
	{
		switch ( g_009691e0[ 0 ].field_0 )
		{
		case 0:
			done = true;
			break;
		case 1:
			if ( !TIMER_RUNS( g_009692d8 ) )
			{
				TIMER_START( g_009692d8, (float)g_009691e0[ 0 ].field_4 );
				return;
			}
			if ( !fn_0050bfae( &g_009692d8 ) )
				return;
			done = true;
			break;
		case 4:
			g_0084b47c->vfunction22( g_009691e0[ 0 ].field_4, 0 );
			done = true;
			break;
		case 2:
		case 5:
			g_0084b47c->vfunction21( g_009691e0[ 0 ].field_4 );
			done = true;
			break;
		case 3:
		case 6:
			g_0084b47c->vfunction22( 0.0, 0 );
			done = true;
			break;
		case 7:
			done = fn_0050bfcd( &shipClass, &reason );
			break;
		case 8:
			done = !g_0084b47c->vfunction6();
			break;
		case 9:
			if ( g_0084b47c->vfunction6() )
				g_0084b47c->vfunction22( g_007aa650, 0 );
			if ( !TIMER_RUNS( g_009692c8 ) )
				TIMER_START( g_009692c8, 120.0f );
			if ( fn_0050bfcd( &shipClass, &reason ) )
				done = true;
			else if ( fn_0050bfae( &g_009692c8 ) )
			{
				TIMER_CLEAR( g_009692c8 );
				fn_0050c35e( 10, 0 );
				done = true;
			}
			else
				done = false;
			break;
		case 10:
			if ( !TIMER_RUNS( g_009692b8 ) )
			{
				TIMER_START( g_009692b8, 360.0f );
				if ( g_00967af4->vfunction4() )
					g_0084b47c->vfunction21( 0x20 );
				else
					g_0084b47c->vfunction21( 5 );
			}
			if ( fn_0050bfcd( &shipClass, &reason ) )
			{
				fn_0050c35e( 6, 0 );
				fn_0050c35e( 1, 5 );
				fn_0050c35e( 4, 5000 );
				fn_0050c35e( 8, 0 );
				done = true;
			}
			else if ( fn_0050bfae( &g_009692b8 ) )
			{
				TIMER_CLEAR( g_009692b8 );
				fn_0050c35e( 9, 0 );
				done = true;
			}
			else
				done = false;
			break;
		default:
			done = true;
			break;
		}
		if ( !done )
			return;

		g_009691d8--;
		for ( long i = 0; i < g_009691d8; i++ )
			g_009691e0[ i ] = g_009691e0[ i + 1 ];
	}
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

// FUNCTION: STARFLEETOP 0x0050c715
void fn_0050c715()
{
	if ( !g_0096932c )
	{
		g_008587a4 = -1;
		g_008587a8 = -1;
		g_0096932c = 1;
		g_009691d8 = 0;
		TIMER_CLEAR( g_009692d8 );
		TIMER_CLEAR( g_009692c8 );
		TIMER_CLEAR( g_009692b8 );
		TIMER_CLEAR( g_009692a8 );
		fn_0050c35e( 4, 500 );
		fn_0050c35e( 8, 0 );
		fn_0050c5df();
		fn_0050c35e( 1, 120 );
		fn_0050c35e( 6, 0 );
		fn_0050c35e( 1, 5 );
		fn_0050c35e( 4, 5000 );
		fn_0050c35e( 8, 0 );
		fn_0050c35e( 10, 0 );
		fn_0050c35e( 1, 1 );
	}
}

// HYPOTHESIS: the update of the music: it runs the list of commands and, when the list is empty,
// fills it by what is near the player's ship, or else picks a track by the mean of slot 24 of the
// ships on the player's side (relations 1 and 2) and of the other side's (5 and 6).
// FUNCTION: STARFLEETOP 0x0050c7c6
void fn_0050c7c6()
{
	if ( !g_0096932c )
		return;

	fn_0050c38a();
	if ( g_009691d8 != 0 )
		return;

	int shipClass;
	int reason;
	if ( !fn_0050bfcd( &shipClass, &reason ) )
	{
		TIMER_CLEAR( g_009692a8 );
		fn_0050c35e( 6, 0 );
		fn_0050c35e( 1, 5 );
		fn_0050c35e( 4, 5000 );
		fn_0050c35e( 1, 20 );
		fn_0050c35e( 8, 0 );
		fn_0050c35e( 9, 0 );
		return;
	}

	if ( !TIMER_RUNS( g_009692a8 ) )
		TIMER_START( g_009692a8, g_00798368 );
	else if ( fn_0050bfae( &g_009692a8 ) )
	{
		g_008587a4 = -1;
		g_008587a8 = -1;
		fn_0050c35e( 6, 0 );
		fn_0050c35e( 1, 5 );
		fn_0050c35e( 4, 5000 );
		fn_0050c35e( 8, 0 );
		fn_0050c35e( 1, 180 );
		fn_0050c35e( 9, 0 );
		return;
	}

	float friendLevel = 0.0f;
	int friends = 0;
	float enemyLevel = 0.0f;
	int enemies = 0;
	for ( tEntity *entity = g_008e1060.fn_0055f269(); entity; entity = entity->fPrev )
	{
		tObject_0042496f *ship = (tObject_0042496f *)g_008e1060.fn_004249c0( entity );
		if ( ship && ship->field_0x870 < 0x18 )
		{
			switch ( gObject_0090be60->fn_00427581( gObject_0092deb4->vfunction33(), ship->field_0x60 ) )
			{
			case 1:
			case 2:
				friendLevel += ship->vfunction24();
				friends++;
				break;
			case 5:
			case 6:
				enemyLevel += ship->vfunction24();
				enemies++;
				break;
			}
		}
	}
	if ( friends != 0 )
		friendLevel /= friends;
	if ( enemies != 0 )
		enemyLevel /= enemies;

	if ( reason != 0 && ( g_008587a4 != shipClass || g_008587a8 != reason ) )
	{
		g_008587a4 = shipClass;
		g_008587a8 = reason;
		switch ( reason )
		{
		case 1:
			fn_0050c644( shipClass );
			fn_0050c35e( 1, 0x46 );
			fn_0050c35e( 2, 3 );
			fn_0050c35e( 1, 5 );
			break;
		case 2:
			fn_0050c6a0( shipClass );
			fn_0050c35e( 1, 0x46 );
			fn_0050c35e( 2, 3 );
			fn_0050c35e( 1, 5 );
			break;
		case 3:
			fn_0050c35e( 2, 0x10 );
			fn_0050c35e( 1, 0x4b );
			fn_0050c35e( 2, 3 );
			fn_0050c35e( 1, 5 );
			break;
		case 4:
			fn_0050c35e( 2, 1 );
			fn_0050c35e( 1, 0x46 );
			fn_0050c35e( 2, 3 );
			fn_0050c35e( 1, 5 );
			break;
		case 5:
			fn_0050c35e( 2, 0x28 );
			fn_0050c35e( 1, 0x4e );
			fn_0050c35e( 2, 3 );
			fn_0050c35e( 1, 5 );
			break;
		case 6:
			fn_0050c35e( 2, 0x27 );
			fn_0050c35e( 1, 0x46 );
			fn_0050c35e( 2, 3 );
			fn_0050c35e( 1, 5 );
			break;
		}
	}
	else if ( fabs( friendLevel - enemyLevel ) < 0.15f )
		g_0084b47c->vfunction21( 3 );
	else if ( friendLevel > enemyLevel )
		g_0084b47c->vfunction21( 4 );
	else
		g_0084b47c->vfunction21( 2 );
}
