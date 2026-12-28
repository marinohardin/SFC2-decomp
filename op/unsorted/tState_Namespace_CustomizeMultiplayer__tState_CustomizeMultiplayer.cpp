//	tState_Namespace_CustomizeMultiplayer__tState_CustomizeMultiplayer.cpp: tState_Namespace_CustomizeMultiplayer::tState_CustomizeMultiplayer.
// Evidence:  class (RTTI; original file unknown)

#include <string>

#include "unsorted/tGameState.h"
#include "unsorted/tNetControl.h"
#include "unsorted/tObject_0090b730.h"
#include "unsorted/fn_004309ad_Object.h"
#include "unsorted/fn_0046b6ac_Object.h"
#include "unsorted/fn_005d97a8_object.h"
#include "unsorted/fn_004D3143.h"
#include "unsorted/c_0046aa10_msg.h"
#include "Tiger/tstring.h"
#include "Tiger/tstringtag.h"
#include "unsorted/tValueI.h"
#include "unsorted/tListBox_Select.h"
#include "unsorted/tObject_0092deb4.h"

// MATCH-ONLY: both constructors are inline in the original; unsorted/tValueBase.h declares them out
// of line for other units' sake. Only with both inline here does VC6 call tValueI<tString>'s
// constructor (0x0043d2ef) for the first two values of 0x00462ee2 and expand it for the others.
inline tNotifier::tNotifier()
{
}

inline tValueBase::tValueBase()
{
}

void fn_004cbd87( const char *spec, int index, tString &result );
void fn_004d319b( long arg1, float arg2 );
long fn_004d33a8( long arg1, long arg2 );
void fn_004d318c( long arg1 );
void fn_004d3416( long arg1 );
void fn_004d342e( long arg1 );
char fn_0046a713();
char fn_0046a9f3();
void fn_0046aa58();
void fn_0060d7c6();
// HYPOTHESIS: returns the entry after the given one (0 for the first); types from 0x004628c9 only.
void *fn_0060e061( int param_1, int param_2, void *param_3 );
void fn_004d3306( long arg1 );
// Defined in fn_004D3143.cpp; its header does not declare it yet.
bool fn_004d37c1( long arg1 );
void fn_004d32ef( long arg1, long arg2, long arg3 );
// HYPOTHESIS: a table of control names (every other word) and a table of five names.
extern const char *g_00844664[];
extern const char *g_00844688[];
// HYPOTHESIS: a control name, and a table of five control names.
extern const char *g_00844650[];
// HYPOTHESIS: the name of the screen the state shows, and a global handed with it to fn_004d31ed
// (its type is not known).
extern const char *g_0084464c;
extern char g_008446a0[];
extern const char *g_00844700[];

// c_0045dece, on which 0x0045df74 is claimed, and its iterator.
#include "unsorted/tCampaignState.h"

// HYPOTHESIS: the container at 0x18c, a view of c_0045dece (the original name is not known):
// the word at 0xc is the first position and the word at 0x10 the count. The two inline members
// stand for its begin and end.
class fn_0045df74_Object
{
public:
	// MATCH-ONLY: the library container's default constructor, inline.
	explicit fn_0045df74_Object( const std::allocator<int>& al = std::allocator<int>() )
		: fAllocator( al ), m_04( 0 ), m_08( 0 ), m_0c( 0 ), m_10( 0 ) {}
	// HYPOTHESIS: destroyed as the containers in tState_Skirmish.h are, which have the same layout.
	~fn_0045df74_Object() { ( (fn_005d97a8_object *)this )->~fn_005d97a8_object(); }
	c_0045dece_iterator mBegin() { return c_0045dece_iterator( m_0c, (c_0045dece *)this ); }
	c_0045dece_iterator mEnd() { return c_0045dece_iterator( m_10 + m_0c, (c_0045dece *)this ); }
	// HYPOTHESIS: the library container's size and empty, inline (0x00462c0f).
	int mSize() const { return m_10; }
	bool mEmpty() const { return mSize() == 0; }
	c_0045dece_iterator fn_0045df74( const c_0045dece_iterator &first, const c_0045dece_iterator &last )
		{ return ( (c_0045dece *)this )->fn_0045df74( first, last ); }
	std::allocator<int>	fAllocator;
	void **	m_04;
	int		m_08;
	int		m_0c;
	int		m_10;
};

// HYPOTHESIS: five pairs of names, the second column starts at g_00844664.
extern const char *g_00844660[];
bool fn_004d31b2( long arg1, long arg2 );
int fn_0046abb9();
int fn_0046abc5();

#include "unsorted/C_0060e11e.h"
#include "unsorted/fn_005717f7_vector.h"
#include "unsorted/fn_0046305c_object.h"
#include "unsorted/fn_00483398_owner.h"
#include "unsorted/nStoredProcedureArguments__tGetCharactersRequest.h"

void fn_004d350f( long arg1, long arg2 );
void fn_007364c0( char *aDest, const char *aSource );
C_0060e11e *fn_0060e11e();
const char *fn_0060e173( const tString &aName, int aKind );

void fn_0060de93( char *aRecord );
void *fn_0060df6e();

#include "unsorted/fn_0052a2ae_owner.h"
#include "unsorted/fn_00463381_elem.h"

// HYPOTHESIS: the library's _Sort_0 over those names; the last argument only carries the type.
void fn_00463381( fn_00463381_elem *first, fn_00463381_elem *last, fn_00463381_elem *type );

#include "unsorted/fn_00462b0d_elem.h"
// The struct is in unsorted/fn_00462b0d_elem.h; empty lines keep the line numbers.

#include "unsorted/tEntityMgr.h"
#include "unsorted/fn_004329a1_owner.h"
#include "unsorted/fn_00432f3b_owner.h"
#include "unsorted/fn_00465a67_node.h"
#include "unsorted/fn_00463046_owner.h"
#include "unsorted/fn_0052a2a7_owner.h"
#include "unsorted/C_0052a2b5.h"
#include "unsorted/c_008cc580.h"

extern c_008cc580 *g_008cc580;
short fn_0060ddd3( char *name );
// Reads a global flag, declared as a free function by tState_Tactical.
bool fn_00434584();

// The library's vector copy constructor for ship strengths, claimed in unsorted/fn_00462000.cpp.
template<> std::vector< tShipStrength >::vector( const std::vector< tShipStrength >& _X );

// MATCH-ONLY: 0x00434584 is claimed as a free function that takes nothing; 0x00462150 calls it as
// a member of the network control object, whose address it loads.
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

// MATCH-ONLY: 0x00433c7e is claimed with two ints; 0x00462150 pushes a 16-bit second argument.
typedef void (tNetControl::*tNetControlSettings)( int, short );




namespace tState_Namespace_CustomizeMultiplayer
{

class tState_CustomizeMultiplayer : public tGameState
{
public:
	tState_CustomizeMultiplayer();
	void fn_004626c8();
	virtual bool vfunction2();
	virtual void vfunction3();
	virtual bool vfunction4();
	virtual void vfunction6( int param_1 );
	virtual char *vfunction13();
	virtual void vfunction15( c_0046aa10_message *msg );
	void fn_004620cf( int param_1 );
	void fn_00462150( int param_1 );
	void fn_004625f8( int param_1 );
	void fn_00462854( char *param_1, long param_2 );
	void fn_004628c9();
	void fn_004629b7();
	void fn_00462b0d( int param_1 );
	void fn_00462c0f( int param_1 );
	void fn_00462da4( int param_1 );

	// HYPOTHESIS: members not named here are not recovered; the object at 0x11c is of the class
	// whose method 0x0046b995 tState_Skirmish also calls from this slot.
	// HYPOTHESIS: three more string values, assigned and bound by 0x004626c8.
	tValueI<tString>	field_0x0c;
	tValueI<tString>	field_0x4c;
	tValueI<tString>	field_0x8c;
	// HYPOTHESIS: a tValueI<tString> (0x00462854 assigns its string and notifies it).
	tValueI<tString>	field_0xcc;
	int					field_0x10c;
	// HYPOTHESIS: a selectable list by the index at +0x114 and the notification at +0x10c.
	tListBox_Select *	field_0x110;
	tListBox_Select *	field_0x114;
	const char *		field_0x118;
	fn_0046b6ac_Object	field_0x11c;
	int					field_0x174;
	int					field_0x178;
	char				fUnknown_017c[4];
	int					field_0x180;
	int					field_0x184;
	int					field_0x188;
	fn_0045df74_Object	field_0x18c;
	fn_004309ad_Object	field_0x1a0;
	tMinMaxFloat		field_0x1ac;
};

// FUNCTION: STARFLEETOP 0x00461c61
char *tState_CustomizeMultiplayer::vfunction13()
{
	return "CustomizeMultiplayer";
}

// FUNCTION: STARFLEETOP 0x00461c67
bool tState_CustomizeMultiplayer::vfunction2()
{
	if (gNetControl.fn_004326a4() != 3 && gNetControl.fn_004326a4() != 4)
		gNetControl.fn_00431bf8();
	fn_004626c8();
	field_0x118 = g_0084464c;
	fn_004d31ed( g_0084464c, 1, g_008446a0, 640, 480 );
	field_0x110 = 0;
	field_0x114 = 0;
	tString name( gNetControl.fn_00432f5a() );
	field_0x0c = name;
	field_0x180 = 0;
	field_0x184 = 0;
	{
		tString text( "300" );
		field_0x8c = text;
	}
	field_0x188 = 3;
	fn_004d319b( (long)"DesireGameSpeed", 7.0f );
	fn_004628c9();
	if (gNetControl.fn_004326a4() == 3 || gNetControl.fn_004326a4() == 4)
		fn_004620cf( 2 );
	fn_004d3564( field_0x118, g_00844650[1], field_0x188 + 1 );
	if (!field_0x110 || !field_0x110->vfunction45())
	{
		fn_004d34c5( 0x10000, true );
		tString text;
		fn_004cbd87( "NoMission", 0, text );
		field_0xcc = text;
	}
	fn_004d3774( 0x10007 );
	fn_004d33a8( 0x10004, gObject_0090b730.fn_0060ca9e() );
	return true;
}

// FUNCTION: STARFLEETOP 0x00461e57
bool tState_CustomizeMultiplayer::vfunction4()
{
	const char **p;
	for (p = g_00844664; (int)p < (int)&g_00844664[10]; p += 2)
		fn_004d35fa( *p );
	for (p = g_00844688; (int)p < (int)&g_00844688[5]; p++)
		fn_004d35bf( *p, 0 );
	fn_004d32c4( field_0x118 );
	field_0x11c.fn_0046b731();
	fn_004d3306( (long)"MapIcons" );
	// HYPOTHESIS: erases the whole container.
	field_0x18c.fn_0045df74( field_0x18c.mBegin(), field_0x18c.mEnd() );
	field_0x110 = 0;
	field_0x114 = 0;
	return true;
}

// FUNCTION: STARFLEETOP 0x00461eea
void tState_CustomizeMultiplayer::vfunction3()
{
	c_0046aa10_message msg;

	while (fn_0046aa10( &msg ))
	{
		switch (msg.id)
		{
		case 0x10004:
			// MATCH-ONLY: the claims at 0x004d3416 and 0x004d342e are declared void; their result is
			// reached through a cast.
			if (!fn_0046a9f3())
				field_0x188 = ((long (*)( long ))fn_004d3416)( msg.id );
			else
				field_0x188 = ((long (*)( long ))fn_004d342e)( msg.id );
			gObject_0090b730.fn_0060ca83( field_0x188 );
			break;
		case 0x10003:
			field_0x10c = fn_004d3551( (long)field_0x118, (long)g_00844650[0] ) + 1;
			break;
		case 0x202:
			if (msg.m_04 == (int)field_0x110)
				fn_00462c0f( field_0x110->vfunction71() );
			else if (msg.m_04 == (int)field_0x114)
			{
				if (field_0x114->vfunction71() == field_0x184)
				{
					msg.id = 0x10000;
					fn_0046aa2b( &msg );
				}
				else
					fn_00462da4( field_0x114->vfunction71() );
			}
			break;
		case 0x10005:
		case 0x10006:
			if (gNetControl.fn_00434568())
			{
				gNetControl.fn_00431821();
				fn_0046aa58();
			}
			fn_0046a713();
			return;
		case 0x10000:
			fn_00462150( 0x10000 );
			return;
		case 0x102:
			gNetControl.fn_00431821();
			fn_0046aa58();
			return;
		default:
			tGameState::vfunction18( (int *)&msg );
			break;
		}
	}
}

// FUNCTION: STARFLEETOP 0x00462064
void tState_CustomizeMultiplayer::vfunction6( int param_1 )
{
	field_0x11c.fn_0046b995();
}

// FUNCTION: STARFLEETOP 0x00462072
void tState_CustomizeMultiplayer::vfunction15( c_0046aa10_message *msg )
{
	switch (msg->m_04)
	{
	case 0x101:
		if (fn_004d37c1(0x10009))
			fn_004d3774(0x1000a);
		else if (fn_004d37c1(0x1000a))
			fn_004d3774(0x1000b);
		else if (fn_004d37c1(0x1000b))
			fn_004d3774(0x10009);
		break;
	case 0x102:
		fn_004d3774(0x10007);
		break;
	case 0x103:
		msg->id = 0x10005;
		break;
	}
}

// HYPOTHESIS: a non-virtual member of this class (it lies among its members and uses its offsets).
// FUNCTION: STARFLEETOP 0x004620cf
void tState_CustomizeMultiplayer::fn_004620cf( int param_1 )
{
	field_0x10c = param_1;
	int i;
	for (i = 0; i < 5; i++)
		fn_004d34e8( (long)g_00844700[i], (long)field_0x118, 0 );
	fn_004d3564( field_0x118, g_00844650[0], field_0x10c - 1 );
	for (i = 0; i < 5; i++)
		if (i + 2 > field_0x10c)
			fn_004d34e8( (long)g_00844700[i], (long)field_0x118, 1 );
}

// It opens the session with the chosen settings and goes on to the next state.
// The object at 0x008e1060 is the tEntityMgr; the byte set at +0x14 is its protected fHost.
// HYPOTHESIS: 0x004d318c returns the value object of the given name, here one that holds a char.
// FUNCTION: STARFLEETOP 0x00462150
void tState_CustomizeMultiplayer::fn_00462150( int param_1 )
{
	if (gNetControl.fn_004326a4() == 2 || gNetControl.fn_004326a4() == 1
		|| (gNetControl.fn_004326a4() == 5 && !(gNetControl.*NetControlFlag( fn_00434584 ))()))
	{
		gObject_0092deb4->vfunction6( 5 );
		if (gNetControl.fn_004326a4() == 5)
			gNetControl.fn_0043290e( tString( "" ) );
		if (field_0x0c.m18.mStrLen() <= 0)
		{
			fn_00462854( "SessionError", 3 );
			return;
		}
		((fn_004329a1_owner &) gNetControl).fn_004329a1();
		bool ready;
		int sessions = gNetControl.fn_00432cce( &ready, 0 );
		if (!ready)
		{
			fn_00462854( "SessionError", 4 );
			return;
		}
		for (fn_00465a67_node *node = (fn_00465a67_node *)sessions; node; node = node->next)
		{
			tString name( node->name );
			if (field_0x0c == name)
			{
				fn_00462854( "SessionError", 0 );
				return;
			}
		}
		field_0x11c.fn_0046b731();
		tString session = field_0x0c;
		tString password = field_0x4c;
		((fn_00432f3b_owner &) gNetControl).fn_00432f3b( session.mCharStr( 0 ), password.mCharStr( 0 ) );
	}
	if (!(gNetControl.*NetControlFlag( fn_00434584 ))())
	{
		if (!gNetControl.fn_004319c0())
		{
			fn_00462854( "SessionError", 4 );
			return;
		}
	}
	else
	{
		if (!gNetControl.fn_00433eb7())
		{
			fn_00462854( "SessionError", 4 );
			return;
		}
		int id = ((tEntityMgr &) gObject_008e1060).mGetNextPlayerID();
		gObject_0092deb4->vfunction10( id, 0, 0 );
	}
	((tEntityMgr &) gObject_008e1060).mSetPlayerNumber( gNetControl.fn_00431c79() );
	gObject_008e1060.fField00[0x14] = 1;
	field_0x1a0.m_2 = field_0x184;
	field_0x1a0.m_3 = ((tValue<char> *(*)( long ))fn_004d318c)( (long)"GameSpeed" )->m18 + 0.5;
	field_0x1a0.m_4 = field_0x188;
	tString text = field_0x8c;
	field_0x1a0.m_6 = text.mGetInt32s();
	text = *(field_0x18c.mBegin() + field_0x180);
	field_0x1a0.m_0 = fn_0060ddd3( text.mCharStr( 0 ) );
	C_0060e11e *script = fn_0060e11e();
	tShipStrength ship( (eClassTypes)-1, (eClassTypes)-1, 0, field_0x1a0.m_6 );
	std::vector< tShipStrength > ships;
	int i;
	for (i = 0; i < script->m_68; i++)
		((fn_00463046_owner *)&ships)->fn_00463046( (int)&ship );
	tStrength strength( ships );
	for (i = 0; i < ((fn_0052a2a7_owner *)script)->fn_0052a2a7(); i++)
	{
		C_0052a2b5 *record = script->fn_0052a2b5( i );
		record->m_28 = strength;
	}
	field_0x1a0.m_8 = gObject_0090b730.fn_0060ca7d();
	field_0x1a0.m_9 = 0;
	if (g_008cc580->fn_vtbl_18( "Network", "HideRaceFromOthers", 0 ))
		field_0x1a0.m_9 |= 1;
	if (g_008cc580->fn_vtbl_18( "Network", "HideBPVFromOthers", 0 ))
		field_0x1a0.m_9 |= 2;
	gNetControl.fn_00434042();
	(gNetControl.*reinterpret_cast<tNetControlSettings>( &tNetControl::fn_00433c7e ))( (int)&field_0x1a0, field_0x10c );
	fn_00469e0c( g_00844650[2] );
}

// It selects a map by its index and shows it in the map area.
// FUNCTION: STARFLEETOP 0x004625f8
void tState_CustomizeMultiplayer::fn_004625f8( int param_1 )
{
	C_00472518 &settings = gObject_0090b730.fn_0060c97e();
	settings.m_04 = param_1;
	gObject_0090b730.fn_0060c883( settings );
	C_0060e11e *script = fn_0060e11e();
	if (!script)
		return;
	tRect area;
	fn_004d32ef( (long)"cMultiplayerMapArea", (long)&area, (long)field_0x118 );
	area.mOffset( field_0x174, field_0x178 );
	tPoint center( (area.left + area.right) / 2, (area.top + area.bottom) / 2 );
	field_0x11c.fn_0046b6df( &area, (int)&center, (int)&script->m_90[param_1] );
	field_0x11c.fn_0046b800( 1 );
}

// HYPOTHESIS: a member by the value objects it shares with fn_00462854.
// FUNCTION: STARFLEETOP 0x004626c8
void tState_CustomizeMultiplayer::fn_004626c8()
{
	for (const char **p = g_00844660; (int)p < (int)(g_00844660 + 10); p += 2)
		fn_004d35e3( p[0], p[1], 0 );

	field_0x0c = tString( "" );
	field_0x4c = tString( "" );
	field_0x8c = tString( "" );
	field_0xcc = tString( "" );
	fn_004d35ac( &field_0x0c, g_00844688[0] );
	fn_004d35ac( &field_0x4c, g_00844688[1] );
	fn_004d35ac( &field_0x8c, g_00844688[3] );
	fn_004d35ac( &field_0xcc, g_00844688[4] );
	fn_004d31b2( (long)"MapIcons", 0 );
	fn_004d3340( "MapIcons" );
	field_0x174 = (fn_0046abb9() - 640) / 2;
	field_0x178 = (fn_0046abc5() - 480) / 2;
}

// HYPOTHESIS: a non-virtual member of this class (it lies among its members).
// FUNCTION: STARFLEETOP 0x00462854
void tState_CustomizeMultiplayer::fn_00462854( char *param_1, long param_2 )
{
	tStringGroupTag *tag = new tStringGroupTag( param_1 );
	field_0xcc = tag->mGetString( param_2 );
	if ( tag )
		delete tag;
}

// HYPOTHESIS: a non-virtual member of this class (it lies among its members and uses its offsets).
// It fills the control 0x10001 with the string at +0x18 of each entry 0x0060e061 walks.
// FUNCTION: STARFLEETOP 0x004628c9
void tState_CustomizeMultiplayer::fn_004628c9()
{
	field_0x110 = (tListBox_Select *)fn_004d3446( 0x10001 );
	fn_0060d7c6();
	if (field_0x110)
	{
		field_0x110->vfunction51();
		void *entry;
		for (entry = fn_0060e061( gObject_0092deb4->vfunction39(), 5, 0 ); entry; entry = fn_0060e061( gObject_0092deb4->vfunction39(), 5, entry ))
		{
			// HYPOTHESIS: the entry's class is not known; only the std::string at +0x14 is read (the
			// pointer at +0x18, falling back to the string at 0x0079564c, is c_str()).
			tString text( ((const std::string *)((char *)entry + 0x14))->c_str() );
			field_0x110->vfunction55( &text, -1, 0, -1 );
		}
		fn_004629b7();
		if (field_0x110->vfunction45() > 0)
		{
			field_0x110->vfunction70( 0 );
			field_0x110->vfunction68( true, 0 );
			fn_00462c0f( 0 );
		}
	}
}

// HYPOTHESIS: a non-virtual member of this class (it lies among its members and uses its offsets).
// It sorts the names in the control 0x10001, and queues the script of each at +0x18c.
// MATCH-ONLY: the vector's push_back and destructor and the queue's push_back are reached through
// casts to the classes their folded bodies are claimed on.
// FUNCTION: STARFLEETOP 0x004629b7
void tState_CustomizeMultiplayer::fn_004629b7()
{
	field_0x18c.fn_0045df74( field_0x18c.mBegin(), field_0x18c.mEnd() );
	if (field_0x110)
	{
		fn_005717f7_vector names;
		int count = field_0x110->vfunction45();
		while (count--)
		{
			field_0x110->vfunction70( count );
			tString text( *(const tString *)field_0x110->vfunction69() );
			fn_00463381_elem name;
			fn_007364c0( name.m_00, text.mCharStr( 0 ) );
			((fn_00483398_owner *)&names)->fn_00483398( (int)&name );
			fn_00463381( (fn_00463381_elem *)names.m_first, (fn_00463381_elem *)names.m_last, 0 );
		}
		field_0x110->vfunction51();
		fn_00463381_elem *p = (fn_00463381_elem *)names.m_first;
		while (p != (fn_00463381_elem *)names.m_last)
		{
			tString text( p->m_00 );
			field_0x110->vfunction55( &text, -1, 0, -1 );
			const char *script = fn_0060e173( text, 5 );
			((fn_0046305c_object *)&field_0x18c)->fn_0046305c( (const int &)script );
			++p;
		}
	}
}

// HYPOTHESIS: a non-virtual member of this class (it lies among its members and uses its offsets).
// MATCH-ONLY: the element's getter is reached through a cast to the class its folded body is named on.
// FUNCTION: STARFLEETOP 0x00462b0d
void tState_CustomizeMultiplayer::fn_00462b0d( int param_1 )
{
	C_0060e11e *script = fn_0060e11e();
	if (!field_0x114)
		field_0x114 = (tListBox_Select *)fn_004d3446( 0x10002 );
	if (field_0x114)
	{
		field_0x114->vfunction51();
		for (unsigned int i = 0; i < ((std::vector< fn_00462b0d_elem > *)script->m_8c)->size(); i++)
		{
			const fn_00462b0d_elem &elem = (*(std::vector< fn_00462b0d_elem > *)script->m_8c)[i];
			tString text( (const std::string &)((const nStoredProcedureArguments::tGetCharactersRequest *)&elem)->fn_0055e877() );
			field_0x114->vfunction55( &text, -1, 0, -1 );
		}
		field_0x114->vfunction70( 0 );
		field_0x114->vfunction52( 0 );
		field_0x114->vfunction68( true, 0 );
	}
	fn_004d350f( 0x10008, 0 );
}

// HYPOTHESIS: a non-virtual member of this class (it lies among its members and uses its offsets).
// It selects a script by its name in the queue at +0x18c and shows the string at the script's +0x24.
// MATCH-ONLY: the script's getter is reached through a cast to the class its folded body is named on.
// FUNCTION: STARFLEETOP 0x00462c0f
void tState_CustomizeMultiplayer::fn_00462c0f( int param_1 )
{
	if (!field_0x18c.mEmpty())
	{
		{
			tString text( "" );
			field_0xcc = text;
		}
		field_0x180 = param_1;
		field_0x110->vfunction70( param_1 );
		tString name( *(field_0x18c.mBegin() + field_0x180) );
		fn_0060de93( (char *)&name );
		if (fn_0060df6e())
		{
			int count = 2;
			C_0060e11e *script = fn_0060e11e();
			if (script)
				count = ((fn_0052a2ae_owner *)script)->fn_0052a2ae();
			if (gNetControl.fn_004326a4() != 3 && gNetControl.fn_004326a4() != 4)
				fn_004620cf( count );
			fn_00462b0d( param_1 );
			fn_00462da4( 0 );
			tString title;
			{
				tString text( *(const std::string *)((char *)script + 0x24) );
				title = text;
			}
			fn_004d3179( g_00844688[4], title );
		}
	}
}

// HYPOTHESIS: a non-virtual member of this class (it lies among its members and uses its offsets).
// FUNCTION: STARFLEETOP 0x00462da4
void tState_CustomizeMultiplayer::fn_00462da4( int param_1 )
{
	field_0x184 = param_1;
	field_0x114->vfunction70( param_1 );
	fn_004625f8( field_0x184 );
}

// HYPOTHESIS: the one object of the state; its name is ours.
// FUNCTION: STARFLEETOP 0x00462de5
// FUNCTION: STARFLEETOP 0x00462ddb
tState_CustomizeMultiplayer g_tState_CustomizeMultiplayer;

// The destructor is implicit.
// FUNCTION: STARFLEETOP 0x00462dfb ??1tState_CustomizeMultiplayer@tState_Namespace_CustomizeMultiplayer@@UAE@XZ

// FUNCTION: STARFLEETOP 0x00462ee2
tState_CustomizeMultiplayer::tState_CustomizeMultiplayer()
{
}

}	// namespace tState_Namespace_CustomizeMultiplayer

// FUNCTION: STARFLEETOP 0x00462fb6 ??_GtState_CustomizeMultiplayer@tState_Namespace_CustomizeMultiplayer@@UAEPAXI@Z
