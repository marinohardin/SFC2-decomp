// Unit:      unsorted/fn_004BF505.cpp
// Functions: 0x004bf505 to 0x004bf5c8, 7 in op/UNITS.tsv
// Evidence:  marker (functions with no unit or class evidence from an object start the exe shows; original file unknown)
// Profile:   game-release (harness/units.json)

#include <map>
#include "Tiger/tstring.h"
#include "unsorted/fn_00571a58_owner.h"

// tActionBase and tEventAction are in unsorted/tActionBase.h; empty lines keep the line numbers.
#include "unsorted/tActionBase.h"





















// HYPOTHESIS: class unknown; only the members the function below needs. The map's type follows
// from its tString key and the pointer it is assigned, the vector from the push_back it calls.
class fn_004bf53c_owner
{
public:
	void fn_004bf53c(long param_1, const char *param_2, long param_3);
	// MATCH-ONLY: the original appends a copy of the pointer and keeps its own in a register.
	void Append(tEventAction *pAction) { m18.fn_00571a69((int)&pAction); }

	char m00[4];
	std::map<tString, tEventAction*> m04;
	fn_00571a58_owner m18;
	long m28;
};

// FUNCTION: STARFLEETOP 0x004bf53c
void fn_004bf53c_owner::fn_004bf53c(long param_1, const char *param_2, long param_3)
{
	tEventAction *pAction = new tEventAction(m28);
	pAction->m20 = param_1;
	pAction->m24 = param_3;
	Append(pAction);
	m04[param_2] = pAction;
}

// FUNCTION: STARFLEETOP 0x004bf5c8
tEventAction::tEventAction(long param_1)
{
	m1c = param_1;
	m18 = 0;
	m20 = 0;
	m24 = 0;
}
