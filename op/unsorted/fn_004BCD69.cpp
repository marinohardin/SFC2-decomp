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
















// The analysis names this address for tValueBase, whose destructor it inlines three times.
// FUNCTION: STARFLEETOP 0x004bcd7d
fn_004bcf06_owner::~fn_004bcf06_owner()
{
	fn_004d35bf( "ClassList", false );
	fn_004d35bf( "HullDropList", false );
	fn_004d35bf( "RaceDropList", false );
}

// FUNCTION: STARFLEETOP 0x004bcf06
void fn_004bcf06_owner::fn_004bcf06(int a1)
{
	((tValueIntStat *)&m_58)->fn_004cf594(a1);
}
