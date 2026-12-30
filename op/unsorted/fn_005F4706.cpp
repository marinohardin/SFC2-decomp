// Unit:      unsorted/fn_005F4706.cpp
// Functions: 0x005f4706 to 0x005f4734, 2 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)

#include "Common/Log/LogStream.h"
#include "Switch/AsyncProcedure.h"

#include "unsorted/fn_005f4706_owner.h"
















// FUNCTION: STARFLEETOP 0x005f4706
void fn_005f4706_owner::fn_005f4706( int param_1 )
{
	nLog::info << "MetaClient: kRepairShipsResponse" << nLog::report;
	fn_00719050();
	m_44->fn_005f6615();
}

#include <xlocale>

// FUNCTION: STARFLEETOP 0x005f4734 _$E27

// MATCH-ONLY: the use makes the unit emit the initializer of std::ctype<unsigned short>::id.
std::locale::id* fn_emit_005f4734()
{
	return &std::ctype<unsigned short>::id;
}
