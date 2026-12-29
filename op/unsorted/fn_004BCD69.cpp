// The class is in unsorted/fn_004bcd69_class.h; empty lines keep the line numbers.
#include "unsorted/fn_004bcd69_class.h"










// FUNCTION: STARFLEETOP 0x004bcd69
fn_004bcd69_class::fn_004bcd69_class()
{
    field_10 = 0;
    field_00 = 1;
    field_04 = 25;
}

#include <vector>

#include "Tiger/tstring.h"
#include "unsorted/tDropListData.h"
#include "unsorted/fn_004D3143.h"	// fn_004d35bf
#include "unsorted/tShadowBase.h"	// tValueIntStat

// The class is in unsorted/fn_004bcf06_owner.h; empty lines keep the line numbers.
#include "unsorted/fn_004bcf06_owner.h"
#include "unsorted/fn_00481a1c_List.h"
#include "unsorted/fn_004cf594_class.h"

extern fn_00481a1c_List g_008949a0;












// The analysis names this address for tValueBase, whose destructor it inlines three times.
// FUNCTION: STARFLEETOP 0x004bcd7d
fn_004bcf06_owner::~fn_004bcf06_owner()
{
	fn_004d35bf( "ClassList", false );
	fn_004d35bf( "HullDropList", false );
	fn_004d35bf( "RaceDropList", false );
}

// Fills the class list with "Random" and, when both a race and a hull are chosen, with the names
// of the ship types that have them.
// FUNCTION: STARFLEETOP 0x004bce26
void fn_004bcf06_owner::fn_004bce26()
{
	m_a4.clear();
	tString text( "Random" );
	m_a4.push_back( text );
	if ( m_00.m18.field_00 && m_2c.m18.field_00 )
	{
		int race = m_00.m18.field_00 - 1;
		int hull = m_2c.m18.field_00 - 1;
		char *buffer = new char[0x1000];
		int count = g_008949a0.dc_GetNamesOfMatchingSpecs( race, hull, buffer, 0x80, 0x20 );
		for ( int i = 0; i < count; i++ )
		{
			text = buffer + i * 0x20;
			m_a4.push_back( text );
		}
		delete [] buffer;
	}
	else
		((tValueIntStat *)&m_58)->fn_004cf594( 0 );
	((fn_004cf594_class *)&m_58)->fn_004c2288();
}

// FUNCTION: STARFLEETOP 0x004bcf06
void fn_004bcf06_owner::fn_004bcf06(int a1)
{
	((tValueIntStat *)&m_58)->fn_004cf594(a1);
}

// FUNCTION: STARFLEETOP 0x004bcf15
void fn_004bcf06_owner::fn_004bcf15(int a1)
{
	if (a1 != m_00.m18.field_00)
	{
		((tValueIntStat *)&m_00)->fn_004cf594(a1);
		fn_004bce26();
	}
}

// FUNCTION: STARFLEETOP 0x004bcf32
void fn_004bcf06_owner::fn_004bcf32(int a1)
{
	if (a1 != m_2c.m18.field_00)
	{
		((tValueIntStat *)&m_2c)->fn_004cf594(a1);
		fn_004bce26();
	}
}

// Copies the five words in and tells the notifiees.
// FUNCTION: STARFLEETOP 0x004bcf52
void tValue<tListData>::vfunction2( tListData param_1 )
{
	*(tListData *)&m18 = param_1;
	fn_006712c0( 3, 0 );
}
