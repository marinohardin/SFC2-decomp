// Unit:      unsorted/tNetControl_00431821.cpp
// Functions: 0x00431821 to 0x00431e6e, 10 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)

#include "unsorted/fn_0060f640_str.h"
#include "unsorted/tNetControl.h"
#include "unsorted/tSFCCallback.h"
#include "unsorted/tMetaClientMapPanel.h"
#include "unsorted/fn_00430837_owner.h"
#include "unsorted/fn_004321fd_queue.h"
#include "unsorted/fn_0045849e_Object.h"
#include "unsorted/tObject_0040ce21.h"
#include "unsorted/tObject_0090b730.h"
#include "unsorted/tObject_0092deb4.h"
#include "unsorted/tApplication.h"
#include "unsorted/fn_004309ad_Object.h"
#include <string.h>

extern int g_008f5b3c;	// HYPOTHESIS: the network mode
extern int g_008f5b80;	// HYPOTHESIS: a set of flags
extern int g_008f5b84;	// HYPOTHESIS: the local player's id
extern char g_008f5b88;
extern bool g_008f5b91;
extern int g_008f5b38;
extern fn_0060f640_str g_008f5b08;	// HYPOTHESIS: the player's name
extern fn_0060f640_str g_008f5b20;	// HYPOTHESIS: the session's name
extern fn_0060f640_str g_008f5b2c;	// HYPOTHESIS: the session's password
extern const char *g_0083ec94;	// HYPOTHESIS: the session's name and password in mode 3
extern const char *g_0083ec98;
extern const char *g_0083ec9c;	// HYPOTHESIS: the session's name and password in mode 4
extern const char *g_0083eca0;
extern tSFCCallback g_008f5ac0;
extern c_0043127f_src_name g_008f5b14;	// HYPOTHESIS: the session type
extern fn_004321fd_queue g_008f5b40[];	// HYPOTHESIS: the queues of the players, by player number

void fn_00401672();
void fn_0040169a();

// HYPOTHESIS: leaves the session: empties the queues and resets the player's id and the flags.
// FUNCTION: STARFLEETOP 0x00431821
void tNetControl::fn_00431821()
{
	g_0090b670.fn_004584ad();
	field_8 = 0;
	fn_00431200();
	tMetaClientMapQueue *p = g_008f5b40[ 0 ].m_0;
	while( p )
	{
		p->fn_0058c2e1();
		p->fn_005e8efe();
		tMetaClientMapQueue *next = *(tMetaClientMapQueue **)p;
		reinterpret_cast< fn_00430837_owner * >( p )->fn_00430837( &g_008f5b40[ 0 ] );
		p = next;
	}
	for( int i = 1; i < 7; i++ )
	{
		p = g_008f5b40[ i ].m_0;
		while( p )
		{
			p->fn_0058c2e1();
			p->fn_005e8efe();
			tMetaClientMapQueue *next = *(tMetaClientMapQueue **)p;
			reinterpret_cast< fn_00430837_owner * >( p )->fn_00430837( &g_008f5b40[ i ] );
			p = next;
		}
	}
	int id = field_8D00->fn_vtbl_3C();
	fn_00401672();
	field_8D00->fn_vtbl_1C( id );
	fn_0040169a();
	if( g_008f5b3c == 4 || g_008f5b3c == 3 )
		field_8D00->fn_vtbl_90();
	fn_00433c46();
	field_8D00->fn_vtbl_68();
	g_008f5b88 = 0;
	g_008f5b80 = 0;
	g_008f5b84 = -1;
	g_008f5b20.fn_0060f810( "" );
}

// FUNCTION: STARFLEETOP 0x00431917
void tNetControl::fn_00431917()
{
	static tObject_0040ce21 marker( "wonderful world" );

	if( g_008f5b80 == 0 )
	{
		tMetaClientMapQueue *p = g_008f5b40[ 0 ].m_0;
		while( p )
		{
			p->fn_0058c2e1();
			p->fn_005e8efe();
			tMetaClientMapQueue *next = *(tMetaClientMapQueue **)p;
			reinterpret_cast< fn_00430837_owner * >( p )->fn_00430837( &g_008f5b40[ 0 ] );
			p = next;
		}
		field_8D00->fn_vtbl_74( &g_008f5b14, gObject_0090b730.fn_0060ca7d() );
		field_8D00->fn_vtbl_84( &g_008f5ac0 );
		g_008f5b80 |= 1;
		field_8CDC = 0;
	}
}

// The exit destructor of `marker`, which the compiler writes; claimed by its symbol.
// FUNCTION: STARFLEETOP 0x004319bf _$E26

// HYPOTHESIS: opens a session as its host and says whether that worked.
// FUNCTION: STARFLEETOP 0x004319c0
bool tNetControl::fn_004319c0()
{
	static tObject_0040ce21 marker( "welcome" );
	int result;

	g_008f5ac0.fn_00430c76();
	g_008f5b08.fn_0060f810( ( (tString *)gObject_0092deb4->vfunction5() )->mCharStr( 0 ) );
	{
		fn_0060f640_str empty( 0 );
		field_8D00->fn_vtbl_78( &g_008f5b08, &empty );
	}
	if( g_008f5b3c == 3 )
	{
		g_008f5b2c.fn_0060f810( g_0083ec98 );
		fn_0060f640_str name( g_0083ec94 );
		char settings[ sizeof( fn_004309ad_Object ) ];
		result = field_8D00->fn_vtbl_14( &name,0x20000000, &g_008f5b2c, 2,
			fn_004309ad( settings ), sizeof( settings ) );
	}
	else if( g_008f5b3c == 4 )
	{
		g_008f5b2c.fn_0060f810( g_0083eca0 );
		fn_0060f640_str name( g_0083ec9c );
		char settings[ sizeof( fn_004309ad_Object ) ];
		result = field_8D00->fn_vtbl_14( &name,0x20000000, &g_008f5b2c, 2,
			fn_004309ad( settings ), sizeof( settings ) );
	}
	else
	{
		char settings[ sizeof( fn_004309ad_Object ) ];
		result = field_8D00->fn_vtbl_14( &g_008f5b20, 0x20000000, &g_008f5b2c, 6,
			fn_004309ad( settings ), sizeof( settings ) );
	}
	if( result )
		return false;

	field_8CF0.fn_005ff7ac();
	g_008f5b84 = field_8D00->fn_vtbl_3C();
	gObject_0092deb4->vfunction59( g_008f5b84 );
	field_8D00->fn_vtbl_20( 0x20000000, &g_008f5b38 );
	fn_00431200();
	g_008f5b80 |= 8;
	g_008f5b91 = false;
	g_008f5b88 = 1;
	if( g_008f5b3c == 0 || g_008f5b3c == 1 )
		g_p008cc580->vfunction10( "Network", "SessionName", g_008f5b20.fn_0060f6d0() );
	return true;
}

// The exit destructor of `marker`, which the compiler writes; claimed by its symbol.
// FUNCTION: STARFLEETOP 0x00431bf7 _$E28

// HYPOTHESIS: outside modes 1 and 2 it does what fn_00431821 does.
// FUNCTION: STARFLEETOP 0x00431bf8
void tNetControl::fn_00431bf8()
{
	field_11 = 0;
	if( g_008f5b3c == 1 || g_008f5b3c == 2 )
	{
		field_8D00->fn_vtbl_1C( g_008f5b84 );
		g_008f5b88 = 0;
		g_008f5b80 = 4;
		g_008f5b20.fn_0060f810( "" );
	}
	else
		fn_00431821();
}

// FUNCTION: STARFLEETOP 0x00431c42
void tNetControl::fn_00431c42()
{
	if( g_008f5b3c == 1 || g_008f5b3c == 2 )
	{
		field_8D00->fn_vtbl_34( g_008f5b84 );
		g_008f5b88 = 0;
		g_008f5b80 = 2;
	}
	else
		fn_00431821();
}

// FUNCTION: STARFLEETOP 0x00431c79
int tNetControl::fn_00431c79()
{
	return g_008f5b84;
}

// HYPOTHESIS: a node of the list at field_8CC0: the next node, a session's name and its record.
struct fn_00431c7f_node
{
	fn_00431c7f_node *next;
	char name[ 0xcc - 0x4 ];
	char record[ 1 ];
};

// HYPOTHESIS: joins the session of the chosen name; returns 0 on success, 2 when slot 6 of
// field_8D00 gives 0x470 and 1 for any other failure.
// FUNCTION: STARFLEETOP 0x00431c7f
int tNetControl::fn_00431c7f()
{
	g_008f5ac0.fn_00430c76();
	g_008f5b08.fn_0060f810( ( (tString *)gObject_0092deb4->vfunction5() )->mCharStr( 0 ) );
	{
		fn_0060f640_str empty( 0 );
		field_8D00->fn_vtbl_78( &g_008f5b08, &empty );
	}
	const char *name;
	if( g_008f5b3c == 3 )
	{
		bool ready;
		fn_00432cce( &ready, 1 );
		if( !ready )
			return 1;
		name = g_0083ec94;
		g_008f5b2c.fn_0060f810( g_0083ec98 );
	}
	else if( g_008f5b3c == 4 )
	{
		name = g_0083ec9c;
		g_008f5b2c.fn_0060f810( g_0083eca0 );
	}
	else
		name = g_008f5b20.fn_0060f6d0();

	int result;
	fn_00431c7f_node *node = (fn_00431c7f_node *)&field_8CC0;
	if( !node->next )
		fn_00432a9e( 1 );
	while( ( node = node->next ) != 0 )
	{
		if( strcmp( name, node->name ) == 0 )
		{
			result = field_8D00->fn_vtbl_18( node->record, 0, &g_008f5b2c );
			break;
		}
	}
	if( result == 0x470 )
		return 2;
	if( result )
		return 1;

	fn_00431200();
	g_008f5b84 = field_8D00->fn_vtbl_3C();
	gObject_0092deb4->vfunction59( g_008f5b84 );
	field_8D00->fn_vtbl_20( 0x20000000, &g_008f5b38 );
	g_008f5b80 |= 0x10;
	g_008f5b88 = 1;
	g_008f5b91 = false;
	return 0;
}

// FUNCTION: STARFLEETOP 0x00431e04
int tNetControl::fn_00431e04( long *aPlayer )
{
	*aPlayer = 0;
	switch( g_008f5ac0.fn_00430dea( (int*)aPlayer ) )
	{
	case 0:
		return 0;
	case 5005:
		return 3;
	case 5001:
		return 2;
	case 5000:
		return 1;
	}
	return 0;
}

// FUNCTION: STARFLEETOP 0x00431e3c
int tNetControl::fn_00431e3c()
{
	switch( g_008f5ac0.fn_00430ec8() )
	{
	case 0:
		return 0;
	case 5103:
		return 3;
	case 5102:
		return 2;
	case 5101:
		return 4;
	case 5100:
		return 1;
	}
	return 0;
}

// FUNCTION: STARFLEETOP 0x00431e6e
int tNetControl::fn_00431e6e()
{
	switch( g_008f5ac0.fn_00430fe1() )
	{
	case 0:
		return 0;
	case 5305:
		return 4;
	case 5304:
		return 3;
	case 5303:
		return 2;
	case 5201:
		return 5;
	case 5200:
		return 1;
	}
	return 0;
}
