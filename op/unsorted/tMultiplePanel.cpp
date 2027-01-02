// Unit:      unsorted/tMultiplePanel.cpp
// Functions: 0x0049367a to 0x00493891, 5 in op/UNITS.tsv
// Evidence:  class (functions of this class outside every evidenced unit; original file unknown)
// Profile:   game-release (harness/units.json)

#include "unsorted/tMultiplePanel.h"
#include "unsorted/fn_004D3143.h"
#include "unsorted/tBaseWeapon.h"
#include "unsorted/tEntityMgr.h"
#include "unsorted/tObject_0040ce21.h"
#include "unsorted/tPlayerShadow.h"

// HYPOTHESIS: points at "A6_MULTIPLE", the panel's name.
extern const char *g_0084d1c0;
// HYPOTHESIS: the player object (tActualPlayer, through its base's vfunction10).
extern tPlayerShadow *g_00917cdc;
extern tEntityMgr g_008e1060;

// HYPOTHESIS: whether the weapon's type is one of 8 to 14.
inline bool IsPhaser( tBaseWeapon *weapon )
{
	return weapon->fWeaponType >= 8 && weapon->fWeaponType <= 14;
}

// HYPOTHESIS: the entity is a ship; slot 57 of the object at 0xad4 gives its weapon table.
// FUNCTION: STARFLEETOP 0x0049367a
tMultiplePanel::tMultiplePanel()
{
	field_08 = g_0084d1c0;
	field_04 = 0;
	g_00917cdc->vfunction10();
	tObject_0042496f *ship = (tObject_0042496f *)g_008e1060.mGetPlayersControledEntity();
	if( ship )
	{
		field_0c = (tBaseWeapon **)ship->field_0xad4->vfunction58();
		static tObject_0040ce21 marker( "A6 multiple" );
	}
}

// The exit destructor of `marker`, which the compiler writes; claimed by its symbol.
// FUNCTION: STARFLEETOP 0x00493709 _$E3

// FUNCTION: STARFLEETOP 0x0049370a ??_GtMultiplePanel@@UAEPAXI@Z

// FUNCTION: STARFLEETOP 0x00493726
void tMultiplePanel::vfunction8()
{
	bool first = true;
	int mode = -1;
	int heavy = -1;
	int phaser = -1;
	tBaseWeapon *weapon = 0;
	while( ( weapon = vfunction9( (int)weapon ) ) != 0 && mode < 3 )
	{
		if( !IsPhaser( weapon ) && weapon->fWeaponType < 0x30 )
		{
			// HYPOTHESIS: 0 offline, 1 online, 2 overloaded (a mode of 1 or 8).
			int state = weapon->vfunction64() ?
				( weapon->vfunction66() == 1 || weapon->vfunction66() == 8 ? 2 : 1 ) : 0;
			if( state != heavy )
			{
				if( first )
				{
					heavy = state;
					first = false;
				}
				else
					heavy = -1;
			}
		}
		else if( IsPhaser( weapon ) )
		{
			// HYPOTHESIS: 0 offline, 1 online, 2 overloaded (a mode of 1 or 8).
			int state = weapon->vfunction64() ?
				( weapon->vfunction66() == 1 || weapon->vfunction66() == 8 ? 2 : 1 ) : 0;
			if( state != phaser && phaser != 2 )
			{
				if( first )
				{
					phaser = state;
					first = false;
				}
				else
					phaser = -1;
			}
		}
		if( heavy != phaser )
		{
			if( ( phaser == 1 && heavy == 2 ) || phaser == -1 )
				phaser = heavy;
		}
		else
			mode = heavy;
	}
	fn_004d3564( "A6_MULTIPLE", "MultiRadio", mode + 1 );
}

// FUNCTION: STARFLEETOP 0x00493855
tBaseWeapon *tMultiplePanel::vfunction9( int n )
{
	if( n == 0 )
		field_10 = 0;
	tBaseWeapon *weapon = 0;
	while( field_10 < 0x19 && !weapon )
	{
		tBaseWeapon *next = field_0c[field_10];
		// HYPOTHESIS: the byte at +0x136 picks the weapons the panel steps through.
		if( next && next->pad_136[0] )
			weapon = next;
		field_10++;
	}
	return weapon;
}

// FUNCTION: STARFLEETOP 0x00493891
void tMultiplePanel::vfunction5( int *p )
{
	if( *p != 0x100a5 )
		return;
	int sound = 0;
	switch( fn_004d3551( (long)"A6_MULTIPLE", (long)"MultiRadio" ) )
	{
	case 1:
	{
		tBaseWeapon *weapon = 0;
		while( ( weapon = vfunction9( (int)weapon ) ) != 0 )
		{
			weapon->vfunction63();
		}
		static tObject_0040ce21 marker( "A6 multiple offline" );
		break;
	}
	case 2:
	{
		tBaseWeapon *weapon = 0;
		while( ( weapon = vfunction9( (int)weapon ) ) != 0 )
		{
			if( sound < 2 )
				sound = IsPhaser( weapon ) ? 1 : 2;
			weapon->vfunction62();
			weapon->vfunction65( 0 );
		}
		static tObject_0040ce21 marker( "A6 multiple online" );
		break;
	}
	case 3:
	{
		tBaseWeapon *weapon = 0;
		while( ( weapon = vfunction9( (int)weapon ) ) != 0 )
		{
			if( sound < 2 )
				sound = IsPhaser( weapon ) ? 1 : 2;
			weapon->vfunction62();
			weapon->vfunction65( 1 );
		}
		static tObject_0040ce21 marker( "A6 multiple overload" );
		break;
	}
	}
	if( sound > 0 )
		vfunction2( sound );
	vfunction8();
}

// The exit destructor of `marker`, which the compiler writes; claimed by its symbol.
// FUNCTION: STARFLEETOP 0x00493a21 _$E7

// The exit destructor of `marker`, which the compiler writes; claimed by its symbol.
// FUNCTION: STARFLEETOP 0x00493a22 _$E6

// The exit destructor of `marker`, which the compiler writes; claimed by its symbol.
// FUNCTION: STARFLEETOP 0x00493a23 _$E5
