// Unit:      unsorted/nAsyncMapProcedures__tAssignCombatDamagePrestige.cpp
// Functions: 0x005a8f20 to 0x005a8f20, 1 in op/UNITS.tsv
// Evidence:  class (functions of this class outside every evidenced unit; original file unknown)
// Profile:   game-release (harness/units.json)

#include "Switch/AsyncProcedure.h"
#include "Common/Database/DatabaseID.h"

// HYPOTHESIS: only what the destructor needs is declared: the member at +0x48, after four
// bytes of which nothing is known here.
namespace nAsyncMapProcedures { class tAssignCombatDamagePrestige : public nSwitch::tAsyncProcedure
	{
	public:
		virtual ~tAssignCombatDamagePrestige();

	protected:
		int32 field_44;
		nDatabase::tID field_48;
	};
}

// FUNCTION: STARFLEETOP 0x005a8f20
nAsyncMapProcedures::tAssignCombatDamagePrestige::~tAssignCombatDamagePrestige()
{
}
