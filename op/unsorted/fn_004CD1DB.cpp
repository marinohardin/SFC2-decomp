// Unit:      unsorted/fn_004CD1DB.cpp
// Functions: 0x004cd1db to 0x004cd739, 6 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)

#include "unsorted/tShipUI.h"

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
