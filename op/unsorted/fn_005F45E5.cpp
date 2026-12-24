// Unit:      unsorted/fn_005F45E5.cpp
// Functions: 0x005f45e5 to 0x005f45e5, 1 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)

#include "Common/Log/LogStream.h"
#include "Switch/AsyncProcedure.h"

#include "unsorted/fn_005f45e5_owner.h"
















// FUNCTION: STARFLEETOP 0x005f45e5
void fn_005f45e5_owner::fn_005f45e5( int param_1 )
{
	nLog::info << "MetaClient: kCharacterChanged (SupplyDock)" << nLog::report;
	fn_00719050();
	m_44->fn_005f6693();
}
