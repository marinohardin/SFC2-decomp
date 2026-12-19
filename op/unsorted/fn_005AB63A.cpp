// Placeholder written by tools/units.py. Delete this block when the unit's first
// function lands; the generator never touches a file with content.
// Unit:      unsorted/fn_005AB63A.cpp
// Functions: 0x005ab63a to 0x005ab63a, 1 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)

#include "Switch/AsyncProcedure.h"

// HYPOTHESIS: the object the procedure works for; only the members called here are known.
class fn_005ab63a_target
{
public:
	void fn_005ba488();
};

// HYPOTHESIS: a callback of a procedure derived from tAsyncProcedure; its class is not recovered and
// the argument is not read.
class fn_005ab63a_owner : public nSwitch::tAsyncProcedure
{
public:
	void fn_005ab63a( int param_1 );

	char	pad44[4];
	fn_005ab63a_target	*m_48;
};

// FUNCTION: STARFLEETOP 0x005ab63a
void fn_005ab63a_owner::fn_005ab63a( int param_1 )
{
	m_48->fn_005ba488();
	fn_00719050();
}
