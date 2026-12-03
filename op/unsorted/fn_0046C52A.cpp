// Unit:      unsorted/fn_0046C52A.cpp
// Functions: 0x0046c52a to 0x0046c678, 4 in op/UNITS.tsv
// Evidence:  marker (functions with no unit or class evidence from an object start the exe shows; original file unknown)
// Profile:   game-release (harness/units.json)

#include "Tiger/tstring.h"
#include "unsorted/fn_004D3143.h"
#include "unsorted/tValueBase.h"
#include "unsorted/tValueI.h"

// HYPOTHESIS: the tables are pairs of a control name and its group (4 entries at 0x00846d98),
// and the names string values are bound to (38 entries at 0x00846db8).
extern const char *g_00846d98[4][2];
extern const char *g_00846db8[38];

// HYPOTHESIS: an unidentified class; its member function 0x0046c5c5 keeps a name at +0x4 and
// binds a new string value to it.
class fn_0046c5c5_Object
{
public:
	void fn_0046c5c5( const char *name );
	void fn_0046c678();

	char				pad00[0x04];
	const char			*m04;
};

// HYPOTHESIS: an unidentified class holding the object above at +0xc.
class fn_0046c52a_Object
{
public:
	void fn_0046c52a();
	void fn_0046c62a();

	char				pad00[0x0c];
	fn_0046c5c5_Object	m0c;
};

// FUNCTION: STARFLEETOP 0x0046c52a
void fn_0046c52a_Object::fn_0046c52a()
{
	int i;

	for ( i = 0; i < 4; i++ )
		fn_004d35e3( g_00846d98[i][0], g_00846d98[i][1], 0 );

	for ( i = 0; i < 38; i++ )
		fn_004d35ac( new tValueI<tString>, g_00846db8[i] );

	m0c.fn_0046c5c5( "MD_Bank" );
}

// FUNCTION: STARFLEETOP 0x0046c5c5
void fn_0046c5c5_Object::fn_0046c5c5( const char *name )
{
	m04 = name;
	fn_004d35ac( new tValueI<tString>, m04 );
}

// HYPOTHESIS: the counterpart of 0x0046c52a: it drops the control groups and unbinds the values.
// FUNCTION: STARFLEETOP 0x0046c62a
void fn_0046c52a_Object::fn_0046c62a()
{
	int i;

	for ( i = 0; i < 4; i++ )
		fn_004d35fa( g_00846d98[i][1] );

	for ( i = 0; i < 38; i++ )
		delete fn_004d35bf( g_00846db8[i], false );

	m0c.fn_0046c678();
}

// HYPOTHESIS: a member of the class of 0x0046c5c5: it unbinds the name kept at +0x4 and deletes
// the value object. 0x0046c62a calls it with the member at +0xc and does not turn that last call
// into a jump, as it would for a free __fastcall function.
// FUNCTION: STARFLEETOP 0x0046c678
void fn_0046c5c5_Object::fn_0046c678()
{
	delete fn_004d35bf( m04, false );
}
