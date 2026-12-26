// Unit:      unsorted/fn_00482BC2.cpp
// Functions: 0x00482bc2 to 0x00482fd6, 18 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)

#include <map>
#include "Tiger/tstring.h"
#include "unsorted/tConnector.h"
#include "unsorted/tValueI.h"
#include "unsorted/tSkirmConnector.h"
#include "unsorted/tObject_0092deb4.h"
#include "unsorted/tState_Skirmish.h"

class tEventAction;

// MATCH-ONLY: the library member claimed at 0x004832eb, by a name of its own: named as the library's, VC6 would emit a second copy here.
struct fn_004832eb_owner { tEventAction * & fn_004832eb( const tString & _Kv ); };

// HYPOTHESIS: a connector with two sets of three values; its original class is not known.
class fn_00482bc2_object : public tConnector
{
public:
	void fn_00482bc2();

	tValueI<tString> field_28[3];
	tValueI<tString> field_e8[3];
};

// HYPOTHESIS: two tables of three value names.
extern const char *g_0084abe0[3];
extern const char *g_0084abec[3];

// FUNCTION: STARFLEETOP 0x00482bc2
void fn_00482bc2_object::fn_00482bc2()
{
	for (int i = 0; i < 3; i++)
	{
		fn_00482c00( &field_28[i], g_0084abe0[i] );
		fn_00482c00( &field_e8[i], g_0084abec[i] );
	}
}

// HYPOTHESIS: the container at +0x4 is a map from names to values; its code is folded with the
// map of tEventAction pointers, whose operator[] the call names.
// FUNCTION: STARFLEETOP 0x00482c00
void tConnector::fn_00482c00( tValueBase *aValue, const char *aName )
{
	tString name( aName );
	((fn_004832eb_owner *)m04)->fn_004832eb( name ) = (tEventAction *)aValue;
}

// HYPOTHESIS: sets the default ships: one per player ship for team 0, one for team 1, none elsewhere.
// FUNCTION: STARFLEETOP 0x00482c4b
void tSkirmConnector::fn_00482c4b()
{
	for (int team = 0; team < 6; team++)
	{
		for (int slot = 0; slot < 3; slot++)
		{
			if (slot < (unsigned int)gObject_0092deb4->vfunction9() && team == 0)
			{
				field_1c0[slot] = "F-CA";
				field_490[slot] = 3;
				field_520[slot] = true;
				field_4d8[slot] = 0;
			}
			else if (slot == 0 && team == 1)
			{
				field_1c0[3] = "K-D7";
				field_490[3] = 3;
				field_520[3] = true;
				field_4d8[3] = 1;
			}
			else
			{
				field_1c0[team * 3 + slot] = "";
				field_490[team * 3 + slot] = -1;
				field_520[team * 3 + slot] = false;
				field_4d8[team * 3 + slot] = 0;
			}
		}
		field_1a8[team] = team;
	}
	fn_00483190( 1 );
	fn_00482d36();
}

// HYPOTHESIS: saves the names, numbers and flags that 0x00482d9a restores.
// FUNCTION: STARFLEETOP 0x00482d36
void tSkirmConnector::fn_00482d36()
{
	for (int team = 0; team < 6; team++)
	{
		for (int slot = 0; slot < 3; slot++)
		{
			field_1614[team * 3 + slot] = field_1c0[team * 3 + slot];
			field_18e4[team * 3 + slot] = field_490[team * 3 + slot];
			field_192c[team * 3 + slot] = field_520[team * 3 + slot];
		}
	}
}

// FUNCTION: STARFLEETOP 0x00482d9a
void tSkirmConnector::fn_00482d9a()
{
	for (int team = 0; team < 6; team++)
	{
		for (int slot = 0; slot < 3; slot++)
		{
			field_1c0[team * 3 + slot] = field_1614[team * 3 + slot];
			field_490[team * 3 + slot] = field_18e4[team * 3 + slot];
			field_520[team * 3 + slot] = field_192c[team * 3 + slot];
		}
		if (team != 0)
			fn_00483190( team );
		else
			fn_004831f7();
	}
}

// HYPOTHESIS: sets a team's ship name.
// FUNCTION: STARFLEETOP 0x00482e2a
void tSkirmConnector::fn_00482e2a( int team, char slot, tString name )
{
	field_1c0[team * 3 + slot] = name;
}

// HYPOTHESIS: the object callers know as fn_00482eef_Object, and the one the setter at 0x00482ed3
// is declared on as tState_Skirmish, has this connector's layout.
// FUNCTION: STARFLEETOP 0x00482e71
tString fn_00482eef_Object::fn_00482e71( int a, int b )
{
	return ((tSkirmConnector *)this)->field_1c0[a * 3 + (char)b];
}

// FUNCTION: STARFLEETOP 0x00482e9f
void tSkirmConnector::fn_00482e9f( int team, char slot, int value )
{
	field_490[team * 3 + slot] = value;
}

// FUNCTION: STARFLEETOP 0x00482ebb
long fn_00482eef_Object::fn_00482ebb( int a, char b )
{
	return ((tSkirmConnector *)this)->field_490[a * 3 + b];
}

// FUNCTION: STARFLEETOP 0x00482ed3
void tState_Skirmish::fn_00482ed3( int a, int b, int c )
{
	((tSkirmConnector *)this)->field_4d8[a * 3 + (char)b] = c;
}

// FUNCTION: STARFLEETOP 0x00482eef
long fn_00482eef_Object::fn_00482eef( int a, int b )
{
	return ((tSkirmConnector *)this)->field_4d8[a * 3 + (char)b];
}

// FUNCTION: STARFLEETOP 0x00482f07
void tSkirmConnector::fn_00482f07( int team, char slot, bool value )
{
	field_520[team * 3 + slot] = value;
}

// FUNCTION: STARFLEETOP 0x00482f23
bool fn_00482eef_Object::fn_00482f23( int a, int b )
{
	return ((tSkirmConnector *)this)->field_520[a * 3 + (char)b];
}

// FUNCTION: STARFLEETOP 0x00482f3b
void tSkirmConnector::fn_00482f3b( int team, char slot, tShipSystemMask mask )
{
	field_534[team * 3 + slot] = mask;
}

// FUNCTION: STARFLEETOP 0x00482f85
tShipSystemMask fn_00482eef_Object::fn_00482f85( int a, int b )
{
	return ((tSkirmConnector *)this)->field_534[a * 3 + (char)b];
}

// HYPOTHESIS: the class is taken from the unit and the offset of field_1a8.
// FUNCTION: STARFLEETOP 0x00482fb6
void tSkirmConnector::fn_00482fb6( int index, int value )
{
	field_1a8[index] = value;
}

// HYPOTHESIS: the class is taken from the unit and the offset of field_1a8.
// FUNCTION: STARFLEETOP 0x00482fc8
int tSkirmConnector::fn_00482fc8( int index )
{
	return field_1a8[index];
}

// HYPOTHESIS: clears a team's ship.
// FUNCTION: STARFLEETOP 0x00482fd6
void tSkirmConnector::fn_00482fd6( int team, int slot )
{
	field_1c0[team * 3 + slot] = "";
	field_490[team * 3 + slot] = 3;
	field_520[team * 3 + slot] = false;
	field_4d8[team * 3 + slot] = -2;
}
