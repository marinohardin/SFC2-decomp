// Unit:      unsorted/fn_004B6000.cpp
// Functions: 0x004b6248 to 0x004b6359, 6 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)
#include "Tiger/tstring.h"
#include "unsorted/tValueI.h"
#include "unsorted/fn_004b550b_owner.h"

// FUNCTION: STARFLEETOP 0x004b6248
void fn_004b550b_owner::fn_004b6248()
{
	if( !m_10c && !m_fc )
	{
		if( m_108 == 2 )
		{
			m_108 = 3;
			m_f8->fn_004be86a( "HETBackground", 2.0f, 0, -100 );
		}
		m_10c = true;
	}
}

// FUNCTION: STARFLEETOP 0x004b6298
void fn_004b550b_owner::fn_004b6298()
{
	if( !m_10c && !m_fc )
	{
		if( m_108 == 3 )
		{
			m_108 = 2;
			m_f8->fn_004be86a( "HETBackground", 2.0f, 0, 100 );
		}
		m_10c = true;
	}
}

// The class is in the header; empty lines keep the line numbers.
#include "unsorted/fn_004b62e8_owner.h"








// FUNCTION: STARFLEETOP 0x004b62e8
void fn_004b62e8_owner::fn_004b62e8(char a1)
{
	m_1f7 = a1;
}

// The class is in the header; empty lines keep the line numbers.
#include "unsorted/fn_004b62f5_owner.h"








// FUNCTION: STARFLEETOP 0x004b62f5
void fn_004b62f5_owner::fn_004b62f5(const char * a1)
{
	m_1a8 = a1;
}

// The class is in the header; empty lines keep the line numbers.
#include "unsorted/fn_004b634c_owner.h"








// FUNCTION: STARFLEETOP 0x004b634c
void fn_004b634c_owner::fn_004b634c(char a1)
{
	m_208 = a1;
}

// The class is in the header; empty lines keep the line numbers.
#include "unsorted/fn_004b6359_owner.h"








// FUNCTION: STARFLEETOP 0x004b6359
char fn_004b6359_owner::fn_004b6359()
{
	return m_208;
}
