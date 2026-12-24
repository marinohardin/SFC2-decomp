// Unit:      unsorted/tState_Namespace_IPandIPX__tState_IPandIPX.cpp
// Functions: 0x00473c84 to 0x00474fab, 19 in op/UNITS.tsv
// Evidence:  class (functions of this class outside every evidenced unit; original file unknown)
// Profile:   game-release (harness/units.json)

#include "Tiger/tstring.h"
#include "unsorted/tListBox_Select.h"
#include "Tiger/tstringtag.h"
#include "unsorted/tValueI.h"
#include "unsorted/c_0046aa10_msg.h"
#include "unsorted/fn_004D3143.h"
#include "unsorted/tGameState.h"
#include "unsorted/fn_0046b6ac_Object.h"
#include "unsorted/fn_004309ad_Object.h"
#include "unsorted/tNetControl.h"

// HYPOTHESIS: six pairs of control names and two value names.
extern const char *g_00849238[];
extern const char *g_00849268[];
bool fn_004d31b2( long arg1, long arg2 );
int fn_0046abb9();
int fn_0046abc5();

#include "unsorted/tObject_0040ce21.h"
void fn_004d3306( long arg1 );

// HYPOTHESIS: screen name and descriptor, as in tState_GameConnections.
extern const char *g_0084920c;
extern char g_00849270[];
// Reads a global flag, declared as a free function by tState_Tactical.
bool fn_00434584();

// MATCH-ONLY: 0x00434584 is claimed as a free function that takes nothing; vfunction2 (0x00473c8a)
// calls it as a member of the network control object, whose address it loads.
typedef bool (tNetControl::*tNetControlFlag)();
inline tNetControlFlag NetControlFlag( bool (*function)() )
{
	union
	{
		bool (*function)();
		tNetControlFlag member;
	} flag;
	flag.function = function;
	return flag.member;
}

namespace tState_Namespace_IPandIPX
{

// HYPOTHESIS: derives from tGameState, as the other states do; only the slot recovered here is
// declared.
class tState_IPandIPX : public tGameState
{
public:
	virtual bool vfunction2();
	virtual bool vfunction4();
	void fn_00474baa( tString &line, const char *text, int start, int end, bool center );
	void fn_00474cb0();
	void fn_00474db0( char *name, long index );
	tState_IPandIPX();
	// No destructor is declared: 0x00474e79 stores no vftable, so the compiler generated it.
	virtual void vfunction6( int param_1 );	// slot 5
	virtual char *vfunction13();	// slot 12
	virtual void vfunction15( c_0046aa10_message *param_1 );	// slot 14

	// HYPOTHESIS: members not named here are not recovered; the object at 0xd0 is of the class
	// whose method 0x0046b995 tState_Skirmish also calls from this slot.
	int					field_0x0c;
	// HYPOTHESIS: assigned and bound like the next value.
	tValueI<tString>	field_0x10;
	// HYPOTHESIS: the string at +0x68 and the notification at +0x50 identify a value.
	tValueI<tString>	field_0x50;
	// HYPOTHESIS: the string assigned "" in vfunction2, followed by a gap and the timer.
	tString				field_0x90;
	char				fUnknown_00b8[8];
	int					field_0xc0;
	bool				field_0xc4;
	bool				field_0xc5;
	char				fUnknown_00c6[2];
	// HYPOTHESIS: a selectable list by the width call here and the selection in 0x00474887.
	tListBox_Select		*field_0xc8;
	const char *		field_0xcc;
	fn_0046b6ac_Object	field_0x0d0;
	int					field_0x128;
	int					field_0x12c;
	bool				field_0x130;
	char				fUnknown_0131[3];
	int					field_0x134;
	fn_004309ad_Object	field_0x138;
};

// HYPOTHESIS: returns the state's name.
// FUNCTION: STARFLEETOP 0x00473c84
char *tState_IPandIPX::vfunction13()
{
	return "IPandIPX";
}

// FUNCTION: STARFLEETOP 0x00473c8a
bool tState_IPandIPX::vfunction2()
{
	static tObject_0040ce21 marker("who wants play");

	field_0xc4 = false;
	fn_00474cb0();
	field_0xc8 = 0;
	field_0xcc = g_0084920c;
	fn_004d31ed( g_0084920c, 1, g_00849270, 640, 480 );
	field_0xc5 = false;
	field_0x0c = 0;
	field_0x130 = true;
	field_0xc0 = 500000;
	field_0xc8 = (tListBox_Select *)fn_004d3446( 0x10004 );
	{
		tString text( "" );
		field_0x50 = text;
	}
	field_0x90 = "";
	field_0x134 = -1;
	fn_004d3774( 0x1000d );
	if ((gNetControl.*NetControlFlag( fn_00434584 ))())
	{
		fn_00474db0( "JoinStatus", 6 );
		tString text( field_0x50.m18 );
		text += "\n";
		field_0x50 = text;
	}
	return true;
}

// FUNCTION: STARFLEETOP 0x00473df7
bool tState_IPandIPX::vfunction4()
{
	static tObject_0040ce21 marker("bye now");

	const char **p;
	for (p = g_00849238 + 1; (int)p < (int)(g_00849238 + 13); p += 2)
		fn_004d35fa( *p );
	for (p = g_00849268; (int)p < (int)(g_00849268 + 2); ++p)
		fn_004d35bf( *p, false );
	fn_004d32c4( field_0xcc );
	field_0x0d0.fn_0046b731();
	fn_004d3306( (long)"MapIcons" );
	field_0xc8 = 0;
	return true;
}

// FUNCTION: STARFLEETOP 0x004741ef
void tState_IPandIPX::vfunction6( int param_1 )
{
	field_0x0d0.fn_0046b995();
}

// FUNCTION: STARFLEETOP 0x004741fd
void tState_IPandIPX::vfunction15( c_0046aa10_message *param_1 )
{
	switch (param_1->m_04)
	{
	case 0x103:
		param_1->id = 0x102;
		break;
	case 0x102:
		fn_004d3774(0x1000d);
		break;
	}
}

// HYPOTHESIS: 0x00474887 builds one list entry by calling this once per column.
// FUNCTION: STARFLEETOP 0x00474baa
void tState_IPandIPX::fn_00474baa( tString &line, const char *text, int start, int end, bool center )
{
	if (field_0xc8)
	{
		while (field_0xc8->vfunction53( line.mWideStr() ) < start)
			line += " ";
		if (center)
		{
			tString value( text );
			int width = field_0xc8->vfunction53( value.mWideStr() );
			int space = end - start;
			int pos = (space - width) / 2 + start;
			while (field_0xc8->vfunction53( line.mWideStr() ) < pos)
				line += " ";
		}
		line += text;
	}
}

// HYPOTHESIS: a state member by the call from 0x00473c8a and the value at +0x50.
// FUNCTION: STARFLEETOP 0x00474cb0
void tState_IPandIPX::fn_00474cb0()
{
	for (const char **p = g_00849238; (int)p < (int)(g_00849238 + 12); p += 2)
		fn_004d35e3( p[0], p[1], 0 );

	field_0x10 = tString( "" );
	field_0x50 = tString( "" );
	fn_004d35ac( &field_0x50, g_00849268[0] );
	fn_004d35ac( &field_0x10, g_00849268[1] );
	fn_004d31b2( (long)"MapIcons", 0 );
	fn_004d3340( "MapIcons" );
	field_0x128 = (fn_0046abb9() - 640) / 2;
	field_0x12c = (fn_0046abc5() - 480) / 2;
}

// HYPOTHESIS: a state member by the calls from 0x00473c8a and 0x00473e87.
// FUNCTION: STARFLEETOP 0x00474db0
void tState_IPandIPX::fn_00474db0( char *name, long index )
{
	tStringGroupTag *tag = new tStringGroupTag( name );
	field_0x50 = tag->mGetString( index );
	if (tag)
		delete tag;
}

}

// FUNCTION: STARFLEETOP 0x00474e59
tState_Namespace_IPandIPX::tState_IPandIPX g_009106a8;

// FUNCTION: STARFLEETOP 0x00474e79 ??1tState_IPandIPX@tState_Namespace_IPandIPX@@UAE@XZ

namespace tState_Namespace_IPandIPX
{

// FUNCTION: STARFLEETOP 0x00474f0b
tState_IPandIPX::tState_IPandIPX()
{
}

}
