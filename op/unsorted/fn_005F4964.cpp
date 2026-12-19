// Placeholder written by tools/units.py. Delete this block when the unit's first
// function lands; the generator never touches a file with content.
// Unit:      unsorted/fn_005F4964.cpp
// Functions: 0x005f4964 to 0x005f4964, 1 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)

#include "Common/Log/LogStream.h"
#include "Switch/AsyncProcedure.h"

// HYPOTHESIS: the object the procedure works for; only the members called here are known.
class fn_005f4964_target
{
public:
	void fn_005f6615();
};

// HYPOTHESIS: a callback of a procedure derived from tAsyncProcedure; its class is not recovered and
// the argument is not read.
class fn_005f4964_owner : public nSwitch::tAsyncProcedure
{
public:
	void fn_005f4964( int param_1 );

	fn_005f4964_target	*m_44;
};

// FUNCTION: STARFLEETOP 0x005f4964
void fn_005f4964_owner::fn_005f4964( int param_1 )
{
	nLog::info << "MetaClient: kUpdateStoresResponse" << nLog::report;
	fn_00719050();
	m_44->fn_005f6615();
}
