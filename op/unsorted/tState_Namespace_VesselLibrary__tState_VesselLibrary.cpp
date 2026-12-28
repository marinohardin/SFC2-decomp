#include "unsorted/tGameState.h"
#include "unsorted/c_0046aa10_msg.h"
#include "unsorted/fn_004D3143.h"
#include "unsorted/tValueBase.h"
#include "unsorted/fn_0040a621_List.h"
#include "unsorted/tObject_0090b730.h"
#include "unsorted/fn_00488e86_owner.h"

extern fn_0040a621_List g_008949a0;
long __fastcall fn_005c7fb3( char* param_1 );

void fn_004d3306( long arg1 );
long fn_004d33a8( long arg1, long arg2 );

// 0x004caf40 walks eight-byte entries, comparing the name at +4 and reading
// the control ID at +0. The entry with a null name terminates the table.
struct s_0084c448
{
	long m_00;
	const char *m_04;
};
extern s_0084c448 g_0084c448[12];
extern const char g_0079ff34[];
extern const char g_0079ff0c[];
extern const char g_0079ff28[];

#include "unsorted/tState_VesselLibrary.h"
#include <string.h>
#include "unsorted/tCampaignState.h"
#define TOBJECT_0092DEB4_VFUNCTION71_TWO_ARGUMENTS
#include "unsorted/tObject_0092deb4.h"
#include "Tiger/tstring.h"
#include "Tiger/tstringtag.h"

std::string fn_00469d46();
bool fn_004d31b2( long arg1, long arg2 );
void fn_00469d7b( const std::string &s );
void fn_004896f7();
void __stdcall fn_00488e97( int a, int b );
char fn_0046a713();

extern const char g_0079fec8[];
extern const char g_0079fefc[];
// HYPOTHESIS: the names of the races' string groups; the eight pirates share the first.
extern const char g_008497a0[];
extern const char g_008497ac[];
extern const char g_008497b8[];
extern const char g_008497c4[];
extern const char g_008497d0[];
extern const char g_008497dc[];
extern const char g_008497e8[];
extern const char g_008497f4[];
extern const char g_00849800[];

// HYPOTHESIS: an entry of the vector at +0x1154: a hull class and whether it may be shown.
struct tState_VesselLibrary_hull
{
	int m_00;
	bool m_04;
};
typedef std::vector<tState_VesselLibrary_hull> tState_VesselLibrary_hulls;

// HYPOTHESIS: returns the state's name.
// FUNCTION: STARFLEETOP 0x00489744
char *tState_Namespace_VesselLibrary::tState_VesselLibrary::vfunction13()
{
	return "VesselLibrary";
}

// FUNCTION: STARFLEETOP 0x0048974a
bool tState_Namespace_VesselLibrary::tState_VesselLibrary::vfunction2()
{
	fn_0048964e();
	m_1150 = -2;
	std::string name = fn_00469d46();
	if ( name.empty() )
	{
		m_2c = gObject_0092deb4->vfunction39() + 1;
		fn_00489825();
		( (c_0045dece *)&m_10 )->fn_0045dece( (const char **)&m_24 );
		fn_00489946();
	}
	else
	{
		( (c_0045dece *)&m_10 )->fn_0045dece( (const char **)&m_24 );
		fn_004899fb( name );
	}
	m_114c = false;
	fn_0048a517();
	fn_0048a3e8();
	return true;
}

// FUNCTION: STARFLEETOP 0x00489825
void tState_Namespace_VesselLibrary::tState_VesselLibrary::fn_00489825()
{
	tString unused;
	std::string group;
	switch ( m_2c.m18 - 1 )
	{
	case 0:
		group = g_00849800;
		break;
	case 1:
		group = g_008497f4;
		break;
	case 2:
		group = g_008497e8;
		break;
	case 3:
		group = g_008497dc;
		break;
	case 4:
		group = g_008497d0;
		break;
	case 5:
		group = g_008497c4;
		break;
	case 6:
		group = g_008497b8;
		break;
	case 7:
		group = g_008497ac;
		break;
	case 8:
	case 9:
	case 10:
	case 11:
	case 12:
	case 13:
	case 14:
	case 15:
		group = g_008497a0;
		break;
	default:
		group = g_00849800;
		break;
	}
	tStringGroupTag tag( (char *)group.c_str() );
	tString text( tag.mGetString( 0 ) );
	fn_004d3179( g_0079fec8, text );
}

// FUNCTION: STARFLEETOP 0x00489946
void tState_Namespace_VesselLibrary::tState_VesselLibrary::fn_00489946()
{
	m_0c = g_0079ff34;
	fn_004d31ed( m_0c, 1, g_0084c448, 640, 480 );
	fn_004d3306( (long) g_0079ff28 );
}

// FUNCTION: STARFLEETOP 0x00489973
void tState_Namespace_VesselLibrary::tState_VesselLibrary::fn_00489973()
{
	m_0c = g_0079ff0c;
	fn_004d31ed( m_0c, 1, g_0084c448, 640, 480 );
	int control = 0x10009;
	do
	{
		const long value = m_2c.m18;
		const int filter = fn_004899d0( control );
		fn_004d34c5( control, !fn_0048a1b4( value - 1, filter ) );
	}
	while (++control <= 0x1000c);
}

// FUNCTION: STARFLEETOP 0x004899d0
int tState_Namespace_VesselLibrary::tState_VesselLibrary::fn_004899d0( int control )
{
	switch (control)
	{
	case 0x10009:
		return 4;
	case 0x1000a:
		return 3;
	case 0x1000b:
		return 2;
	case 0x1000c:
		return 0;
	default:
		return -1;
	}
}

// FUNCTION: STARFLEETOP 0x004899fb
void tState_Namespace_VesselLibrary::tState_VesselLibrary::fn_004899fb( std::string name )
{
	tShipSpecs specs;
	fn_004d3306( (long) g_0079ff28 );
	fn_004d31b2( (long) g_0079ff28, 0 );
	fn_004d3340( g_0079ff28 );
	if ( g_008949a0.fn_0040a621( name.c_str(), &specs ) )
	{
		m_28 = specs.m_10;
		m_1150 = gObject_0092deb4->vfunction39();
		gObject_0092deb4->vfunction38( specs.m_0c );
		m_2c = gObject_0092deb4->vfunction39() + 1;
		m_0c = g_0079fefc;
		fn_004d31ed( m_0c, 1, g_0084c448, 640, 480 );
		tShipUI *ui = &m_48;
		ui->fn_004cd1db( specs.m_0c, m_28, (int)"HULL_TEMPLATE", (int)m_0c );
		int count = 0;
		do
		{
			if ( fn_0048a2b1( &ui->m_0c[ui->m_100c] ) )
				count++;
			ui->fn_004cd2f6();
		}
		while ( m_48.m_100c != 0 );
		fn_004d34c5( 0x10001, count == 1 );
		fn_004d34c5( 0x10002, count == 1 );
		ui->fn_004cd1db( specs.m_0c, m_28, (int)"HULL_TEMPLATE", (int)m_0c );
		do
		{
			if ( stricmp( (const char *)&ui->m_0c[ui->m_100c], name.c_str() ) == 0 )
				break;
			ui->fn_004cd2f6();
		}
		while ( m_48.m_100c != 0 );
		fn_004d33a8( 0x10005, specs.m_10 - 1 );
		ui->fn_004cd739();
	}
}

// FUNCTION: STARFLEETOP 0x00489bd9
void tState_Namespace_VesselLibrary::tState_VesselLibrary::fn_00489bd9( int hull )
{
	m_0c = g_0079fefc;
	fn_004d31ed( m_0c, 1, g_0084c448, 640, 480 );
	m_28 = hull;
	tShipUI *ui = &m_48;
	ui->fn_004cd1db( m_2c.m18 - 1, m_28, (int)"HULL_TEMPLATE", (int)m_0c );
	int count = 0;
	do
	{
		if ( fn_0048a2b1( &ui->m_0c[ui->m_100c] ) )
			count++;
		ui->fn_004cd2f6();
	}
	while ( m_48.m_100c != 0 );
	fn_004d34c5( 0x10001, count == 1 );
	fn_004d34c5( 0x10002, count == 1 );
	while ( !fn_0048a2b1( &ui->m_0c[ui->m_100c] ) )
		ui->fn_004cd2f6();
	ui->fn_004cd739();
}

// FUNCTION: STARFLEETOP 0x00489c97
bool tState_Namespace_VesselLibrary::tState_VesselLibrary::vfunction4()
{
	// MATCH-ONLY: the cast passes this in ecx. HYPOTHESIS: 0x004896f7 is a member of this state, as
	// 0x0048964e is; it is claimed as a free function, and does not read this.
	( (void (__fastcall *)( void * ))fn_004896f7 )( this );
	if ( m_1150 != -2 )
		gObject_0092deb4->vfunction38( m_1150 );
	fn_004d32c4( m_0c );
	( (c_0045dece *)&m_10 )->fn_0045df74( ( (c_0045dece *)&m_10 )->mBegin(), ( (c_0045dece *)&m_10 )->mEnd() );
	fn_00469d7b( "" );
	fn_0048a517();
	return true;
}

// MATCH-ONLY: the cases after the first four end in continue, not break: it decides which copy of
// the shared call to 0x004cd739 the compiler keeps.
// FUNCTION: STARFLEETOP 0x00489d42
void tState_Namespace_VesselLibrary::tState_VesselLibrary::vfunction3()
{
	c_0046aa10_message msg;
	while ( fn_0046aa10( &msg ) )
	{
		if ( m_114c )
		{
			switch ( msg.id )
			{
			case 0x10011:
				fn_004d32c4( "CC_A3_ExitGame" );
				fn_00469e0c( "Upsell" );
				return;
			case 0x10012:
				m_114c = false;
				fn_004d32c4( "CC_A3_ExitGame" );
				break;
			}
		}
		switch ( msg.id )
		{
		case 0x10004:
			fn_00489fc4( 4 );
			m_48.fn_004cd739();
			break;
		case 0x10003:
			fn_0048a0bd( 4 );
			m_48.fn_004cd739();
			break;
		case 0x10002:
			{
				tShipUI *ui = &m_48;
				do
					ui->fn_004cd2f6();
				while ( !fn_0048a2b1( &ui->m_0c[ui->m_100c] ) );
				ui->fn_004cd739();
			}
			break;
		case 0x10001:
			{
				tShipUI *ui = &m_48;
				do
					ui->fn_004cd2c9();
				while ( !fn_0048a2b1( &ui->m_0c[ui->m_100c] ) );
				ui->fn_004cd739();
			}
			break;
		case 0x104:
		case 0x105:
			if ( !fn_0048a38f() )
			{
				fn_0046a713();
				return;
			}
			continue;
		case 0x102:
			fn_004d31ed( "CC_A3_ExitGame", 0, 0, 640, 480 );
			m_114c = true;
			continue;
		case 0x10006:
			fn_004d3306( (long) g_0079ff28 );
			gObject_0092deb4->vfunction38( m_2c.m18 - 1 );
			fn_0048a517();
			fn_0048a3e8();
			fn_004d31b2( (long) g_0079ff28, 0 );
			fn_0048a344( msg.id );
			continue;
		case 0x1000f:
			gObject_0092deb4->vfunction6( 0 );
			fn_00469e0c( "FilmRoom" );
			continue;
		case 0x1000d:
			fn_00469e0c( "HotKeys" );
			continue;
		case 0x10009:
		case 0x1000a:
		case 0x1000b:
		case 0x1000c:
			fn_0048a344( msg.id );
			continue;
		case 0x10008:
			m_2c = m_2c.m18 + 1;
			if ( m_2c.m18 > 16 )
				m_2c = 1;
			fn_00489825();
			continue;
		case 0x10007:
			m_2c = m_2c.m18 - 1;
			if ( m_2c.m18 <= 0 )
				m_2c = 16;
			fn_00489825();
			continue;
		case 0x10010:
			fn_00469e0c( "Credits" );
			return;
		}
	}
}

// HYPOTHESIS: shows the next hull class of the list that has a ship type the game allows.
// HYPOTHESIS: not exact: the original keeps the last entry's hull class in edx and the first
// entry's address in edi; this body has the two registers the other way round.
// FUNCTION: STARFLEETOP 0x00489fc4
void tState_Namespace_VesselLibrary::tState_VesselLibrary::fn_00489fc4( unsigned char tries )
{
	for ( ; tries > 0 && !( (tState_VesselLibrary_hulls &)m_1154 ).empty(); tries-- )
	{
		const int last = ( (tState_VesselLibrary_hulls &)m_1154 ).back().m_00;
		for ( tState_VesselLibrary_hulls::iterator it = ( (tState_VesselLibrary_hulls &)m_1154 ).begin(); it != ( (tState_VesselLibrary_hulls &)m_1154 ).end(); ++it )
		{
			if ( m_28 == it->m_00 )
			{
				do
				{
					if ( it->m_00 == last )
						it = ( (tState_VesselLibrary_hulls &)m_1154 ).begin();
					else
						++it;
				}
				while ( !it->m_04 );
				m_28 = it->m_00;
				fn_0048a55f( m_28 );
				break;
			}
		}
		tShipUI *ui = &m_48;
		ui->fn_004cd1db( m_2c.m18 - 1, m_28, (int)"HULL_TEMPLATE", (int)m_0c );
		int count = 0;
		do
		{
			if ( fn_0048a2b1( &ui->m_0c[ui->m_100c] ) )
				break;
			count++;
			ui->fn_004cd2f6();
		}
		while ( m_48.m_100c != 0 );
		fn_004d34c5( 0x10001, count == 1 );
		fn_004d34c5( 0x10002, count == 1 );
		if ( fn_0048a2b1( &ui->m_0c[ui->m_100c] ) )
			return;
	}
}

// HYPOTHESIS: shows the previous hull class of the list that has a ship type the game allows.
// FUNCTION: STARFLEETOP 0x0048a0bd
void tState_Namespace_VesselLibrary::tState_VesselLibrary::fn_0048a0bd( unsigned char tries )
{
	for ( ; tries > 0 && !( (tState_VesselLibrary_hulls &)m_1154 ).empty(); tries-- )
	{
		const int first = ( (tState_VesselLibrary_hulls &)m_1154 ).front().m_00;
		for ( tState_VesselLibrary_hulls::iterator it = ( (tState_VesselLibrary_hulls &)m_1154 ).begin(); it != ( (tState_VesselLibrary_hulls &)m_1154 ).end(); ++it )
		{
			if ( m_28 == it->m_00 )
			{
				do
				{
					if ( it->m_00 == first )
						it = ( (tState_VesselLibrary_hulls &)m_1154 ).end() - 1;
					else
						--it;
				}
				while ( !it->m_04 );
				m_28 = it->m_00;
				fn_0048a55f( m_28 );
				break;
			}
		}
		tShipUI *ui = &m_48;
		ui->fn_004cd1db( m_2c.m18 - 1, m_28, (int)"HULL_TEMPLATE", (int)m_0c );
		int count = 0;
		do
		{
			if ( fn_0048a2b1( &ui->m_0c[ui->m_100c] ) )
				break;
			count++;
			ui->fn_004cd2f6();
		}
		while ( m_48.m_100c != 0 );
		fn_004d34c5( 0x10001, count == 1 );
		fn_004d34c5( 0x10002, count == 1 );
		if ( fn_0048a2b1( &ui->m_0c[ui->m_100c] ) )
			return;
	}
}

// HYPOTHESIS: true when this race has a ship type of this hull class that the game allows.
// FUNCTION: STARFLEETOP 0x0048a1b4
bool tState_Namespace_VesselLibrary::tState_VesselLibrary::fn_0048a1b4( long value, int filter )
{
	const long race = m_2c.m18;
	bool found = false;
	if ( value == race )
	{
		char *names = new char[0x80 * 0x20];
		int count = g_008949a0.fn_0040a6cd( value, filter, names, 0x80, 0x20 );
		while ( count-- )
		{
			tShipSpecs specs;
			if ( g_008949a0.fn_0040a621( names + count * 0x20, &specs ) )
			{
				long level = specs.m_5e0;
				if ( level <= fn_005c7fb3( (char *)&gObject_0090b730 ) )
				{
					found = true;
					break;
				}
			}
		}
		delete[] names;
	}
	else if ( gObject_0092deb4->vfunction71( value, filter ) )
		found = true;
	return found;
}

// HYPOTHESIS: true when the ship type of this name exists and its level is one the game allows.
// FUNCTION: STARFLEETOP 0x0048a2b1
char tState_Namespace_VesselLibrary::tState_VesselLibrary::fn_0048a2b1( void *entry )
{
	bool allowed = false;
	tShipSpecs specs;
	bool found = g_008949a0.fn_0040a621( (const char *)entry, &specs );
	if ( found )
	{
		long level = specs.m_5e0;
		if ( level <= fn_005c7fb3( (char *)&gObject_0090b730 ) )
			allowed = true;
	}
	return allowed;
}

// FUNCTION: STARFLEETOP 0x0048a322
void tState_Namespace_VesselLibrary::tState_VesselLibrary::vfunction15( c_0046aa10_message *msg )
{
	switch ( msg->m_04 )
	{
	case 0x103:
		msg->id = 0x104;
		break;
	case 0x102:
		msg->id = 0x105;
		break;
	}
}

// FUNCTION: STARFLEETOP 0x0048a344
void tState_Namespace_VesselLibrary::tState_VesselLibrary::fn_0048a344( int control )
{
	fn_004d32c4( m_0c );
	( (c_0045dece *)&m_10 )->fn_0045dece( &m_0c );
	switch ( control )
	{
	case 0x10006:
		fn_00489bd9( 0 );
		break;
	case 0x10009:
	case 0x1000a:
	case 0x1000b:
	case 0x1000c:
		fn_00489bd9( fn_004899d0( control ) );
		break;
	}
}

// HYPOTHESIS: goes back to the screen last left; false when that is the first one.
// FUNCTION: STARFLEETOP 0x0048a38f
bool tState_Namespace_VesselLibrary::tState_VesselLibrary::fn_0048a38f()
{
	fn_004d32c4( m_0c );
	m_0c = *( (c_0045dece *)&m_10 )->mBegin();
	( (c_0045dece *)&m_10 )->fn_0045df4b();
	if ( m_0c == (const char *)m_24 )
		return false;
	if ( m_0c == g_0079ff0c )
		fn_00489973();
	else
		fn_00489946();
	return true;
}

// HYPOTHESIS: lists the hull classes in the order they are shown, each with whether this race has a
// ship type of it. The original's last loop is empty; that it counted the shown ones, in a count
// nothing reads, is a guess that gives the same bytes.
// FUNCTION: STARFLEETOP 0x0048a3e8
void tState_Namespace_VesselLibrary::tState_VesselLibrary::fn_0048a3e8()
{
	tState_VesselLibrary_hull hull;
	// 0x00488e86 is the vector's push_back, claimed on the stand-in class.
	hull.m_00 = 0;
	hull.m_04 = fn_0048a52c( hull.m_00 ) ? true : false;
	( (fn_00488e86_owner *)&m_1154 )->fn_00488e86( (int)&hull );
	hull.m_00 = 2;
	hull.m_04 = fn_0048a52c( hull.m_00 ) ? true : false;
	( (fn_00488e86_owner *)&m_1154 )->fn_00488e86( (int)&hull );
	hull.m_00 = 3;
	hull.m_04 = fn_0048a52c( hull.m_00 ) ? true : false;
	( (fn_00488e86_owner *)&m_1154 )->fn_00488e86( (int)&hull );
	hull.m_00 = 4;
	hull.m_04 = fn_0048a52c( hull.m_00 ) ? true : false;
	( (fn_00488e86_owner *)&m_1154 )->fn_00488e86( (int)&hull );
	hull.m_00 = 8;
	hull.m_04 = fn_0048a52c( hull.m_00 ) ? true : false;
	( (fn_00488e86_owner *)&m_1154 )->fn_00488e86( (int)&hull );
	hull.m_00 = 7;
	hull.m_04 = fn_0048a52c( hull.m_00 ) ? true : false;
	( (fn_00488e86_owner *)&m_1154 )->fn_00488e86( (int)&hull );
	hull.m_00 = 6;
	hull.m_04 = fn_0048a52c( hull.m_00 ) ? true : false;
	( (fn_00488e86_owner *)&m_1154 )->fn_00488e86( (int)&hull );
	hull.m_00 = 5;
	hull.m_04 = fn_0048a52c( hull.m_00 ) ? true : false;
	( (fn_00488e86_owner *)&m_1154 )->fn_00488e86( (int)&hull );
	int count = 0;
	for ( tState_VesselLibrary_hulls::iterator it = ( (tState_VesselLibrary_hulls &)m_1154 ).begin(); it != ( (tState_VesselLibrary_hulls &)m_1154 ).end(); ++it )
	{
		if ( it->m_04 )
			count++;
	}
}

// HYPOTHESIS: empties the list of hull classes.
// FUNCTION: STARFLEETOP 0x0048a517
void tState_Namespace_VesselLibrary::tState_VesselLibrary::fn_0048a517()
{
	// MATCH-ONLY: the original loads the vector into ecx for the call to 0x00488e97, whose symbol is a free function's.
	union { void (__stdcall *plain)( int, int ); void (fn_005717f7_vector::*member)( int, int ); } erase;
	erase.plain = fn_00488e97;
	(m_1154.*erase.member)( (int)m_1154.m_first, (int)m_1154.m_last );
}

// HYPOTHESIS: true when this race has a ship type of this hull class. It does not read
// this, but 0x0048a3e8 passes the state in ecx.
// FUNCTION: STARFLEETOP 0x0048a52c
bool tState_Namespace_VesselLibrary::tState_VesselLibrary::fn_0048a52c( int filter )
{
	char name[0x20];
	const int race = gObject_0092deb4->vfunction39();
	return g_008949a0.fn_0040a6cd( race, filter, name, 1, 0x20 ) > 0 ? true : false;
}

// 0x0048a59c maps inputs 0 through 8 to arguments 0, 0, 1, 2, 3, 7, 6, 4, 5. The cases follow ascending target addresses.
// FUNCTION: STARFLEETOP 0x0048a55f
void tState_Namespace_VesselLibrary::tState_VesselLibrary::fn_0048a55f( int value )
{
	switch (value)
	{
	case 2:
		fn_004d33a8( 0x10005, 1 );
		break;
	case 3:
		fn_004d33a8( 0x10005, 2 );
		break;
	case 4:
		fn_004d33a8( 0x10005, 3 );
		break;
	case 7:
		fn_004d33a8( 0x10005, 4 );
		break;
	case 8:
		fn_004d33a8( 0x10005, 5 );
		break;
	case 6:
		fn_004d33a8( 0x10005, 6 );
		break;
	case 5:
		fn_004d33a8( 0x10005, 7 );
		break;
	case 0:
	case 1:
		fn_004d33a8( 0x10005, 0 );
		break;
	default:
		fn_004d33a8( 0x10005, 0 );
		break;
	}
}

// HYPOTHESIS: the vessel library's state is a global object; its name is not known.
// FUNCTION: STARFLEETOP 0x0048a5d4
// FUNCTION: STARFLEETOP 0x0048a5ca
tState_Namespace_VesselLibrary::tState_VesselLibrary g_00915cd8;

// The implicit destructor and its deleting destructor, emitted by the helper at the end.
// FUNCTION: STARFLEETOP 0x0048a5ea ??1tState_VesselLibrary@tState_Namespace_VesselLibrary@@UAE@XZ

// FUNCTION: STARFLEETOP 0x0048a64f ??0tState_VesselLibrary@tState_Namespace_VesselLibrary@@QAE@XZ

// FUNCTION: STARFLEETOP 0x0048a6ca ??_GtState_VesselLibrary@tState_Namespace_VesselLibrary@@UAEPAXI@Z

// MATCH-ONLY: exists only to make this unit emit the class's vftable, and with it the implicit
// destructors above, which no source line defines; not a function of the original.
void fn_emit_0048a5ea()
{
	new tState_Namespace_VesselLibrary::tState_VesselLibrary;
}
