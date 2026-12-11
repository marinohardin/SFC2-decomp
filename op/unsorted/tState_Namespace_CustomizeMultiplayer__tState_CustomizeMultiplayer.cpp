//	tState_Namespace_CustomizeMultiplayer__tState_CustomizeMultiplayer.cpp: tState_Namespace_CustomizeMultiplayer::tState_CustomizeMultiplayer.
// Evidence:  class (RTTI; original file unknown)

#include <string>

#include "unsorted/tGameState.h"
#include "unsorted/tState_Skirmish.h"
#include "unsorted/fn_004D3143.h"
#include "unsorted/c_0046aa10_msg.h"
#include "Tiger/tstring.h"
#include "Tiger/tstringtag.h"
#include "unsorted/tValueI.h"
#include "unsorted/c_00468677_source.h"
#include "unsorted/tObject_0092deb4.h"

void fn_0060d7c6();
// HYPOTHESIS: returns the entry after the given one (0 for the first); types from 0x004628c9 only.
void *fn_0060e061( int param_1, int param_2, void *param_3 );
void fn_004d3306( long arg1 );
// Defined in fn_004D3143.cpp; its header does not declare it yet.
bool fn_004d37c1( long arg1 );
// HYPOTHESIS: a table of control names (every other word) and a table of five names.
extern const char *g_00844664[];
extern const char *g_00844688[];
// HYPOTHESIS: a control name, and a table of five control names.
extern const char *g_00844650[];
extern const char *g_00844700[];

class fn_0045df74_Object;

// HYPOTHESIS: a position and its container; 0x0045df74 takes two and returns one.
class fn_0045df74_Iterator
{
public:
	fn_0045df74_Iterator( int pos, fn_0045df74_Object *owner ) : m_00( pos ), m_04( owner ) {}
	int					m_00;
	fn_0045df74_Object *m_04;
};

// HYPOTHESIS: the container at 0x18c, the class of 0x0045df74 (the original name is not known):
// the word at 0xc is the first position and the word at 0x10 the count. The two inline members
// stand for its begin and end.
class fn_0045df74_Object
{
public:
	fn_0045df74_Iterator mBegin() { return fn_0045df74_Iterator( m_0c, this ); }
	fn_0045df74_Iterator mEnd() { return fn_0045df74_Iterator( m_10 + m_0c, this ); }
	fn_0045df74_Iterator fn_0045df74( fn_0045df74_Iterator first, fn_0045df74_Iterator last );
	char	fUnknown_00[0xc];
	int		m_0c;
	int		m_10;
};

// HYPOTHESIS: five pairs of names, the second column starts at g_00844664.
extern const char *g_00844660[];
bool fn_004d31b2( long arg1, long arg2 );
int fn_0046abb9();
int fn_0046abc5();

namespace tState_Namespace_CustomizeMultiplayer
{

// HYPOTHESIS: the class of the object at 0x114 is not known; only its virtual at slot 69
// (vtable offset 0x114) is called, so the slots before it are placeholders.
class fn_00462da4_Object
{
public:
	virtual void v00();
	virtual void v01();
	virtual void v02();
	virtual void v03();
	virtual void v04();
	virtual void v05();
	virtual void v06();
	virtual void v07();
	virtual void v08();
	virtual void v09();
	virtual void v10();
	virtual void v11();
	virtual void v12();
	virtual void v13();
	virtual void v14();
	virtual void v15();
	virtual void v16();
	virtual void v17();
	virtual void v18();
	virtual void v19();
	virtual void v20();
	virtual void v21();
	virtual void v22();
	virtual void v23();
	virtual void v24();
	virtual void v25();
	virtual void v26();
	virtual void v27();
	virtual void v28();
	virtual void v29();
	virtual void v30();
	virtual void v31();
	virtual void v32();
	virtual void v33();
	virtual void v34();
	virtual void v35();
	virtual void v36();
	virtual void v37();
	virtual void v38();
	virtual void v39();
	virtual void v40();
	virtual void v41();
	virtual void v42();
	virtual void v43();
	virtual void v44();
	virtual void v45();
	virtual void v46();
	virtual void v47();
	virtual void v48();
	virtual void v49();
	virtual void v50();
	virtual void v51();
	virtual void v52();
	virtual void v53();
	virtual void v54();
	virtual void v55();
	virtual void v56();
	virtual void v57();
	virtual void v58();
	virtual void v59();
	virtual void v60();
	virtual void v61();
	virtual void v62();
	virtual void v63();
	virtual void v64();
	virtual void v65();
	virtual void v66();
	virtual void v67();
	virtual void v68();
	virtual void vfunction70( int param_1 );
};

class tState_CustomizeMultiplayer : public tGameState
{
public:
	void fn_004626c8();
	virtual bool vfunction4();
	virtual void vfunction6( int param_1 );
	virtual char *vfunction13();
	virtual void vfunction15( c_0046aa10_message *msg );
	void fn_004620cf( int param_1 );
	void fn_004625f8( int param_1 );
	void fn_00462854( char *param_1, long param_2 );
	void fn_004628c9();
	void fn_004629b7();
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
	// 0x004628c9 stores the control fn_004d3446 returns here.
	c_00468677_source *	field_0x110;
	fn_00462da4_Object *field_0x114;
	const char *		field_0x118;
	fn_0046b650_Object	field_0x11c;
	char				fUnknown_0168[0xc];
	int					field_0x174;
	int					field_0x178;
	char				fUnknown_017c[8];
	int					field_0x184;
	char				fUnknown_0188[0x4];
	fn_0045df74_Object	field_0x18c;
};

// FUNCTION: STARFLEETOP 0x00461c61
char *tState_CustomizeMultiplayer::vfunction13()
{
	return "CustomizeMultiplayer";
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
	field_0x110 = fn_004d3446( 0x10001 );
	fn_0060d7c6();
	if (field_0x110)
	{
		field_0x110->vfunction50();
		void *entry;
		for (entry = fn_0060e061( gObject_0092deb4->vfunction39(), 5, 0 ); entry; entry = fn_0060e061( gObject_0092deb4->vfunction39(), 5, entry ))
		{
			// HYPOTHESIS: the entry's class is not known; only the std::string at +0x14 is read (the
			// pointer at +0x18, falling back to the string at 0x0079564c, is c_str()).
			tString text( ((const std::string *)((char *)entry + 0x14))->c_str() );
			field_0x110->vfunction54( text, -1, 0, -1 );
		}
		fn_004629b7();
		if ((unsigned int)field_0x110->vfunction44() > 0)
		{
			// The original passes 0 to this slot; c_00468677_source.h declares it without arguments.
			field_0x110->vfunction69();
			field_0x110->vfunction67( 1, 0 );
			fn_00462c0f( 0 );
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

}	// namespace tState_Namespace_CustomizeMultiplayer
