//	tShuttlePanel.cpp: tShuttlePanel.
// Evidence:  the exe's RTTI name for the class (original file unknown)

#include "unsorted/tArea6Panel.h"
#include "unsorted/tEntity.h"
#include "unsorted/tEntityMgr.h"
#include "unsorted/tShuttleBaySystem.h"
#include "unsorted/tFlashShuttle.h"
#include "unsorted/tSFCRadio.h"
#include "unsorted/tObject_0040ce21.h"

class fn_004bf152_owner;
class fn_004d3ef7_object;

extern tEntityMgr g_008e1060;

bool fn_004d31b2( long arg1, long arg2 );
fn_004d3ef7_object *fn_004d3232( long arg1, long arg2, long arg3, long arg4, long arg5 );
void fn_004d3306( long arg1 );
void fn_004d3340( const char *arg1 );
long fn_004d3551( long arg1, long arg2 );
long fn_004d3564( const char *arg1, const char *arg2, int arg3 );

// HYPOTHESIS: the type, as fn_004D3143.cpp declares it.
extern fn_004bf152_owner *g_0092df0c;
// HYPOTHESIS: the panel's name, a pointer to a string (as tTractorPanel's g_0084d194).
extern const char *g_0084d190;
// HYPOTHESIS: the names of the buttons in field_18 and field_38.
extern const char *g_0084d1fc[8];
extern const char *g_0084d21c[8];
// HYPOTHESIS: a string for each kind of shuttle, by the values of field_58 and field_98.
extern const char *g_0084d23c[9];
// HYPOTHESIS: a global handed to fn_004d3232 as its third argument (as tShieldsPanel's g_00917098).
extern long g_0091709c;

#include "unsorted/tShuttlePanel.h"



















// FUNCTION: STARFLEETOP 0x004926b9
tShuttlePanel::tShuttlePanel( tShuttleBaySystem *system )
{
	field_08 = g_0084d190;
	field_0c = true;
	field_04 = (tBaseWeapon *)system;
	static tObject_0040ce21 marker( "A6 shuttle" );
	field_10 = dynamic_cast<tSFCRadio *>(
		(tVisObject *)fn_004d3232( (long)"ShuttleCommands", (long)"A6_TEMPLATE", g_0091709c, 0, 0 ) );
	field_14 = dynamic_cast<tSFCRadio *>(
		(tVisObject *)fn_004d3232( (long)"mShuttleSlots", (long)"A6_TEMPLATE", g_0091709c, 0, 0 ) );
	if( field_14 )
	{
		fn_004d31b2( (long)"mShuttleTypes", 0 );
		fn_004d3340( "mShuttleTypes" );
		for( int i = 0; i < 8; i++ )
		{
			field_18[i] = dynamic_cast<tFlashShuttle *>( field_14->fn_004bf152( (long)g_0084d1fc[i] ) );
			field_38[i] = dynamic_cast<tFlashShuttle *>( field_14->fn_004bf152( (long)g_0084d21c[i] ) );
			if( field_18[i] )
				field_18[i]->field_18c = field_10;
			if( field_38[i] )
				field_38[i]->field_18c = field_10;
		}
		fn_00492858();
		g_0092df0c = (fn_004bf152_owner *)field_14;
	}
	field_d8 = 0;
}

// The exit destructor of `marker`, which the compiler writes; claimed by its symbol.
// FUNCTION: STARFLEETOP 0x0049283b _$E15

// Fills field_18 and field_38 from the shuttle bay, eight entries each, and keeps the selection on
// the same kind of shuttle.
// HYPOTHESIS: not exact: the original zeroes and stores num0, num2, num3, num1, num4 in that order
// and adds n and num4 first in the sum compared with 8; this build adds n last, and the slots and
// registers of the five follow. All 120 orders of their definitions were built: this one is best,
// the original's own gives 92.89%. How the sum is written changes nothing.
// FUNCTION: STARFLEETOP 0x00492858
void tShuttlePanel::fn_00492858()
{
	int i;
	int n = 0;
	for( i = 0; i < 8; i++ )
	{
		if( field_b8[i] >= 0 )
			n++;
	}
	if( field_d8 != n )
		field_14->fn_004bf1d1();
	field_d8 = n;

	int selected = fn_004d3551( (long)"A6_SHUTTLE", (long)"mShuttleSlots" );
	int kind;
	if( selected <= 0 )
		kind = -1;
	else if( selected < 9 )
	{
		kind = field_58[selected - 1];
		if( kind == field_58[selected - 2] )
		{
			int j = selected - 2;
			do
				j--;
			while( kind == field_58[j] );
		}
	}
	else if( selected < 19 )
		kind = field_98[selected - 9];

	tShuttleBaySystem *bay = (tShuttleBaySystem *)field_04;
	int num2 = 0, num1 = 0, num3 = 0, num4 = 0, num0 = 0;
	n = 0;
	if( bay )
	{
		num0 = bay->vfunction104();
		num2 = bay->vfunction107();
		num3 = bay->vfunction108();
		num1 = bay->vfunction109();
		num4 = bay->vfunction127();
	}
	for( i = 0; i < 8; i++ )
	{
		field_58[i] = -1;
		field_78[i] = -1;
		field_98[i] = -1;
		field_b8[i] = -1;
	}

	// The first entry of each kind.
	int first[9];
	first[5] = 0;
	first[6] = 0;
	first[7] = 0;
	first[8] = 0;
	for( i = 0; i < 4; i++ )
	{
		if( bay && bay->vfunction134( i ) )
		{
			first[5 + i] = n;
			field_78[n] = i;
			field_58[n] = bay->vfunction110( i ) + 4;
			n++;
		}
	}

	if( num0 + num2 + num3 + num1 + num4 + n > 8 )
	{
		int left = 8 - n;
		if( num2 > 0 )
			left--;
		if( num3 > 0 )
			left--;
		if( num1 > 0 )
			left--;
		if( num4 > 0 )
			left--;
		if( num0 > left )
			num0 = left;
		left -= num0;
		if( num2 > 0 )
			left++;
		if( num2 > left )
			num2 = left;
		left -= num2;
		if( num3 > 0 )
			left++;
		if( num3 > left )
			num3 = left;
		left -= num3;
		if( num1 > 0 )
			left++;
		if( num1 > left )
			num1 = left;
		left -= num1;
		if( num4 > 0 )
			left++;
		if( num4 > left )
			num4 = left;
	}

	first[0] = num0 > 0 ? n : 0;
	for( i = 0; i < num0 && n < 8; i++ )
		field_58[n++] = 0;
	first[2] = num2 > 0 ? n : 0;
	for( i = 0; i < num2 && n < 8; i++ )
		field_58[n++] = 2;
	first[3] = num3 > 0 ? n : 0;
	for( i = 0; i < num3 && n < 8; i++ )
		field_58[n++] = 3;
	first[1] = num1 > 0 ? n : 0;
	for( i = 0; i < num1 && n < 8; i++ )
		field_58[n++] = 1;
	for( i = 0; i < num4 && n < 8; i++ )
		field_58[n++] = 4;
	for( ; n < 8; n++ )
		field_58[n] = -1;

	int out = 0;
	for( i = 0; i < 4; i++ )
	{
		if( bay->vfunction116( i ) )
		{
			first[5 + i] = out + 8;
			field_b8[out] = i;
			field_98[out] = bay->vfunction110( i ) + 4;
			out++;
		}
	}
	first[4] = out + 8;
	for( i = 0; i < 32 && out < 8; i++ )
	{
		if( bay->vfunction117( i ) )
		{
			field_b8[out] = i;
			field_98[out] = 0;
			out++;
		}
	}
	if( first[4] == out + 8 )
		first[4] = 0;

	if( field_14 )
	{
		field_14->fn_004bf1d1();
		for( i = 0; i < 8; i++ )
		{
			if( field_18[i] )
			{
				if( field_58[i] >= 0 )
				{
					field_18[i]->vfunction48( (int)g_0084d23c[field_58[i]] );
					if( field_58[i] >= 5 )
						field_18[i]->fn_inline_setItem( bay, field_78[i] + 5 );
					else
						field_18[i]->fn_inline_setItem( bay, field_58[i] );
					field_18[i]->field_180 = 0;
				}
				else
				{
					field_18[i]->vfunction49( true );
					field_18[i]->fn_inline_setItem( 0, field_58[i] );
				}
				field_18[i]->fn_0045f4c2();
			}
			if( field_38[i] )
			{
				if( field_98[i] >= 0 )
				{
					field_38[i]->vfunction48( (int)g_0084d23c[field_98[i]] );
					field_38[i]->fn_inline_setItem( bay, field_98[i] );
					field_38[i]->field_180 = 1;
				}
				else
				{
					field_38[i]->vfunction49( true );
					field_38[i]->fn_inline_setItem( bay, field_98[i] );
				}
				field_38[i]->fn_0045f4c2();
			}
		}
		if( selected > 8 )
		{
			if( field_98[selected - 9] != kind )
				selected = first[kind] + 1;
		}
		else if( selected > 0 )
		{
			if( field_58[selected - 1] != kind )
				selected = first[kind] + 1;
		}
		if( selected > 0 )
			field_14->vfunction41( selected );
	}
}

// FUNCTION: STARFLEETOP 0x0049283c
// FUNCTION: STARFLEETOP 0x00492d04
tShuttlePanel::~tShuttlePanel()
{
	fn_004d3306( (long) "mShuttleCommands" );
	fn_004d3306( (long) "mShuttleSlots" );
	fn_004d3306( (long) "mShuttleTypes" );
	g_0092df0c = 0;
}

// FUNCTION: STARFLEETOP 0x00492d61
void tShuttlePanel::vfunction6()
{
	fn_00492858();
	tEntity *player = g_008e1060.mGetPlayersControledEntity();
	if( !player )
		return;
	int id = player->vfunction12();
	// HYPOTHESIS: the weapon of the shuttle panel is the ship's shuttle bay.
	tShuttleBaySystem *bay = (tShuttleBaySystem *)field_04;
	bool inBay = false;
	if( !bay )
		return;
	int slot;
	for( slot = 0; slot < 4; slot++ )
	{
		if( bay->vfunction114( slot ) == id )
		{
			inBay = true;
			goto found;
		}
	}
	for( slot = 0; slot < 4; slot++ )
	{
		if( bay->vfunction115( slot ) == id )
			goto found;
	}
	return;

found:
	int skipped = 0;
	int n;
	for( n = 0; n < 8; n++ )
	{
		if( inBay )
		{
			if( slot == field_b8[n] && field_98[n] >= 5 )
				break;
		}
		else
		{
			if( slot == field_b8[n] && field_98[n] < 5 )
				break;
			if( field_98[n] >= 5 )
				skipped++;
		}
	}
	int index = n + skipped;
	int selected = fn_004d3551( (long)"A6_SHUTTLE", (long)"mShuttleSlots" ) - 9;
	if( index < 8 && selected != index )
	{
		for( int i = 0; i < 8; i++ )
		{
			// MATCH-ONLY: as tFlashShuttle.cpp, the tFlasher part is reached from field_8, so no
			// null check comes with the base conversion.
			if( i == index )
				((tFlasher *)((char *)&field_38[i]->tFlasher::field_8 - 8))->vfunction2( true );
			else
				((tFlasher *)((char *)&field_38[i]->tFlasher::field_8 - 8))->vfunction2( false );
		}
	}
}

// FUNCTION: STARFLEETOP 0x00492e55
void tShuttlePanel::vfunction5( int *p )
{
	tShuttleBaySystem *bay = (tShuttleBaySystem *)field_04;
	tEntity *player = g_008e1060.mGetPlayersControledEntity();
	switch( *p )
	{
	case 0x100ca:
		{
			int n = fn_004d3551( (long)"A6_SHUTTLE", (long)"mShuttleSlots" );
			if( n > 8 )
			{
				n -= 9;
				int slot = field_b8[n];
				int command = fn_004d3551( (long)"A6_SHUTTLE", (long)"ShuttleCommands" ) - 1;
				if( field_98[n] >= 5 )
					bay->vfunction120( slot, command );
				else
					bay->vfunction121( slot, command );
			}
			else
			{
				int command = fn_004d3551( (long)"A6_SHUTTLE", (long)"ShuttleCommands" ) - 1;
				if( player->vfunction12() == -1 && command != 2 )
				{
					command = 2;
					fn_004d3564( "A6_SHUTTLE", "ShuttleCommands", 2 );
				}
				bay->field_4cc = command;
			}
		}
		break;
	case 0x100c9:
		bay->fn_00450021();
		field_14->fn_004bf1d1();
		break;
	}
}
