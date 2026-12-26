// Unit:      unsorted/tState_Skirmish.cpp
// Functions: 0x0047f95d to 0x004801a5, 10 in op/UNITS.tsv
// Evidence:  class (functions of this class outside every evidenced unit; original file unknown)
// Profile:   game-release (harness/units.json)

#define TOBJECT_0092DEB4_VFUNCTION81_ONE_ARGUMENT
#include "unsorted/tState_Skirmish.h"
#include "unsorted/c_0046aa10_msg.h"
#include "unsorted/tObject_0092deb4.h"
#include "unsorted/tValueBase.h"
#include "unsorted/fn_004D3143.h"
#include "unsorted/tObject_0090b730.h"

long __fastcall fn_005e8efa( void* self );
class tEntityMgr;
extern tEntityMgr g_008e1060;

#include "unsorted/tSkirmConnector.h"
#include "unsorted/C_004729a6.h"
#include "unsorted/c_00468677_source.h"
#include "unsorted/fn_00482bc2_object.h"
#include "unsorted/fn_00534f60_owner.h"
#include "unsorted/fn_00898c24_object.h"
#include "unsorted/fn_0052da17_owner.h"

void fn_004be81f( int value );
bool fn_004d31b2( long arg1, long arg2 );
long fn_004d33a8( long arg1, long arg2 );
void fn_004d3592( long arg1, long arg2 );
int fn_0046abb9();
int fn_0046abc5();
void fn_0060d7c6();

// HYPOTHESIS: a table of 72 controls (a name and its group), and a table of three value names.
struct g_0084a650_entry
{
	const char *m_00;
	const char *m_04;
};
extern g_0084a650_entry g_0084a650[72];
extern const char *g_0084a890[3];
// HYPOTHESIS: the data at 0x0084a8a0 is a table the helper takes by address.
extern char g_0084a8a0[];
// The name of a state ("SelectGame").
extern const char *g_0084abcc;
// HYPOTHESIS: three strings: the name the reconnector is filed under, the first ship's name and the
// title shown when the mission list is empty (their text is not recovered).
extern char g_00849e40[];
extern char g_0084b3bc[];
extern char g_0084b3a4[];

// HYPOTHESIS: opens the skirmish setup. Coming back to an open setup it shows its screen again;
// otherwise it registers the controls and values, makes the ship connector and fills the mission list.
// FUNCTION: STARFLEETOP 0x0047fa30
bool tState_Skirmish::vfunction2()
{
	field_0x12a4 = 0;
	field_0x114c = 0;
	field_0x111c = (long)"SkirmTeam";
	g_00c2f468.fn_00534f60();
	fn_004be81f( 0 );
	while (!fn_0060cac6_teams( gObject_0090b730.m_08 ).empty())
	{
		delete fn_0060cac6_teams( gObject_0090b730.m_08 ).back();
		// MATCH-ONLY: the folded copy of erase is named by this element type.
		std::vector< void * > &teams = *(std::vector< void * > *)&gObject_0090b730.m_08;
		teams.erase( teams.end() - 1 );
	}
	if (field_0x129c)
	{
		field_0x129c = 0;
		gObject_0092deb4->vfunction38( field_0x10 );
		for (unsigned int ship = 0; ship < 6; ship++)
			gObject_0092deb4->vfunction22( 0, ship );
		fn_0047feb1();
		if (!field_0x1120)
			fn_00482351();
		else
			fn_0048224d();
		return true;
	}
	field_0x1198 = 0;
	field_0x1151 = 0;
	field_0x11ac = 1;
	int i;
	for (i = 0; i < 72; i++)
		fn_004d35e3( g_0084a650[i].m_00, g_0084a650[i].m_04, 0 );
	for (i = 0; i < 3; i++)
		fn_004d35ac( new tValueI<tString>, g_0084a890[i] );
	fn_004d31b2( (long)"MapIcons", 0 );
	fn_004d3340( "MapIcons" );
	field_0x1280 = (fn_0046abb9() - 640) / 2;
	field_0x1284 = (fn_0046abc5() - 480) / 2;
	gObject_0090b730.fn_0060ca83( 3 );
	field_0x1294 = 0;
	gObject_0092deb4->vfunction80( 3, 0 );
	tShipUI *ui = &field_0x14;
	ui->fn_004cd1db( gObject_0092deb4->vfunction39(), gObject_0092deb4->vfunction81( 0 ), 0, 0 );
	tShipUI_listEntry *entry = &ui->m_0c[ui->m_100c];
	gObject_0092deb4->vfunction2( entry, gObject_0092deb4->vfunction81( 0 ) );
	g_00898c24->vfunction10( gObject_0092deb4->vfunction39() );
	if (!field_0x1154)
	{
		field_0x1154 = new tSkirmConnector;
		fn_004d3592( (long)&field_0x1158, (long)g_00849e40 );
		field_0x1158.fn_00671880( field_0x1154 );
		((fn_00482bc2_object *)field_0x1154)->fn_00482bc2();
		((tSkirmConnector *)field_0x1154)->fn_00482c4b();
		((tSkirmConnector *)field_0x1154)->fn_00482e2a( 0, 0, tString( g_0084b3bc ) );
		((tSkirmConnector *)field_0x1154)->fn_00482e9f( 0, 0, 3 );
		((tState_Skirmish *)field_0x1154)->fn_00482ed3( 0, 0, 0 );
		((tSkirmConnector *)field_0x1154)->fn_00482f07( 0, 0, true );
		if (field_0x1118 == "CustomSkmsh" || field_0x1118 == "CustomSkirmishADV")
			((tSkirmConnector *)field_0x1154)->fn_004831f7();
		fn_0047ff4e();
	}
	((c_0045dece *)&field_0x1124)->fn_0045dece( &g_0084abcc );
	ui->m_1100 = 1;
	field_0x1118 = vfunction13();
	fn_004d31ed( field_0x1118, 1, g_0084a8a0, 640, 480 );
	field_0x128c = 0;
	for (i = 0; i < 5; i++)
	{
		field_0x1200[i] = 0;
		field_0x11b0[i] = i + 1;
	}
	fn_00482671();
	fn_00481c8e( 0, field_0x128c );
	fn_0060d7c6();
	if (!field_0x1198 || !field_0x1198->vfunction44())
	{
		fn_004d34c5( 0x10020, true );
		tString text( g_0084b3a4 );
		fn_004d3179( g_0084a890[0], text );
		fn_004d34c5( 0x103, true );
	}
	fn_004d34c5( 0x10020, false );
	field_0x1152 = 0;
	field_0x1153 = 0;
	field_0x1150 = 0;
	field_0x12a0 = 0;
	fn_004d3564( field_0x1118, (const char *)field_0x111c, 1 );
	fn_004d33a8( 0x10023, gObject_0090b730.fn_0060ca9e() );
	// MATCH-ONLY: 0x0052da17 is claimed as a member; the original loads no object for it.
	union { int (fn_0052da17_owner::*member)(); int (*plain)(); } builder;
	builder.member = &fn_0052da17_owner::fn_0052da17;
	field_0x12ac = (fn_0058b4b8_owner *)(*builder.plain)();
	fn_004d33a8( 0x10038, gObject_0092deb4->vfunction39() );
	fn_00481f7b( 0, 0 );
	return true;
}

// Gives the connector the system masks of the local player's three ships.
// FUNCTION: STARFLEETOP 0x0047feb1
void tState_Skirmish::fn_0047feb1()
{
	for (int i = 0; i < 3; i++)
	{
		tShipSystemMask mask = *gObject_0092deb4->vfunction85( i );
		((tSkirmConnector *)field_0x1154)->fn_00482f3b( field_0x12a8, i, mask );
	}
	gObject_0092deb4->vfunction86();
	gObject_0092deb4->vfunction109();
}

// FUNCTION: STARFLEETOP 0x0047ff4e
void tState_Skirmish::fn_0047ff4e()
{
	int i;
	for (i = 0; i < 5; i++)
	{
		field_0x1214[i] = 1;
		field_0x11d8[i] = 0;
		field_0x11ec[i] = 2;
		field_0x1200[i] = 0;
		field_0x11c4[i] = 0;
	}
	for (i = 0; i < 6; i++)
	{
		for (int j = 0; j < 3; j++)
			((tState_Skirmish *)field_0x1154)->fn_00482ed3( i, j, -1 );
	}
	((tState_Skirmish *)field_0x1154)->fn_00482ed3( 0, 0, 0 );
	field_0x10 = 0;
	gObject_0092deb4->vfunction38( field_0x10 );
	((tState_Skirmish *)field_0x1154)->fn_00482ed3( 1, 0, 1 );
	field_0x11c4[0] = 2;
}

// HYPOTHESIS: five values starting at 0x0084abb8.
extern long g_0084abb8[5];

// FUNCTION: STARFLEETOP 0x0047ffe0
void tState_Skirmish::fn_0047ffe0()
{
	for (int i = 1; i < 6; i++)
		fn_004d33a8( g_0084abb8[i - 1], ((fn_00482eef_Object *)field_0x1154)->fn_00482eef( i, 0 ) + 1 );
}

void fn_004d3306( long arg1 );

// FUNCTION: STARFLEETOP 0x00480016
bool tState_Skirmish::vfunction4()
{
	if (field_0x129c)
	{
		fn_004d32c4( field_0x1118 );
		return true;
	}
	field_0x1120 = 0;
	int i;
	for (i = 0; i < 72; i++)
		fn_004d35fa( g_0084a650[i].m_04 );
	for (i = 0; i < 3; i++)
		delete fn_004d35bf( g_0084a890[i], false );
	field_0x1228.fn_0046b731();
	fn_004d3306( (long)"MapIcons" );
	fn_004d32c4( field_0x1118 );
	fn_004d3306( (long)"systemicons" );
	field_0x1124.fn_0045df74( field_0x1124.mBegin(), field_0x1124.mEnd() );
	field_0x1138.fn_0045df74( field_0x1138.mBegin(), field_0x1138.mEnd() );
	return true;
}

// FUNCTION: STARFLEETOP 0x004800f2
void tState_Skirmish::vfunction22()
{
	vfunction20();
	gObject_0090b730.fn_0060ca42( 1 );
	gObject_0092deb4->vfunction114( 0 );
	int count = gObject_0092deb4->vfunction9();
	for (int i = 0; i < count; i++)
		gObject_0092deb4->vfunction10( fn_005e8efa( &g_008e1060 ) + i, i, 0 );
}

#include "unsorted/tNetControl.h"
#include "Source/network/NetMsgClass.h"

// The class is in unsorted/tNetMsg_kSetPlayerReady.h; empty lines keep the line numbers.
#include "unsorted/tNetMsg_kSetPlayerReady.h"







// HYPOTHESIS: the object fn_0060e11e returns; fn_0060C000.cpp declares the same class locally.
C_0060e11e *fn_0060e11e();

// FUNCTION: STARFLEETOP 0x00480152
void tState_Skirmish::vfunction20()
{
	C_0060e11e *p = fn_0060e11e();
	vfunction21();
	fn_00480677( p );
	tNetMsg_kSetPlayerReady msg;
	gNetControl.mQueueMsg(&msg, 0x29, -1, -1.0);
}

#include "unsorted/fn_00483387_owner.h"
#include "unsorted/fn_0048350d_Elem.h"

// Defined in unsorted/fn_00483000.cpp (0x0048340c, 0x004833a9).
// MATCH-ONLY: the range erase claimed at 0x0048340c, by a name of its own, as the push_back below.
struct fn_0048340c_owner { tPlayingTeamInfo* fn_0048340c( tPlayingTeamInfo* first, tPlayingTeamInfo* last ); };
template<> std::vector< fn_0048350d_Elem >::iterator std::vector< fn_0048350d_Elem >::erase( iterator first, iterator last );

// HYPOTHESIS: the ship vector's range erase (0x004833a9) and the team vector's push_back (0x00483387)
// are claimed on placeholder classes, which the casts name.
// FUNCTION: STARFLEETOP 0x004801a5
void tState_Skirmish::vfunction21()
{
	tPlayingTeamInfo team;
	tShip ship;
	std::vector< tPlayingTeamInfo > &teams = field_0x119c;
	( (fn_0048340c_owner*)&teams )->fn_0048340c( teams.begin(), teams.end() );
	int n = 1;
	for (int i = 0; i < 6; i++)
	{
		team.field_0xc = "";
		team.fObjectID = 0;
		team.field_0x1c = ((fn_00482eef_Object *)field_0x1154)->fn_00482eef( i, 0 );
		std::vector< fn_0048350d_Elem > *ships = (std::vector< fn_0048350d_Elem > *)&team.field_0x3c;
		ships->erase( ships->begin(), ships->end() );
		if (team.field_0x1c != -1)
		{
			team.field_0x20 = 0;
			team.field_0x24 = 0;
			{
				nDatabase::tID id( 0 );
				team.field_0x2c = id;
			}
			team.field_0x28 = i;
			team.field_0x4c = 1;
			team.field_0x54 = i != 0;
			team.field_0x20 = ((fn_00482eef_Object *)field_0x1154)->fn_00482fc8( i );
			if (!field_0x1120 && i != 0)
				fn_004804c5( &team, i );
			else
				fn_004802f4( &team, i, &n );
			((fn_00483387_owner *)&teams)->fn_00483387( (int)&team );
		}
	}
}

int __stdcall fn_00481bf2( int id );
// HYPOTHESIS: __stdcall; the original leaves its two arguments to the callee (no cleanup after the call).
bool __stdcall fn_00481a1c( int a, int b );

// HYPOTHESIS: fn_004d3331 returns a found flag; the shared header declares it void.
// MATCH-ONLY: the call goes through a cast until that header is corrected.
// MATCH-ONLY: the original loads ecx with this before both helpers, as for members; their claimed
// symbols are free __stdcall functions, so they are called through member pointers.
// FUNCTION: STARFLEETOP 0x004819a4
void tState_Skirmish::fn_004819a4()
{
	field_0x1118 = "shipHull";
	if (!((bool (*)( const char * ))fn_004d3331)( "shipHull" ))
		fn_004d31ed( field_0x1118, 0, g_0084a8a0, 0x280, 0x1e0 );
	for (int id = 0x1001c; id <= 0x1001f; id++)
	{
		union { int (__stdcall *fn)( int ); int (tState_Skirmish::*member)( int ); } a;
		union { bool (__stdcall *fn)( int, int ); bool (tState_Skirmish::*member)( int, int ); } b;
		a.fn = fn_00481bf2;
		b.fn = fn_00481a1c;
		fn_004d34c5( id, !(this->*b.member)( gObject_0092deb4->vfunction39(), (this->*a.member)( id ) ) );
	}
}

// FUNCTION: STARFLEETOP 0x004817a9
void tState_Skirmish::vfunction6( int param_1 )
{
	field_0x1228.fn_0046b995();
}

// FUNCTION: STARFLEETOP 0x004817b7
void tState_Skirmish::vfunction15( c_0046aa10_message *param_1 )
{
	switch ( param_1->m_04 )
	{
	case 0x102:
		param_1->id = 0x103;
		break;
	case 0x103:
		param_1->id = field_0x1118 == "CustomSkmsh" ? 0x10022 : 0x104;
		break;
	}
}
