//	tState_Namespace_GameBrowser__tState_GameBrowser.cpp: tState_Namespace_GameBrowser::tState_GameBrowser.
// Evidence:  class (RTTI; original file unknown)

#define tvectormath_destructor
#include "Tiger/tvectormath.h"
#include <stdlib.h>
#include <string>
#include <vector>
#include <utility>
#include "unsorted/tListBox_Select.h"
#include "Tiger/tstring.h"
#include "unsorted/tGameState.h"
#include "unsorted/fn_0046b6ac_Object.h"
#include "unsorted/fn_004309ad_Object.h"
#include "unsorted/tNetControl.h"
#include "unsorted/tObject_0092deb4.h"
#include "unsorted/c_0046aa10_msg.h"
#include "unsorted/fn_004D3143.h"

#include "unsorted/tValueI.h"
#include "unsorted/fn_00466399_owner.h"
#include "unsorted/fn_00403d05_String.h"

// HYPOTHESIS: six names at a stride of eight bytes, then two value names.
extern const char *g_00844c64[];
extern const char *g_00844c90[];

#include "Tiger/tstringtag.h"

#include "unsorted/tObject_0040ce21.h"
void fn_004d3306( long arg1 );

// HYPOTHESIS: six pairs. The second column starts at g_00844c64.
extern const char *g_00844c60[];
bool fn_004d31b2( long arg1, long arg2 );
int fn_0046abb9();
int fn_0046abc5();
void fn_0060d7c6();

// HYPOTHESIS: screen name and descriptor, as in tState_IPandIPX.
extern const char *g_00844c34;
extern char g_00844c98[];
// HYPOTHESIS: the text put before the selected game's title, and before its details.
extern char g_008444c0[];
extern char g_00844dd0[];

// HYPOTHESIS: a game's entry in the browser's list, with only the two strings 0x004656cd reads.
class fn_004656cd_Entry
{
public:
	char				fUnknown_00[0x14];
	std::string			field_0x14;
	std::string			field_0x24;
};

// HYPOTHESIS: the object at 0x0096ecf8; 0x0052975b answers the name kept at its +0x14.
extern char g_0096ecf8[];
char* __fastcall fn_0052975b(char* data);
char __fastcall fn_00529741(char* data);
char __fastcall fn_0052974e(char* data);

#include <string.h>
#include "unsorted/tEntityMgr.h"
#include "unsorted/tObject_0090b730.h"
#include "unsorted/fn_00432f3b_owner.h"
#include "unsorted/fn_00534f60_owner.h"
#include "unsorted/C_0060e11e.h"
long __fastcall fn_005e8efa( void* self );
const char *fn_0060e0cf( short aIndex );
void fn_0060de93( char *aRecord );
void *fn_0060df6e();
C_0060e11e *fn_0060e11e();
void fn_004d32ef( long arg1, long arg2, long arg3 );
// HYPOTHESIS: the names of the states 0x00465916 and 0x00465a67 go on to.
extern const char *g_00844c38;
extern const char *g_00844c30;
// HYPOTHESIS: the name of the state 0x004650a0 goes on to for the message 0x10001.
extern const char *g_00844c48;
// HYPOTHESIS: two requests 0x004650a0 serves on its next call: to join the selected game, and to
// select the game whose name 0x0052975b answers.
extern bool g_0090d79c;
extern bool g_0090d79d;
extern double g_00c7c148;	// the current time
char fn_0046a713();
void fn_0046aa58();

// The node of the session list, shared with the unit of 0x00474887.
#include "unsorted/fn_00465a67_node.h"









// HYPOTHESIS: the class has no RTTI and no recovered name; its place among this unit's
// functions and the control name it fills suggest the browser's game details. Only the two
// members 0x004661d4 reads are declared.
// HYPOTHESIS: 0x004661eb, the next function, clears the same byte, so it is a member too.
class fn_004661d4_Object
{
public:
	void fn_00466177( char *name, long index );
	void fn_004661d4();
	void fn_004661eb();

	char				fUnknown_00[0x50];
	tString				field_0x50;
	bool				field_0x78;
};

namespace tState_Namespace_GameBrowser
{

class tState_GameBrowser : public tGameState
{
public:
	void fn_00465f9e();
	virtual bool vfunction2();
	virtual void vfunction3();
	virtual bool vfunction4();
	void fn_0046610d();
	void fn_00464eb2();
	void fn_00464f13( const char *name, int param_2, int param_3, void *entry, int param_5 );
	void fn_00465563();
	// HYPOTHESIS: 0x00465563 calls these two on this object; the return types are not known.
	void fn_004656cd();
	void fn_00465b48( char *name );
	// HYPOTHESIS: 0x004656cd calls it on this object; the return type is not known.
	void fn_00465bf5();
	void fn_004661f0();
	void fn_00465916();
	// HYPOTHESIS: 0x004661f0 passes 0; the argument is the first node of the session list, as an int.
	void fn_00465a67( int param_1 );
	// HYPOTHESIS: the argument goes on to 0x00432cce; the return type is not known.
	void fn_00465d0d( int param_1 );
	// No destructor is declared: 0x00466247 stores no vtable, so it is the implicit one.
	tState_GameBrowser();
	virtual void vfunction6( int param_1 );
	virtual char *vfunction13();
	virtual void vfunction15(c_0046aa10_message *msg);

	// HYPOTHESIS: members not named here are not recovered; the object is of the class whose
	// method 0x0046b995 tState_Skirmish also calls from this slot.
	int					field_0x0c;
	// HYPOTHESIS: 0x00465f9e assigns the value and notifies it, then assigns the string.
	tValueI<tString>	field_0x10;
	tString				field_0x50;
	bool				field_0x78;
	tString				field_0x7c;
	int					field_0xa4;
	int					field_0xa8;
	int					field_0xac;
	bool				field_0xb0;
	bool				field_0xb1;
	// HYPOTHESIS: four lists. Slot 50 clears each here and slot 54 adds text at 0x00464f13.
	tListBox_Select *field_0xb4;
	tListBox_Select *field_0xb8;
	tListBox_Select *field_0xbc;
	tListBox_Select *field_0xc0;
	// HYPOTHESIS: 0x00464f13 appends a pointer and a number (0x00465e59) together.
	// 0x00488e97 erases eight-byte elements, moving the end pointer at +8.
	std::vector< std::pair<void *, int> > field_0xc4;
	const char *		field_0xd4;
	fn_0046b6ac_Object	field_0x0d8;
	int					field_0x130;
	int					field_0x134;
	bool				field_0x138;
	int					field_0x13c;
	fn_004309ad_Object	field_0x140;
};

// HYPOTHESIS: a global tMatrix at 0x0090d758; its name is not known.
// FUNCTION: STARFLEETOP 0x00464d26
// FUNCTION: STARFLEETOP 0x00464d37
tMatrix g_0090d758;

// FUNCTION: STARFLEETOP 0x00464d49
char *tState_GameBrowser::vfunction13()
{
	return "GameBrowser";
}

// FUNCTION: STARFLEETOP 0x00464d4f
bool tState_GameBrowser::vfunction2()
{
	gObject_0092deb4->vfunction6( 5 );
	gNetControl.fn_00431bf8();
	fn_0060d7c6();
	field_0xb0 = false;
	fn_00465f9e();
	field_0xd4 = g_00844c34;
	fn_004d31ed( g_00844c34, 1, g_00844c98, 640, 480 );
	fn_004d31b2( (long)"GameList", (long)g_00844c98 );
	field_0x0c = 0;
	field_0x138 = true;
	field_0xac = 5000000;
	field_0xb1 = false;
	field_0xb4 = (tListBox_Select *)fn_004d3446( 0x10006 );
	field_0xb8 = (tListBox_Select *)fn_004d3446( 0x10007 );
	field_0xbc = (tListBox_Select *)fn_004d3446( 0x10008 );
	field_0xc0 = (tListBox_Select *)fn_004d3446( 0x10009 );
	if (field_0xb4)
		field_0xb4->vfunction68( true, 0 );
	if (field_0xb8)
		field_0xb8->vfunction68( true, 0 );
	if (field_0xbc)
		field_0xbc->vfunction68( true, 0 );
	if (field_0xc0)
		field_0xc0->vfunction68( true, 0 );
	field_0x78 = false;
	field_0x50 = "";
	field_0x7c = "";
	field_0x13c = -1;
	if (gNetControl.fn_00434568())
		fn_004d34c5( 0x10001, true );
	fn_004d3774( 0x1000f );
	return true;
}

// FUNCTION: STARFLEETOP 0x00464eb2
void tState_GameBrowser::fn_00464eb2()
{
	if (field_0xb4)
		field_0xb4->vfunction51();
	if (field_0xb8)
		field_0xb8->vfunction51();
	if (field_0xbc)
		field_0xbc->vfunction51();
	if (field_0xc0)
		field_0xc0->vfunction51();
	field_0xc4.clear();
}

// HYPOTHESIS: a non-virtual member of this class (it lies among its members and uses its offsets).
// It adds one game to the four lists and keeps its entry. The entry's class is not known; only the
// std::string at +0x14 is read.
// MATCH-ONLY: the vector's push_back is reached through a cast to the class its body is claimed on.
// FUNCTION: STARFLEETOP 0x00464f13
void tState_GameBrowser::fn_00464f13( const char *name, int param_2, int param_3, void *entry, int param_5 )
{
	tString text;
	char digits[40];

	if (field_0xb4)
	{
		text = name;
		field_0xb4->vfunction55( &text, -1, 0, -1 );
	}
	if (field_0xb8)
	{
		text = ((const std::string *)((char *)entry + 0x14))->c_str();
		field_0xb8->vfunction55( &text, -1, 0, -1 );
	}
	if (field_0xbc)
	{
		text = _itoa( param_2, digits, 10 );
		field_0xbc->vfunction55( &text, -1, 0, -1 );
	}
	if (field_0xc0)
	{
		text = _itoa( param_3, digits, 10 );
		field_0xc0->vfunction55( &text, -1, 0, -1 );
	}
	std::pair<void *, int> item( entry, param_5 );
	((fn_00466399_owner *)&field_0xc4)->fn_00466399( (int)&item );
}

// FUNCTION: STARFLEETOP 0x0046503a
bool tState_GameBrowser::vfunction4()
{
	static tObject_0040ce21 marker("bye now");

	fn_0046610d();
	fn_004d3306( (long)"GameList" );
	fn_004d32c4( field_0xd4 );
	field_0x0d8.fn_0046b731();
	fn_004d3306( (long)"MapIcons" );
	return true;
}

// The exit destructor of `marker`, which the compiler writes; claimed by its symbol.
// FUNCTION: STARFLEETOP 0x0046509f _$E20

// The last branch of the message 0x202 sets the fourth list from itself and leaves the third
// alone, as the original does.
// FUNCTION: STARFLEETOP 0x004650a0
void tState_GameBrowser::vfunction3()
{
	c_0046aa10_message msg;

	if (g_0090d79c)
	{
		fn_00465916();
		g_0090d79c = false;
	}
	if (g_0090d79d)
	{
		fn_00465563();
		g_0090d79d = false;
	}

	double now = g_00c7c148;
	if (field_0x0c == 0 || now > field_0x0c)
	{
		fn_00465d0d( 0 );
		field_0x0c = (int)(now + field_0xac);
	}

	while (fn_0046aa10( &msg ))
	{
		if (field_0xb0)
		{
			switch (msg.id)
			{
			case 0x10010:
				field_0xb0 = false;
				gNetControl.fn_00431821();
				fn_004d32c4( "CC_A3_ExitGame" );
				fn_00469e0c( "Upsell" );
				return;
			case 0x10011:
				fn_004d32c4( "CC_A3_ExitGame" );
				field_0xb0 = false;
				break;
			}
		}
		else
		{
			switch (msg.id)
			{
			case 0x10001:
				{
					static tObject_0040ce21 marker("almost ready");
					fn_00469e0c( g_00844c48 );
					return;
				}
			case 0x10002:
				{
					static tObject_0040ce21 marker("wait for me");
					tString text( field_0x7c );
					if (text.mStrLen() > 0)
					{
						if (!field_0xb1)
						{
							((fn_004661d4_Object *)this)->fn_00466177( "JoinStatus", 8 );
							return;
						}
						((fn_004661d4_Object *)this)->fn_00466177( "JoinStatus", 0 );
						g_0090d79c = true;
						field_0xac = 200000;
						return;
					}
					return;
				}
			case 0x202:
				if (msg.m_04 == (int)field_0xb4)
				{
					field_0xb8->vfunction70( field_0xb4->vfunction71() );
					field_0xbc->vfunction70( field_0xb4->vfunction71() );
					field_0xc0->vfunction70( field_0xb4->vfunction71() );
					field_0x13c = field_0xb4->vfunction71();
				}
				else if (msg.m_04 == (int)field_0xb8)
				{
					field_0xb4->vfunction70( field_0xb8->vfunction71() );
					field_0xbc->vfunction70( field_0xb8->vfunction71() );
					field_0xc0->vfunction70( field_0xb8->vfunction71() );
					field_0x13c = field_0xb8->vfunction71();
				}
				else if (msg.m_04 == (int)field_0xbc)
				{
					field_0xb4->vfunction70( field_0xbc->vfunction71() );
					field_0xb8->vfunction70( field_0xbc->vfunction71() );
					field_0xc0->vfunction70( field_0xbc->vfunction71() );
					field_0x13c = field_0xbc->vfunction71();
				}
				else if (msg.m_04 == (int)field_0xc0)
				{
					field_0xb4->vfunction70( field_0xc0->vfunction71() );
					field_0xb8->vfunction70( field_0xc0->vfunction71() );
					field_0xc0->vfunction70( field_0xc0->vfunction71() );
					field_0x13c = field_0xc0->vfunction71();
				}
				field_0xb4->fn_0045f4c2();
				field_0xb8->fn_0045f4c2();
				field_0xbc->fn_0045f4c2();
				field_0xc0->fn_0045f4c2();
				((fn_004661d4_Object *)this)->fn_004661eb();
				field_0x138 = true;
				field_0x7c = *(const tString *)field_0xb4->vfunction69();
				fn_00465b48( field_0x7c.mCharStr( 0 ) );
				fn_004656cd();
				break;
			case 0x1000e:
				fn_00465d0d( 1 );
				break;
			case 0x10000:
				if (!gNetControl.fn_00434568())
					gNetControl.fn_00433c46();
				else
				{
					gNetControl.fn_00431821();
					fn_0046aa58();
				}
				fn_0046a713();
				return;
			case 0x102:
				fn_004d31ed( "CC_A3_ExitGame", 0, 0, 640, 480 );
				field_0xb0 = true;
				break;
			default:
				tGameState::vfunction18( (int *)&msg );
				break;
			}
		}
	}
	fn_004661f0();
	if (fn_00529741( g_0096ecf8 ) && fn_0052974e( g_0096ecf8 ))
		fn_00465563();
}

// The exit destructor of `marker`, which the compiler writes; claimed by its symbol.
// FUNCTION: STARFLEETOP 0x00465561 _$E23

// The exit destructor of `marker`, which the compiler writes; claimed by its symbol.
// FUNCTION: STARFLEETOP 0x00465562 _$E22

// HYPOTHESIS: a non-virtual member of this class (it lies among its members and uses its offsets).
// It selects the game whose name 0x0052975b answers, shows it and posts the message 0x10002.
// FUNCTION: STARFLEETOP 0x00465563
void tState_GameBrowser::fn_00465563()
{
	char *name = fn_0052975b( g_0096ecf8 );
	int count = field_0xb4->vfunction45();
	for (int i = 0; i < count; ++i)
	{
		const tString *text = (const tString *)field_0xb4->vfunction57( i );
		bool found;
		{
			tString wanted( name );
			found = text->mStrCmp( wanted ) == 0;
		}
		if (found)
		{
			field_0xb4->vfunction70( i );
			field_0xb8->vfunction70( i );
			field_0xbc->vfunction70( i );
			field_0xc0->vfunction70( i );
			field_0xb4->fn_0045f4c2();
			field_0xb8->fn_0045f4c2();
			field_0xbc->fn_0045f4c2();
			field_0xc0->fn_0045f4c2();
			((fn_004661d4_Object *)this)->fn_004661eb();
			field_0x138 = true;
			field_0x7c = *(const tString *)field_0xb4->vfunction69();
			fn_00465b48( field_0x7c.mCharStr( 0 ) );
			fn_004656cd();
			field_0x0d8.fn_0046b731();
			c_0046aa10_message msg;
			msg.id = 0x10002;
			fn_0046aa2b( &msg );
			break;
		}
	}
}

// HYPOTHESIS: a non-virtual member of this class (it lies among its members and uses its offsets).
// It shows the selected game's title and details, or empties both. The entry's class is not known;
// only the strings at +0x14 and +0x24 are read.
// MATCH-ONLY: the string's find is reached through a cast to the class its body is claimed on.
// FUNCTION: STARFLEETOP 0x004656cd
void tState_GameBrowser::fn_004656cd()
{
	tString text;
	if (field_0xb4->vfunction71() >= 0 && field_0xb4->vfunction71() < field_0xb4->vfunction45())
	{
		const fn_004656cd_Entry *entry = (const fn_004656cd_Entry *)field_0xc4[field_0xb4->vfunction71()].first;
		text = tString( g_008444c0 ) + tString( entry->field_0x14.c_str() );
		fn_004d3179( "GameDetailsTitle", text );
		if (!field_0x78)
		{
			char mark = '<';
			std::string::size_type pos = ((const fn_00403d05_String *)&entry->field_0x24)->fn_00403d05( &mark, 0, 1 );
			if (pos != std::string::npos && pos + 1 < entry->field_0x24.size())
			{
				tString rest( entry->field_0x24.substr( pos + 1, std::string::npos ).c_str() );
				text = tString( g_00844dd0 ) + tString( rest );
			}
			else
				text = "";
			fn_004d3179( "GameDetails", text );
		}
		fn_00465bf5();
	}
	else
	{
		fn_004d3179( "GameDetailsTitle", text );
		fn_004d3179( "GameDetails", text );
	}
}

// FUNCTION: STARFLEETOP 0x004658e3
void tState_GameBrowser::vfunction6( int param_1 )
{
	field_0x0d8.fn_0046b995();
}

// FUNCTION: STARFLEETOP 0x004658f1
void tState_GameBrowser::vfunction15(c_0046aa10_message *msg)
{
	switch (msg->m_04)
	{
	case 0x102:
		fn_004d3774(0x1000f);
		break;
	case 0x103:
		msg->id = 0x102;
		break;
	}
}

// HYPOTHESIS: a non-virtual member of this class (it lies among its members and uses its offsets).
// It joins the selected game. The byte cleared at +0x14 of the entity manager is fHost, as in
// 0x00474222, the same step of tState_IPandIPX.
// FUNCTION: STARFLEETOP 0x00465916
void tState_GameBrowser::fn_00465916()
{
	static tObject_0040ce21 marker("I'm not the host!!");

	tString name( field_0x7c );
	if (name.mStrLen() <= 0)
	{
		((fn_004661d4_Object *)this)->fn_00466177( "SessionError", 2 );
		return;
	}
	tString password = field_0x10;
	((fn_00432f3b_owner &)gNetControl).fn_00432f3b( name.mCharStr( 0 ), password.mCharStr( 0 ) );
	int result = gNetControl.fn_00431c7f();
	if (result == 1)
	{
		gNetControl.fn_00431bf8();
		((fn_004661d4_Object *)this)->fn_00466177( "JoinStatus", 1 );
		return;
	}
	if (result == 2)
	{
		gNetControl.fn_00431bf8();
		((fn_004661d4_Object *)this)->fn_00466177( "JoinStatus", 9 );
		return;
	}
	int player = gNetControl.fn_00431c79();
	// MATCH-ONLY: the pointer keeps the manager's address in a register for the two calls.
	tEntityMgr *manager = (tEntityMgr *)&gObject_008e1060;
	manager->mSetPlayerNumber( player );
	gObject_008e1060.fField00[0x14] = 0;
	int id = fn_005e8efa( manager );
	gObject_0092deb4->vfunction10( id, 0, 0 );
	fn_00469e0c( g_00844c38 );
}

// The exit destructor of `marker`, which the compiler writes; claimed by its symbol.
// FUNCTION: STARFLEETOP 0x00465a66 _$E25

// It keeps two numbers of the selected game from its session's record, then reads its settings.
// FUNCTION: STARFLEETOP 0x00465a67
void tState_GameBrowser::fn_00465a67( int param_1 )
{
	field_0xa4 = 0;
	field_0xa8 = 0;
	tString text( field_0x7c );
	if (text.mStrLen() > 0)
	{
		char *name = text.mCharStr( 0 );
		if (name)
		{
			if (!param_1)
			{
				bool ready;
				param_1 = gNetControl.fn_00432cce( &ready, 0 );
				if (!ready)
				{
					gNetControl.fn_00433c46();
					fn_00469e0c( g_00844c30 );
					return;
				}
			}
			for (fn_00465a67_node *node = (fn_00465a67_node *)param_1; node; node = node->next)
			{
				if (strcmp( node->name, name ) == 0)
				{
					field_0xa4 = node->field_0xdc;
					field_0xa8 = node->field_0xde;
				}
			}
			fn_00465b48( name );
		}
	}
}

// It copies the named session's settings and, once per selection, loads the session's script.
// FUNCTION: STARFLEETOP 0x00465b48
void tState_GameBrowser::fn_00465b48( char *name )
{
	bool found = gNetControl.fn_00433ca0( &field_0x140, name );
	if (field_0x138 && found && field_0x140.m_0)
	{
		field_0x0d8.fn_0046b731();
		const char *script = fn_0060e0cf( field_0x140.m_0 );
		if (script)
		{
			tString text( script );
			fn_0060de93( (char *)&text );
			if (fn_0060df6e())
				field_0xb1 = field_0x140.m_8 == (char)gObject_0090b730.fn_0060ca7d();
		}
		field_0x138 = false;
	}
}

// It shows the selected game's map. HYPOTHESIS: the list keeps the object 0x0060e11e returns with
// the index of one of its entries, as 0x004747b7 of tState_IPandIPX uses them.
// FUNCTION: STARFLEETOP 0x00465bf5
void tState_GameBrowser::fn_00465bf5()
{
	if (field_0xb4->vfunction71() >= 0 && (unsigned int)field_0xb4->vfunction71() < (unsigned int)field_0xb4->vfunction45())
	{
		std::pair<void *, int> &item = field_0xc4[field_0xb4->vfunction71()];
		C_00472518 &settings = gObject_0090b730.fn_0060c97e();
		settings.m_04 = item.second;
		gObject_0090b730.fn_0060c883( settings );
		tRect area;
		fn_004d32ef( (long)"cGameBrowserMapArea", (long)&area, (long)field_0xd4 );
		area.mOffset( field_0x130, field_0x134 );
		tPoint center( (area.left + area.right) / 2, (area.top + area.bottom) / 2 );
		field_0x0d8.fn_0046b6df( &area, (int)&center, (int)&((C_0060e11e *)item.first)->m_90[item.second] );
		field_0x0d8.fn_0046b800( 1 );
	}
}

// It fills the lists from the network's sessions and restores the selection.
// FUNCTION: STARFLEETOP 0x00465d0d
void tState_GameBrowser::fn_00465d0d( int param_1 )
{
	fn_00464eb2();
	bool ready;
	int sessions = gNetControl.fn_00432cce( &ready, param_1 );
	if (!ready)
	{
		gNetControl.fn_00433c46();
		fn_00469e0c( g_00844c30 );
		return;
	}
	tString first;
	tString wanted;
	int selected = -1;
	int count = 0;
	for (fn_00465a67_node *node = (fn_00465a67_node *)sessions; node; node = node->next)
	{
		tString unused;
		if (count == 0)
			first = node->name;
		if (count == field_0x13c)
			wanted = node->name;
		if (field_0x7c == node->name)
			selected = count;
		if (node->field_0xe0.m_0)
		{
			const char *script = fn_0060e0cf( node->field_0xe0.m_0 );
			if (script)
			{
				tString text( script );
				fn_0060de93( (char *)&text );
				if (fn_0060df6e())
				{
					C_00472518 &settings = gObject_0090b730.fn_0060c97e();
					settings.m_04 = node->field_0xe0.m_2;
					gObject_0090b730.fn_0060c883( settings );
					g_00c2f468.fn_005352b7( false, false );
				}
				C_0060e11e *entry = fn_0060e11e();
				short number = node->field_0xdc;
				fn_00464f13( node->name, number, node->field_0xe0.m_3, entry, node->field_0xe0.m_2 );
			}
		}
		++count;
	}
	if (count == 0)
		field_0x0d8.fn_0046b731();
	if (field_0x13c != -1)
	{
		field_0x7c = wanted;
		selected = field_0x13c;
		field_0x13c = -1;
	}
	if (selected != -1)
	{
		field_0xb8->vfunction70( selected );
		field_0xbc->vfunction70( selected );
		field_0xc0->vfunction70( selected );
		field_0xb4->vfunction70( selected );
	}
	else
	{
		field_0x7c = first;
		field_0x138 = true;
		field_0xb8->vfunction70( 0 );
		field_0xbc->vfunction70( 0 );
		field_0xc0->vfunction70( 0 );
		field_0xb4->vfunction70( 0 );
	}
	fn_00465a67( sessions );
	fn_004656cd();
}

// HYPOTHESIS: 0x00464d4f passes the state. The tValueI constructors here build the two
// allocated values, not the receiver (the screen offsets are at +0x130 and +0x134).
// FUNCTION: STARFLEETOP 0x00465f9e
void tState_GameBrowser::fn_00465f9e()
{
	for (const char **p = g_00844c60; (int)p < (int)(g_00844c60 + 12); p += 2)
		fn_004d35e3( p[0], p[1], 0 );

	field_0x10 = tString( "" );
	field_0x50 = tString( "" );
	fn_004d35ac( &field_0x10, g_00844c90[1] );
	fn_004d35ac( new tValueI<tString>, "GameDetailsTitle" );
	fn_004d35ac( new tValueI<tString>, "GameDetails" );
	fn_004d31b2( (long)"MapIcons", 0 );
	fn_004d3340( "MapIcons" );
	field_0x130 = (fn_0046abb9() - 640) / 2;
	field_0x134 = (fn_0046abc5() - 480) / 2;
}

// HYPOTHESIS: the browser releases the value objects it registered at 0x00465f9e.
// FUNCTION: STARFLEETOP 0x0046610d
void tState_GameBrowser::fn_0046610d()
{
	const char **p;
	for (p = g_00844c64; (int)p < (int)(g_00844c64 + 12); p += 2)
		fn_004d35fa( *p );
	for (p = g_00844c90; (int)p < (int)(g_00844c90 + 2); ++p)
		fn_004d35bf( *p, false );
	delete fn_004d35bf( "GameDetailsTitle", false );
	delete fn_004d35bf( "GameDetails", false );
}

}	// namespace tState_Namespace_GameBrowser

// HYPOTHESIS: the same receiver, by the string and flag the call to 0x004661d4 reads.
// FUNCTION: STARFLEETOP 0x00466177
void fn_004661d4_Object::fn_00466177( char *name, long index )
{
	tStringGroupTag *tag = new tStringGroupTag( name );
	field_0x50 = tag->mGetString( index );
	field_0x78 = true;
	fn_004661d4();
}

// FUNCTION: STARFLEETOP 0x004661d4
void fn_004661d4_Object::fn_004661d4()
{
	if (field_0x78)
	{
		fn_004d3179("GameDetails", field_0x50);
	}
}

// FUNCTION: STARFLEETOP 0x004661eb
void fn_004661d4_Object::fn_004661eb()
{
	field_0x78 = false;
}

namespace tState_Namespace_GameBrowser
{

// HYPOTHESIS: a member of this class, from its place among these functions and its store at 0x138.
// FUNCTION: STARFLEETOP 0x004661f0
void tState_GameBrowser::fn_004661f0()
{
	int state;
	while ((state = gNetControl.fn_00431e3c()) != 0)
	{
		switch (state)
		{
		case 2:
			field_0x138 = true;
			fn_00465a67( 0 );
			break;
		}
	}
}

}	// namespace tState_Namespace_GameBrowser

// FUNCTION: STARFLEETOP 0x0046623d
// FUNCTION: STARFLEETOP 0x00466231
// FUNCTION: STARFLEETOP 0x00466227
tState_Namespace_GameBrowser::tState_GameBrowser g_0090d600;

// The implicit destructor, which the compiler emits in this unit.
// FUNCTION: STARFLEETOP 0x00466247 ??1tState_GameBrowser@tState_Namespace_GameBrowser@@UAE@XZ

namespace tState_Namespace_GameBrowser
{

// FUNCTION: STARFLEETOP 0x004662cf
tState_GameBrowser::tState_GameBrowser()
{
}

}	// namespace tState_Namespace_GameBrowser

// FUNCTION: STARFLEETOP 0x00466377 ??_GtState_GameBrowser@tState_Namespace_GameBrowser@@UAEPAXI@Z
