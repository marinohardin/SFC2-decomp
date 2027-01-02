// Unit:      unsorted/tState_Namespace_IPandIPX__tState_IPandIPX.cpp
// Functions: 0x00473c84 to 0x00474fab, 19 in op/UNITS.tsv
// Evidence:  class (functions of this class outside every evidenced unit; original file unknown)
// Profile:   game-release (harness/units.json)

#define tvectormath_destructor
#include "Tiger/tvectormath.h"
#include <string>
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
#include "unsorted/tEntityMgr.h"
#include "unsorted/tObject_0092deb4.h"
#include "unsorted/tObject_0090b730.h"
#include "unsorted/C_0060e11e.h"
#include "unsorted/fn_00432f3b_owner.h"
#include "unsorted/fn_00462b0d_elem.h"
#include "unsorted/fn_00465a67_node.h"
#include "unsorted/nStoredProcedureArguments__tGetCharactersRequest.h"

C_0060e11e *fn_0060e11e();
const char *fn_0060e0cf( short aIndex );
void fn_004d32ef( long arg1, long arg2, long arg3 );
void fn_004cbd87( const char *spec, int index, tString &result );
void fn_004cbdae( const char *spec, int index, const char *name, const tString &value, tString &result );
void fn_004cbe85( const char *spec, int index, const char *name, long value, tString &result );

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
// HYPOTHESIS: the name of the state 0x00474887 goes on to when the network is not ready.
extern const char *g_00849208;
// Pointers to the state names "multiplayer" and "CustomizeMultiplayer".
extern const char *g_00849210;
extern const char *g_00849220;
// HYPOTHESIS: a double global at 0x00c7c148 holding the current time.
extern double g_00c7c148;
// HYPOTHESIS: set by 0x00473e87 to have its next call run 0x00474222.
extern bool g_0091083c;
char fn_0046a713();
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

// HYPOTHESIS: a global matrix at 0x009107f8; its name is not known.
// FUNCTION: STARFLEETOP 0x00473c61
// FUNCTION: STARFLEETOP 0x00473c72
tMatrix g_009107f8;

namespace tState_Namespace_IPandIPX
{

// HYPOTHESIS: derives from tGameState, as the other states do; only the slot recovered here is
// declared.
class tState_IPandIPX : public tGameState
{
public:
	virtual bool vfunction2();
	virtual void vfunction3();	// slot 2
	virtual bool vfunction4();
	void fn_00474222();
	// HYPOTHESIS: 0x00474e22 passes 0; 0x00474887 passes the first node of the session list, as an int.
	void fn_0047435f( int param_1 );
	// HYPOTHESIS: takes the index of an entry of the object 0x0060e11e returns.
	void fn_004747b7( int index );
	// An int, not a bool: it goes on to 0x00432cce without a widening; 0x00473e87 passes 0 and 1.
	void fn_00474887( int param_1 );
	void fn_00474e22();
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
	// HYPOTHESIS: two numbers of the selected session's record, which 0x0047435f copies.
	int					field_0xb8;
	int					field_0xbc;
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

// The exit destructor of `marker`, which the compiler writes; claimed by its symbol.
// FUNCTION: STARFLEETOP 0x00473df6 _$E28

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

// The exit destructor of `marker`, which the compiler writes; claimed by its symbol.
// FUNCTION: STARFLEETOP 0x00473e86 _$E30

// The object at 0x008e1060 is the tEntityMgr; the byte cleared at +0x14 is its protected fHost, so
// it is written through the table's view, as in 0x0047685b.
// FUNCTION: STARFLEETOP 0x00473e87
void tState_IPandIPX::vfunction3()
{
	c_0046aa10_message msg;

	if (g_0091083c)
	{
		fn_00474222();
		g_0091083c = false;
	}

	double now = g_00c7c148;
	if (field_0x0c == 0 || now > field_0x0c)
	{
		if ((gNetControl.*NetControlFlag( fn_00434584 ))())
		{
			if (gNetControl.fn_00433eb7())
			{
				((tEntityMgr &) gObject_008e1060).mSetPlayerNumber( gNetControl.fn_00431c79() );
				gObject_008e1060.fField00[0x14] = 0;
				int id = ((tEntityMgr &) gObject_008e1060).mGetNextPlayerID();
				gObject_0092deb4->vfunction10( id, 0, 0 );
				gObject_0092deb4->vfunction6( 5 );
				fn_00469e0c( g_00849210 );
				return;
			}
			tString text( field_0x50.m18 );
			text += ".";
			field_0x50 = text;
		}
		else
			fn_00474887( false );
		field_0x0c = (int)(now + field_0xc0);
	}

	while (fn_0046aa10( &msg ))
	{
		if (field_0xc4)
		{
			switch (msg.id)
			{
			case 0x1000e:
				field_0xc4 = false;
				gNetControl.fn_00431821();
				fn_004d32c4( "CC_A3_ExitGame" );
				fn_00469e0c( "Upsell" );
				return;
			case 0x1000f:
				fn_004d32c4( "CC_A3_ExitGame" );
				field_0xc4 = false;
				break;
			}
		}
		else
		{
			switch (msg.id)
			{
			case 0x10001:
				if (!(gNetControl.*NetControlFlag( fn_00434584 ))())
				{
					static tObject_0040ce21 marker("almost ready");
					fn_00469e0c( g_00849220 );
					return;
				}
				break;
			case 0x10002:
				if (!(gNetControl.*NetControlFlag( fn_00434584 ))())
				{
					static tObject_0040ce21 marker("wait for me");
					tString text( field_0x90 );
					if (text.mStrLen() > 0)
					{
						if (!field_0xc5)
						{
							fn_00474db0( "JoinStatus", 8 );
							return;
						}
						fn_00474db0( "JoinStatus", 0 );
						g_0091083c = true;
						field_0xc0 = 100000;
						return;
					}
					return;
				}
				// falls through
			case 0x202:
				if (msg.m_04 == (int)field_0xc8)
				{
					field_0x134 = field_0xc8->vfunction71();
					field_0xc8->vfunction70( field_0x134 );
					field_0x130 = true;
					fn_00474887( false );
				}
				break;
			case 0x1000c:
				if (!(gNetControl.*NetControlFlag( fn_00434584 ))())
					fn_00474887( true );
				break;
			case 0x10000:
				if (!(gNetControl.*NetControlFlag( fn_00434584 ))())
					gNetControl.fn_00433c46();
				fn_0046a713();
				return;
			case 0x102:
				fn_004d31ed( "CC_A3_ExitGame", 0, 0, 640, 480 );
				field_0xc4 = true;
				break;
			default:
				tGameState::vfunction18( (int *)&msg );
				break;
			}
		}
	}
	fn_00474e22();
}

// The exit destructor of `marker`, which the compiler writes; claimed by its symbol.
// FUNCTION: STARFLEETOP 0x004741ed _$E33

// The exit destructor of `marker`, which the compiler writes; claimed by its symbol.
// FUNCTION: STARFLEETOP 0x004741ee _$E32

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

// The byte cleared at +0x14 is fHost, as in 0x00473e87.
// FUNCTION: STARFLEETOP 0x00474222
void tState_IPandIPX::fn_00474222()
{
	static tObject_0040ce21 marker("I'm not the host!!");

	tString address( field_0x90 );
	if (address.mStrLen() <= 0)
	{
		fn_00474db0( "SessionError", 2 );
		return;
	}
	tString text = field_0x10;
	((fn_00432f3b_owner &) gNetControl).fn_00432f3b( address.mCharStr( 0 ), text.mCharStr( 0 ) );
	int result = gNetControl.fn_00431c7f();
	if (result == 1)
	{
		gNetControl.fn_00431bf8();
		fn_00474db0( "JoinStatus", 1 );
		return;
	}
	if (result == 2)
	{
		gNetControl.fn_00431bf8();
		fn_00474db0( "JoinStatus", 9 );
		return;
	}
	((tEntityMgr &) gObject_008e1060).mSetPlayerNumber( gNetControl.fn_00431c79() );
	gObject_008e1060.fField00[0x14] = 0;
	fn_00469e0c( g_00849210 );
}

// The exit destructor of `marker`, which the compiler writes; claimed by its symbol.
// FUNCTION: STARFLEETOP 0x0047435e _$E35

// It keeps two numbers of the selected session from its record and, once per selection, shows the
// session's settings and its map.
// FUNCTION: STARFLEETOP 0x0047435f
void tState_IPandIPX::fn_0047435f( int param_1 )
{
	field_0xb8 = 0;
	field_0xbc = 0;
	tString address( field_0x90 );
	char *name = 0;
	if (address.mStrLen() > 0)
		name = address.mCharStr( 0 );
	if (!name)
	{
		tString empty( "" );
		field_0x50 = empty;
		return;
	}
	if (!param_1)
	{
		bool ready;
		param_1 = gNetControl.fn_00432cce( &ready, 0 );
		if (!ready)
		{
			gNetControl.fn_00433c46();
			fn_00469e0c( g_00849208 );
			return;
		}
	}
	for (fn_00465a67_node *node = (fn_00465a67_node *)param_1; node; node = node->next)
	{
		if (strcmp( node->name, name ) == 0)
		{
			field_0xb8 = node->field_0xdc;
			field_0xbc = node->field_0xde;
		}
	}
	bool found = gNetControl.fn_00433ca0( &field_0x138, name );
	if (field_0x130 && found && field_0x138.m_0)
	{
		tString text;
		fn_004cbd87( "SessionInfo", 0, text );
		field_0x0d0.fn_0046b731();
		if (fn_0060e0cf( field_0x138.m_0 ))
		{
			C_0060e11e *script = fn_0060e11e();
			if (!script)
				return;
			fn_00462b0d_elem *map = &(*(std::vector<fn_00462b0d_elem> *)script->m_8c)[field_0x138.m_2];
			fn_004747b7( field_0x138.m_2 );
			field_0xc5 = field_0x138.m_8 == (char)gObject_0090b730.fn_0060ca7d();
			tString line;
			if (!field_0xc5)
			{
				fn_004cbd87( "SessionInfo", 6, line );
				text = line;
				text += "\n";
				tString warning;
				fn_004cbd87( "GameVerWarning", field_0x138.m_8 > (char)gObject_0090b730.fn_0060ca7d(), warning );
				text += warning;
				text += "\n";
				text += "\n";
			}
			{
				tString scenario( ((const std::string *)script->m_14)->c_str() );
				fn_004cbdae( "SessionInfo", 1, "scenario", scenario, line );
			}
			if (!field_0xc5)
				text += line;
			else
				text = line;
			text += "\n";
			// MATCH-ONLY: the exe shares the getter 0x0055e877 between classes; here it returns a
			// std::string of the script's element.
			{
				tString name( (const std::string &)((const nStoredProcedureArguments::tGetCharactersRequest *)map)->fn_0055e877() );
				fn_004cbdae( "SessionInfo", 2, "map", name, line );
			}
			text += line;
			text += "\n";
			if (field_0xc5)
				text += "\n";
			fn_004cbe85( "SessionInfo", 3, "speed", field_0x138.m_3, line );
			text += line;
			text += "\n";
			tString era;
			fn_004cbd87( "GameEra", field_0x138.m_4, era );
			fn_004cbdae( "SessionInfo", 4, "tech", era, line );
			text += line;
			text += "\n";
			fn_004cbe85( "SessionInfo", 5, "bpv", field_0x138.m_6, line );
			text += line;
		}
		field_0x50 = text;
		field_0x130 = false;
	}
}

// FUNCTION: STARFLEETOP 0x004747b7
void tState_IPandIPX::fn_004747b7( int index )
{
	C_00472518 &settings = gObject_0090b730.fn_0060c97e();
	settings.m_04 = index;
	gObject_0090b730.fn_0060c883( settings );
	C_0060e11e *object = fn_0060e11e();
	if (!object)
		return;
	tRect area;
	fn_004d32ef( (long)"cMultiplayerMapArea", (long)&area, (long)field_0xcc );
	area.mOffset( field_0x128, field_0x12c );
	tPoint center( (area.left + area.right) / 2, (area.top + area.bottom) / 2 );
	field_0x0d0.fn_0046b6df( &area, (int)&center, (int)&object->m_90[index] );
	field_0x0d0.fn_0046b800( 1 );
}

// It fills the list from the network's sessions, one line each, and restores the selection.
// HYPOTHESIS: the member at +0x14 of the object 0x0060e11e returns is a std::string.
// FUNCTION: STARFLEETOP 0x00474887
void tState_IPandIPX::fn_00474887( int param_1 )
{
	field_0xc8->vfunction51();
	bool ready;
	int sessions = gNetControl.fn_00432cce( &ready, param_1 );
	if (!ready)
	{
		gNetControl.fn_00433c46();
		fn_00469e0c( g_00849208 );
		return;
	}
	tString first;
	tString wanted;
	int selected = -1;
	int count = 0;
	for (fn_00465a67_node *node = (fn_00465a67_node *)sessions; node; node = node->next)
	{
		tString line;
		if (count == 0)
			first = node->name;
		if (count == field_0x134)
			wanted = node->name;
		if (field_0x90 == node->name)
			selected = count;
		fn_00474baa( line, node->name, 0, 0xaf, false );
		if (node->field_0xe0.m_0)
		{
			const char *script = fn_0060e0cf( node->field_0xe0.m_0 );
			if (script)
			{
				C_0060e11e *entry = fn_0060e11e();
				C_00472518 &settings = gObject_0090b730.fn_0060c97e();
				settings.m_04 = node->field_0xe0.m_2;
				gObject_0090b730.fn_0060c883( settings );
				fn_00474baa( line, ((const std::string *)entry->m_14)->c_str(), 0xb9, 0x18b, true );
			}
			tString number;
			short high = node->field_0xde;
			number.mAppendInt32s( high, 1 );
			number += "/";
			short low = node->field_0xdc;
			number.mAppendInt32s( low, 1 );
			fn_00474baa( line, number.mCharStr( 0 ), 0x19f, 0x203, true );
			number = "";
			number.mAppendInt32s( node->field_0xe0.m_3, 1 );
			fn_00474baa( line, number.mCharStr( 0 ), 0x217, 0x244, true );
		}
		fn_00474baa( line, " ", 0x276, 0x276, false );
		if (field_0xc8)
			field_0xc8->vfunction55( &line, -1, 0, -1 );
		++count;
	}
	if (count == 0)
		field_0x0d0.fn_0046b731();
	if (field_0x134 != -1)
	{
		field_0x90 = wanted;
		selected = field_0x134;
		field_0x134 = -1;
	}
	if (selected != -1)
	{
		if (field_0xc8)
			field_0xc8->vfunction70( selected );
	}
	else
	{
		field_0x90 = first;
		field_0x130 = true;
		if (field_0xc8)
			field_0xc8->vfunction70( 0 );
	}
	field_0xc8->vfunction68( true, 0 );
	fn_0047435f( sessions );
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

// FUNCTION: STARFLEETOP 0x00474e22
void tState_IPandIPX::fn_00474e22()
{
	int event;
	while ((event = gNetControl.fn_00431e3c()) != 0)
	{
		switch (event)
		{
		case 2:
			field_0x130 = true;
			fn_0047435f( false );
			break;
		}
	}
}

}

// FUNCTION: STARFLEETOP 0x00474e6f
// FUNCTION: STARFLEETOP 0x00474e63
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

// FUNCTION: STARFLEETOP 0x00474fab ??_GtState_IPandIPX@tState_Namespace_IPandIPX@@UAEPAXI@Z
