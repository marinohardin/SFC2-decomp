// Unit:      unsorted/fn_00482000.cpp
// Functions: 0x00482133 to 0x00482a2e, 18 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)

#include "unsorted/tState_Skirmish.h"
#include "unsorted/tShipUI.h"
#include "unsorted/tObject_0092deb4.h"
#include "unsorted/tCampaignState.h"
#include "unsorted/tSkirmConnector.h"
#include "unsorted/tObject_0090b730.h"

long fn_004d33a8( long arg1, long arg2 );
void fn_004d34c5( int id, bool enable );
void fn_004d3564( const char* psz1, const char* psz2, int n );
extern long g_0084aba4[5];

#include "unsorted/fn_0048270f_object.h"
// The class is in the header above; empty lines keep the line numbers.















// HYPOTHESIS: __stdcall (it does not read ecx); the owner is unknown.
// FUNCTION: STARFLEETOP 0x00482133
void __stdcall fn_00482133( int count )
{
	for ( int i = 0; i < 5; i++ )
	{
		bool enable = i >= count - 1;
		fn_004d34c5( 0x10066 + i, enable );
		fn_004d34c5( 0x1005c + i, enable );
		fn_004d34c5( 0x1002d + i, enable );
		fn_004d34c5( 0x1003e + i, enable );
		fn_004d34c5( 0x1004d + i, enable );
		fn_004d34c5( 0x10052 + i, enable );
	}
}

// FUNCTION: STARFLEETOP 0x0048232a
void tState_Skirmish::fn_0048232a()
{
	const char *name = "CustomSkmsh";
	( (c_0045dece *)&field_0x1124 )->fn_0045dece( &name );
	fn_0048224d();
}

// FUNCTION: STARFLEETOP 0x00482435
void tState_Skirmish::fn_00482435()
{
	for ( int i = 0; i < 5; i++ )
	{
		fn_004d33a8( 0x10057 + i, field_0x1214[i] );
		fn_004d33a8( 0x10043 + i, field_0x11d8[i] );
		fn_004d33a8( 0x10048 + i, field_0x11ec[i] );
		fn_004d33a8( 0x10061 + i, field_0x1200[i] );
		fn_004d33a8( 0x10028 + i, field_0x11b0[i] );
		fn_004d33a8( 0x10039 + i, field_0x11c4[i] );
	}
}

// FUNCTION: STARFLEETOP 0x0048249b
void tState_Skirmish::fn_0048249b( int team )
{
	field_0x11ac = team;
	( (tSkirmConnector *)field_0x1154 )->fn_00483190( team );
	fn_004d3564( field_0x1118, (const char *)field_0x111c, field_0x11ac );
	for ( int i = 0; i < 5; i++ )
		fn_004d33a8( g_0084aba4[i], field_0x11b0[i] );
}

// FUNCTION: STARFLEETOP 0x00482688
void tState_Skirmish::fn_00482688()
{
	if ( field_0x1151 & 2 )
		( (tSkirmConnector *)field_0x1154 )->fn_00482d9a();
	gObject_0090b730.fn_0060c97e();
	if ( field_0x128c != field_0x1290 )
		field_0x128c = field_0x1290;
	field_0x1151 = 0;
}

// FUNCTION: STARFLEETOP 0x004826c4
void tState_Skirmish::fn_004826c4()
{
	int i = 2;
	do
	{
		if ( !( (fn_00482eef_Object *)field_0x1154 )->fn_00482f23( 0, i ) )
			gObject_0092deb4->vfunction15( i );
	} while ( i-- );
	gObject_0092deb4->vfunction109();
	gObject_0092deb4->vfunction107();
}

// FUNCTION: STARFLEETOP 0x0048270f
void fn_0048270f_object::fn_0048270f( unsigned char param_1 )
{
	if ( param_1 > 0 )
	{
		do
		{
			if ( field_0c == 4 )
			{
				field_0c = 0;
				fn_004d33a8( 0x10026, 0 );
			}
			else if ( field_0c == 3 )
			{
				field_0c = 4;
				fn_004d33a8( 0x10026, 3 );
			}
			else if ( field_0c == 2 )
			{
				field_0c = 3;
				fn_004d33a8( 0x10026, 2 );
			}
			else if ( field_0c == 0 )
			{
				field_0c = 2;
				fn_004d33a8( 0x10026, 1 );
			}
			tShipUI *p = &field_14;
			// MATCH-ONLY: the callee takes four words (ret 0x10); tShipUI.h declares three.
			void ( tShipUI::*f )( int, int, int, int ) = (void ( tShipUI::* )( int, int, int, int ))&tShipUI::fn_004cd1db;
			( p->*f )( gObject_0092deb4->vfunction39(), field_0c, (int)"HULL_TEMPLATE", field_1118 );
			do
			{
				if ( fn_00481c1d( &p->m_0c[ p->m_100c ] ) )
					break;
				p->fn_004cd2f6();
			} while ( field_14.m_100c != 0 );
			if ( fn_00481c1d( &p->m_0c[ p->m_100c ] ) )
				return;
			param_1--;
		} while ( param_1 != 0 );
	}
}

// FUNCTION: STARFLEETOP 0x004827dc
void fn_0048270f_object::fn_004827dc( unsigned char param_1 )
{
	if ( param_1 > 0 )
	{
		do
		{
			if ( field_0c == 4 )
			{
				field_0c = 3;
				fn_004d33a8( 0x10026, 2 );
			}
			else if ( field_0c == 3 )
			{
				field_0c = 2;
				fn_004d33a8( 0x10026, 1 );
			}
			else if ( field_0c == 2 )
			{
				field_0c = 0;
				fn_004d33a8( 0x10026, 0 );
			}
			else if ( field_0c == 0 )
			{
				field_0c = 4;
				fn_004d33a8( 0x10026, 3 );
			}
			tShipUI *p = &field_14;
			// MATCH-ONLY: the callee takes four words (ret 0x10); tShipUI.h declares three.
			void ( tShipUI::*f )( int, int, int, int ) = (void ( tShipUI::* )( int, int, int, int ))&tShipUI::fn_004cd1db;
			( p->*f )( gObject_0092deb4->vfunction39(), field_0c, (int)"HULL_TEMPLATE", field_1118 );
			do
			{
				if ( fn_00481c1d( &p->m_0c[ p->m_100c ] ) )
					break;
				p->fn_004cd2f6();
			} while ( field_14.m_100c != 0 );
			if ( fn_00481c1d( &p->m_0c[ p->m_100c ] ) )
				return;
			param_1--;
		} while ( param_1 != 0 );
	}
}


// FUNCTION: STARFLEETOP 0x00482a18
// FUNCTION: STARFLEETOP 0x00482a0e
tState_Skirmish g_00914290;

// HYPOTHESIS: the owner is unknown; the function answers the address of the tState_Skirmish global.
// FUNCTION: STARFLEETOP 0x00482a2e
tState_Skirmish *fn_00482a2e()
{
	return &g_00914290;
}
