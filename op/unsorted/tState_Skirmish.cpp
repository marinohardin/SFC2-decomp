// Unit:      unsorted/tState_Skirmish.cpp
// Functions: 0x0047f95d to 0x004801a5, 10 in op/UNITS.tsv
// Evidence:  class (functions of this class outside every evidenced unit; original file unknown)
// Profile:   game-release (harness/units.json)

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
	int *p = (int *)((char *)this + 0x11d8);
	for (int n = 5; n != 0; n--)
	{
		p[15] = 1;
		p[0] = 0;
		p[5] = 2;
		p[10] = 0;
		p[-5] = 0;
		p++;
	}
	for (int i = 0; i < 6; i++)
	{
		for (int j = 0; j < 3; j++)
			fn_00482ed3(i, j, -1);
	}
	fn_00482ed3(0, 0, 0);
	field_0x10 = 0;
	gObject_0092deb4->vfunction38();
	fn_00482ed3(1, 0, 1);
	*(int *)((char *)this + 0x11c4) = 2;
}

long fn_004d33a8( long arg1, long arg2 );
// HYPOTHESIS: five values starting at 0x0084abb8.
extern long g_0084abb8[5];

// FUNCTION: STARFLEETOP 0x0047ffe0
void tState_Skirmish::fn_0047ffe0()
{
	for (int i = 1; i < 6; i++)
		fn_004d33a8( g_0084abb8[i - 1], ((fn_00482eef_Object *)field_0x1154)->fn_00482eef( i, 0 ) + 1 );
}

void fn_004d3306( long arg1 );
// HYPOTHESIS: a table of control names (every other word) and a table of three names.
extern const char *g_0084a654[];
extern const char *g_0084a890[];
// HYPOTHESIS: a stdcall helper taking an output slot, an iterator pair and a range's end.
int __stdcall fn_0045df74( int *arg1, int arg2, void *arg3, int arg4, void *arg5 );

// FUNCTION: STARFLEETOP 0x00480016
bool tState_Skirmish::vfunction4()
{
	int local[2];
	if (field_0x129c != 0)
	{
		fn_004d32c4( field_0x1118 );
		return true;
	}
	field_0x1120 = 0;
	const char **p;
	for (p = g_0084a654; (int)p < (int)&g_0084a654[0x90]; p += 2)
		fn_004d35fa( *p );
	for (p = g_0084a890; (int)p < (int)&g_0084a890[3]; p++)
	{
		tValueBase *v = fn_004d35bf( *p, 0 );
		if (v != 0)
			delete v;
	}
	field_0x1228.fn_0046b731();
	fn_004d3306( (long)"MapIcons" );
	fn_004d32c4( field_0x1118 );
	fn_004d3306( (long)"systemicons" );
	fn_0047f7ab_VectorAndWord *v1 = &field_0x1124;
	int w1 = v1->fWord;
	fn_0045df74( local, ((int *)v1)[3], v1, w1 + ((int *)v1)[3], v1 );
	fn_0047f7ab_VectorAndWord *v2 = &field_0x1138;
	int w2 = v2->fWord;
	fn_0045df74( local, ((int *)v2)[3], v2, w2 + ((int *)v2)[3], v2 );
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

// HYPOTHESIS: the data at 0x0084a8a0 is a table the helper takes by address.
extern char g_0084a8a0[];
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
