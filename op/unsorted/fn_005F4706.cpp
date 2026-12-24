// Unit:      unsorted/fn_005F4706.cpp
// Functions: 0x005f4706 to 0x005f4734, 2 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)

#include "Common/Log/LogStream.h"
#include "Switch/AsyncProcedure.h"

// HYPOTHESIS: the object the procedure works for; only the members called here are known.
class fn_005f4706_target
{
public:
	void fn_005f6615();
};

// HYPOTHESIS: a callback of a procedure derived from tAsyncProcedure; its class is not recovered and
// the argument is not read.
class fn_005f4706_owner : public nSwitch::tAsyncProcedure
{
public:
	void fn_005f4706( int param_1 );

	fn_005f4706_target	*m_44;
};

// FUNCTION: STARFLEETOP 0x005f4706
void fn_005f4706_owner::fn_005f4706( int param_1 )
{
	nLog::info << "MetaClient: kRepairShipsResponse" << nLog::report;
	fn_00719050();
	m_44->fn_005f6615();
}
