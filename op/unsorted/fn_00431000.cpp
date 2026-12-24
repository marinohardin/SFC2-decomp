// Unit:      unsorted/fn_00431000.cpp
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

extern int g_008f5b3c;	// HYPOTHESIS: the network mode
extern int g_008f5b80;	// HYPOTHESIS: a set of flags
extern int g_008f5b84;	// HYPOTHESIS: the local player's id
extern char g_008f5b88;
extern fn_0060f640_str g_008f5b20;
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

// FUNCTION: STARFLEETOP 0x00431e04
int tNetControl::fn_00431e04( long *aPlayer )
{
	*aPlayer = 0;
	switch( g_008f5ac0.fn_00430dea( aPlayer ) )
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
