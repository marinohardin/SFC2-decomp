// Unit:      unsorted/tShipUI_004CD1DB.cpp
// Functions: 0x004cd1db to 0x004cd739, 6 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)

#include "unsorted/tShipUI.h"
#include "unsorted/fn_0040a621_List.h"
#include "unsorted/tVisObject.h"
#include "unsorted/fn_004D3143.h"
#include "unsorted/tA3WeaponButton.h"
#include "unsorted/tValueI.h"
#include "Tiger/tstring.h"
#include "Tiger/tstringtag.h"
#include "Tiger/tFormatStr.h"
#include <string.h>
#include <time.h>	// MATCH-ONLY: this and the next are not used; they set the order of two sums in 0x004cd739
#include <float.h>

class fn_004d3609_record;
class fn_004d3ef7_object;
fn_004d3ef7_object *fn_004d3232( long arg1, long arg2, long arg3, long arg4, long arg5 );
void fn_004d3306( long arg1 );
void fn_004d3609( fn_004d3609_record *arg1, long arg2, long arg3 );
extern "C" char* __cdecl strcpy( char* aDest, const char* aSource );
extern "C" char* __cdecl strcat( char* aDest, const char* aSource );
int fn_0046abb9();
int fn_0046abc5();
extern fn_0040a621_List g_008949a0;
// The names of the 25 weapon buttons ("Weapon1" first), of the four other system buttons
// ("Sensors" first) and of the system types ("PHOTON" first).
extern const char *g_0084fdcc[25];
extern const char *g_0084fe78[4];
extern const char *g_00850040[];
// HYPOTHESIS: the names tShipSpecs+0x138 is looked up in; the index goes to control 0x10000.
extern const char *g_00854fec[8];
void fn_004cbd87( const char *spec, int index, tString &result );
void fn_004cbdae( const char *spec, int index, const char *name, const tString &value, tString &result );
void fn_004cbe85( const char *spec, int index, const char *name, long value, tString &result );
void fn_004cbf66( const char *spec, int index, const char *name, float value, tString &result );
long fn_004d33a8( long arg1, long arg2 );
// The values bound to "ShipIndex", "VariantText", "VesselStats", "VesselName" and the six shields.
extern tValue<long> g_009257e8;
extern tValueI< tString > g_009257a8;
extern tValueI< tString > g_00925768;
extern tValueI< tString > g_00925728;
extern tValueI< tString > g_00925548[6];

// Lists the vessels of a race and hull class, those of race 0 when it has none, and shows the first.
// FUNCTION: STARFLEETOP 0x004cd1db
void tShipUI::fn_004cd1db( int a, int b, int c, int d )
{
	m_04 = a;
	m_08 = b;
	m_1014 = d;
	m_1024 = c;
	m_100c = 0;
	m_1010 = g_008949a0.dc_GetNamesOfMatchingSpecs( a, b, (char *)m_0c, 0x80, 0x20 );
	if( m_1010 == 0 )
		m_1010 = g_008949a0.dc_GetNamesOfMatchingSpecs( 0, b, (char *)m_0c, 0x80, 0x20 );
	if( m_1014 || m_1024 )
	{
		fn_004cd323();
		fn_004cd48a( 0 );
		if( m_1100 )
		{
			tObjBase *shields = (tObjBase *)fn_004d3232( (long)"SHIELDS_VL", (long)"SHIELDS_TEMPLATE", 0, m_1014, 0 );
			if( shields )
			{
				int dx = ( fn_0046abb9() - 640 ) / 2;
				int dy = ( fn_0046abc5() - 480 ) / 2;
				if( dx || dy )
					shields->fn_0067cd70( dx, dy );
			}
		}
	}
}

// FUNCTION: STARFLEETOP 0x004cd2c9
void tShipUI::fn_004cd2c9()
{
	m_100c--;
	if( m_1014 || m_1024 )
	{
		fn_004cd323();
		fn_004cd48a( 0 );
	}
}

// FUNCTION: STARFLEETOP 0x004cd2f6
void tShipUI::fn_004cd2f6()
{
	m_100c++;
	if( m_1014 || m_1024 )
	{
		fn_004cd323();
		fn_004cd48a( 0 );
	}
}

// Shows the hull picture of the current vessel of the list, and keeps its name.
// FUNCTION: STARFLEETOP 0x004cd323
void tShipUI::fn_004cd323()
{
	if( m_1010 )
	{
		if( m_1018 )
		{
			fn_004d3306( (long)m_1018 );
			delete m_1018;
			m_1018 = 0;
		}
		if( m_100c >= m_1010 )
			m_100c = 0;
		else if( m_100c < 0 )
			m_100c = m_1010 - 1;

		tShipSpecs specs;
		char name[52];
		g_008949a0.dc_FindShipSpecs( m_0c[m_100c].m_pad, &specs );
		fn_004d3609( (fn_004d3609_record *)&specs, (long)"HULL_", (long)name );
		if( m_1100 )
			strcat( name, "_VL" );
		tObjBase *hull = (tObjBase *)fn_004d3232( (long)name, m_1024, 0, m_1014, 0 );
		if( hull )
		{
			int dx = ( fn_0046abb9() - 640 ) / 2;
			int dy = ( fn_0046abc5() - 480 ) / 2;
			if( dx || dy )
				hull->fn_0067cd70( dx, dy );
		}
		if( m_1018 == 0 && hull )
		{
			m_1018 = new char[strlen( name ) + 1];
			strcpy( (char *)m_1018, name );
		}
	}
}

// Shows the weapon buttons of the vessel named by the argument, or of the current one of the list
// when it is 0, and counts its weapons by type.
// FUNCTION: STARFLEETOP 0x004cd48a
void tShipUI::fn_004cd48a( int a )
{
	if( m_1010 )
	{
		if( m_101c )
		{
			fn_004d3306( (long)m_101c );
			delete m_101c;
			m_101c = 0;
		}
		if( m_100c >= m_1010 )
			m_100c = 0;
		else if( m_100c < 0 )
			m_100c = m_1010 - 1;

		tShipSpecs specs;
		char name[52];
		bool found;
		if( a == 0 )
			found = g_008949a0.dc_FindShipSpecs( m_0c[m_100c].m_pad, &specs );
		else
			found = g_008949a0.dc_FindShipSpecs( (const char *)a, &specs );
		fn_004d3609( (fn_004d3609_record *)&specs, (long)"WEAPONS_", (long)name );
		if( m_1100 )
			strcat( name, "_VL" );
		tVisObject *weapons = (tVisObject *)fn_004d3232( (long)name, m_1024, 0, m_1014, 0 );
		if( weapons )
		{
			int dx = ( fn_0046abb9() - 640 ) / 2;
			int dy = ( fn_0046abc5() - 480 ) / 2;
			if( dx || dy )
				weapons->fn_0067cd70( dx, dy );
		}
		tVarButtonGroup *group = dynamic_cast<tVarButtonGroup *>( weapons );
		if( !group || !found )
			return;

		if( m_101c == 0 && weapons )
		{
			m_101c = new char[strlen( name ) + 1];
			strcpy( (char *)m_101c, name );
		}
		int i;
		for( i = 0; i < 0x36; i++ )
			m_1028[i] = 0;
		for( i = 0; i < 25; i++ )
		{
			// HYPOTHESIS: the class; slot 55 is the first that tWeaponButtonBase adds.
			tWeaponButtonBase *button = (tWeaponButtonBase *)group->fn_004bec6b( g_0084fdcc[i] );
			if( button )
			{
				int type = specs.m_3c8[i].m04;
				if( type >= 0 )
				{
					button->vfunction48( (int)g_00850040[type] );
					int count = specs.m_3c8[i].m00;
					button->vfunction56( count );
					button->vfunction49( false );
					if( type < 0x36 )
						m_1028[type] += count;
				}
			}
		}
		if( m_1100 )
		{
			for( int j = 0; j < 4; j++ )
			{
				tVarImageBtn *button = group->fn_004bec6b( g_0084fe78[j] );
				if( button )
				{
					const char *system = 0;
					switch( j )
					{
					case 3:
						if( specs.m_578 )
							system = "SHUTTLE_BAY";
						break;
					case 2:
						if( specs.m_604 )
							system = "TRACTOR";
						break;
					case 1:
						if( specs.m_600 )
							system = "TRANSPORTER";
						break;
					case 0:
						system = "SENSORS";
						break;
					}
					if( system )
					{
						button->vfunction48( (int)system );
						button->vfunction49( false );
					}
				}
			}
		}
	}
}

// Shows the name, class and variant of the current vessel of the list and its statistics as text.
// FUNCTION: STARFLEETOP 0x004cd739
void tShipUI::fn_004cd739()
{
	if( m_1100 )
	{
		tShipSpecs specs;
		if( !g_008949a0.dc_FindShipSpecs( m_0c[m_100c].m_pad, &specs ) )
			return;

		tString text;
		tFormatStr format;
		format.mTag( "designation", m_0c[m_100c].m_pad + 2 );
		text = specs.m_238;
		tString name( text );
		if( name.mStrLen() > 15 )
			name.mEndStrAt( 15 );
		int index = 0;
		if( name == "Battlecruiser (" )
		{
			if( text.find( "Bismarck" ) != -1 )
				index = 1;
			else if( text.find( "New Jersey" ) != -1 )
				index = 2;
		}
		else if( name == "Battle Destroye" )
		{
			if( text.find( "Leader" ) != -1 )
				index = 1;
		}
		else if( name == "Battle Commando" )
		{
			if( text.find( "Raider" ) != -1 )
				index = 1;
		}
		fn_004cbd87( name.mCharStr(), index, text );
		format.mTag( "ShipFullName", text.mCharStr() );
		tStringGroupTag tag( "VesselShipName" );
		tString formatString( tag.mGetString( 0 ) );
		format.mGenFormattedStr( text, formatString );
		text += "\n";
		if( strlen( specs.m_338 ) > 0 )
		{
			tString shipClass( specs.m_338 );
			if( shipClass.mStrLen() > 15 )
				shipClass.mEndStrAt( 15 );
			shipClass.mToUpper();
			tString value;
			fn_004cbd87( shipClass.mCharStr(), 0, value );
			format.mTag( "RefitName", value );
		}
		else
		{
			tString value;
			fn_004cbd87( "NoShipName", 0, value );
			format.mTag( "RefitName", value );
		}
		format.mTag( "Date", specs.m_5e0 + 0x8d7 );
		formatString = tag.mGetString( 1 );
		tString second;
		format.mGenFormattedStr( second, formatString );
		text += second;
		g_00925728 = text;

		if( m_04 == 0 )
		{
			for( int i = 0; i < 8; i++ )
			{
				if( strcmp( specs.m_138, g_00854fec[i] ) == 0 )
				{
					fn_004d33a8( 0x10000, i );
					break;
				}
			}
		}
		long turn = specs.m_380;
		if( turn > 5 )
			turn = 5;
		fn_004d33a8( 0x10001, turn );
		float cost =specs.m_384 * 2.5+ 0.5;
		fn_004d33a8( 0x10002, (long)( cost < 5.0f ? cost : 5.0f ) );

		tString line;
		tString stats;
		{
			tString vessel( m_0c[m_100c].m_pad + 2 );
			fn_004cbdae( "VesselStats", 0, "designation", vessel, line );
		}
		stats += line;
		stats += "\n";
		fn_004cbe85( "VesselStats", 1, "bpv", specs.m_5dc, line );
		stats += line;
		stats += "\n";
		fn_004cbf66( "VesselStats", 2, "moveratio", specs.m_384, line );
		stats += line;
		stats += "\n";
		fn_004cbe85( "VesselStats", 3, "turningclass", specs.m_380, line );
		stats += line;
		stats += "\n";
		fn_004cbe85( "VesselStats", 4, "crew", specs.m_3a4, line );
		stats += line;
		stats += "\n";
		fn_004cbe85( "VesselStats", 5, "marines", specs.m_398, line );
		stats += line;
		stats += "\n";
		stats += "\n";
		fn_004cbe85( "VesselStats", 6, "warp", specs.m_5d0 + specs.m_5d4 + specs.m_5d8, line );
		stats += line;
		stats += "\n";
		fn_004cbe85( "VesselStats", 7, "impulse", specs.m_5e8, line );
		stats += line;
		stats += "\n";
		fn_004cbe85( "VesselStats", 8, "auxiliary", specs.m_5ec, line );
		stats += line;
		stats += "\n";
		fn_004cbe85( "VesselStats", 9, "engine", specs.m_5d0 + specs.m_5d4 + specs.m_5d8 + specs.m_5e8 + specs.m_5ec, line );
		stats += line;
		stats += "\n";
		fn_004cbe85( "VesselStats", 10, "battary", specs.m_5f0, line );
		stats += line;
		stats += "\n";
		stats += "\n";
		fn_004cbe85( "VesselStats", 11, "transporters", specs.m_600, line );
		stats += line;
		stats += "\n";
		fn_004cbe85( "VesselStats", 12, "tractors", specs.m_604, line );
		stats += line;
		stats += "\n";
		fn_004cbe85( "VesselStats", 13, "shuttles", specs.m_580, line );
		stats += line;
		stats += "\n";
		fn_004cbe85( "VesselStats", 14, "fighters", specs.m_5a4[0] + specs.m_5a4[1] + specs.m_5a4[2] + specs.m_5a4[3], line );
		stats += line;
		stats += "\n";
		stats += "\n";
		if( specs.m_3c4 > 0 )
		{
			fn_004cbe85( "VesselStats", 15, "cloaking", specs.m_3c4, line );
			stats += line;
			stats += "\n";
		}
		int i;
		for( i = 0; i < 0x36; i++ )
		{
			int count = fn_004ce194( i );
			if( count > 0 )
			{
				tFormatStr weapon;
				weapon.mTag( "count", (long)count );
				weapon.mTag( "shipNdx", (long)i );
				tStringGroupTag weaponTag( "WeaponCount" );
				tString weaponFormat( weaponTag.mGetString( 0 ) );
				tString value;
				weapon.mGenFormattedStr( value, weaponFormat );
				stats += value;
				stats += "\n";
			}
		}
		g_00925768 = stats;

		for( i = 0; i < 6; i++ )
		{
			tString value;
			long shield = specs.m_3ac[i];
			value.mAppendInt32s( shield + shield );
			g_00925548[i] = value;
		}
	}
	else
	{
		g_009257e8 = m_100c;
		tString title( "HULL TYPE: " );
		title += m_0c[m_100c].m_pad;
		g_009257a8 = title;
	}
}
