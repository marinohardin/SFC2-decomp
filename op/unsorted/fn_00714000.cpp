// Unit:      unsorted/fn_00714000.cpp
// Functions: 0x00714000 to 0x00714190, 7 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   sdk-release (harness/units.json)

#define SWITCH_UNNAMED_MEMBERS 1
#include "Switch/Switch.h"
#include "Switch/SwitchDirectory.h"

// FUNCTION: STARFLEETOP 0x00714000
void nSwitch::tSwitch::fn_00714000( tAddress* destination, int flags, const nDataStore::tStreamable* object )
{
	f_b8.Get()->fn_0071faa0( destination, flags, object );
}

// FUNCTION: STARFLEETOP 0x00714130
std::list< tCallback< long >* >::iterator nSwitch::tSwitch::fn_00714130( tCallback< long >* callback )
{
	return f_b8.Get()->fn_0071fe60( callback );
}

// The classes are in unsorted/fn_00714170_owner.h; empty lines keep the line numbers.
#include "unsorted/fn_00714170_owner.h"

































// FUNCTION: STARFLEETOP 0x00714170
void fn_00714170_owner::fn_00714170()
{
	m_b4->vfunction19();
}

// The classes are in unsorted/fn_00714180_owner.h; empty lines keep the line numbers.
#include "unsorted/fn_00714180_owner.h"


































// FUNCTION: STARFLEETOP 0x00714180
void fn_00714180_owner::fn_00714180()
{
	m_b4->vfunction20();
}
