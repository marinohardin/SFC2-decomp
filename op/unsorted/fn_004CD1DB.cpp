// Unit:      unsorted/fn_004CD1DB.cpp
// Functions: 0x004cd1db to 0x004cd739, 6 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)

#include "unsorted/tShipUI.h"
#include "unsorted/fn_0040a621_List.h"
#include "unsorted/tVisObject.h"
#include "unsorted/fn_004D3143.h"
#include "unsorted/tA3WeaponButton.h"
#include <string.h>

class fn_004d3609_record;
class fn_004d3ef7_object;
fn_004d3ef7_object *fn_004d3232( long arg1, long arg2, long arg3, long arg4, long arg5 );
void fn_004d3306( long arg1 );
void fn_004d3609( fn_004d3609_record *arg1, long arg2, long arg3 );
void fn_007364c0( char *aDest, const char *aSource );
void fn_007364d0( char *aDest, const char *aSource );
int fn_0046abb9();
int fn_0046abc5();
extern fn_0040a621_List g_008949a0;
// The names of the 25 weapon buttons ("Weapon1" first), of the four other system buttons
// ("Sensors" first) and of the system types ("PHOTON" first).
extern const char *g_0084fdcc[25];
extern const char *g_0084fe78[4];
extern const char *g_00850040[];

// Lists the vessels of a race and hull class, those of race 0 when it has none, and shows the first.
// FUNCTION: STARFLEETOP 0x004cd1db
void tShipUI::fn_004cd1db( int a, int b, int c, int d )
{
	m_04 = a;
	m_08 = b;
	m_1014 = d;
	m_1024 = c;
	m_100c = 0;
	m_1010 = g_008949a0.fn_0040a6cd( a, b, (char *)m_0c, 0x80, 0x20 );
	if( m_1010 == 0 )
		m_1010 = g_008949a0.fn_0040a6cd( 0, b, (char *)m_0c, 0x80, 0x20 );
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
		g_008949a0.fn_0040a621( m_0c[m_100c].m_pad, &specs );
		fn_004d3609( (fn_004d3609_record *)&specs, (long)"HULL_", (long)name );
		if( m_1100 )
			fn_007364d0( name, "_VL" );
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
			fn_007364c0( (char *)m_1018, name );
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
			found = g_008949a0.fn_0040a621( m_0c[m_100c].m_pad, &specs );
		else
			found = g_008949a0.fn_0040a621( (const char *)a, &specs );
		fn_004d3609( (fn_004d3609_record *)&specs, (long)"WEAPONS_", (long)name );
		if( m_1100 )
			fn_007364d0( name, "_VL" );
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
			fn_007364c0( (char *)m_101c, name );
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
