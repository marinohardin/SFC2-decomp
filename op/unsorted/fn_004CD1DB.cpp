// Unit:      unsorted/fn_004CD1DB.cpp
// Functions: 0x004cd1db to 0x004cd739, 6 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)

#include "unsorted/tShipUI.h"
#include "unsorted/fn_0040a621_List.h"
#include "unsorted/tVisObject.h"

class fn_004d3ef7_object;
fn_004d3ef7_object *fn_004d3232( long arg1, long arg2, long arg3, long arg4, long arg5 );
int fn_0046abb9();
int fn_0046abc5();
extern fn_0040a621_List g_008949a0;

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
