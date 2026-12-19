// Placeholder written by tools/units.py. Delete this block when the unit's first
// function lands; the generator never touches a file with content.
// Unit:      unsorted/fn_005F45E5.cpp
// Functions: 0x005f45e5 to 0x005f45e5, 1 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)

#include "Common/Log/LogStream.h"
#include "Switch/AsyncProcedure.h"

// HYPOTHESIS: the object the procedure works for; only the members called here are known.
class fn_005f45e5_target
{
public:
	void fn_005f6693();
};

// HYPOTHESIS: a callback of a procedure derived from tAsyncProcedure; its class is not recovered and
// the argument is not read.
class fn_005f45e5_owner : public nSwitch::tAsyncProcedure
{
public:
	void fn_005f45e5( int param_1 );

	fn_005f45e5_target	*m_44;
};

// FUNCTION: STARFLEETOP 0x005f45e5
void fn_005f45e5_owner::fn_005f45e5( int param_1 )
{
	nLog::info << "MetaClient: kCharacterChanged (SupplyDock)" << nLog::report;
	fn_00719050();
	m_44->fn_005f6693();
}
