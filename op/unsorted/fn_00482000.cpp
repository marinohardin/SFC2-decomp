// Unit:      unsorted/fn_00482000.cpp
// Functions: 0x00482133 to 0x00482a2e, 18 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)

#include "unsorted/tState_Skirmish.h"
#include "unsorted/tShipUI.h"
#include "unsorted/tObject_0092deb4.h"

long fn_004d33a8( long arg1, long arg2 );

// HYPOTHESIS: the owner of the two functions below is unknown: a state number at +0xc, a ship
// panel at +0x14 and a word at +0x1118.
class fn_0048270f_object
{
public:
	void fn_0048270f( unsigned char param_1 );
	void fn_004827dc( unsigned char param_1 );
	char fn_00481c1d( void *entry );

	char field_00[0x0c];
	int field_0c;
	char field_10[4];
	tShipUI field_14;	// ends at +0x1118
	int field_1118;
};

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
