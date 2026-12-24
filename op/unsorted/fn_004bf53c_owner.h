//	fn_004bf53c_owner.h: the class of 0x004bf53c.
// Evidence:  calls (original name and file unknown)

#ifndef fn_004bf53c_owner_h
#define fn_004bf53c_owner_h 1

#include <map>
#include "Tiger/tstring.h"
#include "unsorted/fn_00571a58_owner.h"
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

#endif	// fn_004bf53c_owner_h
