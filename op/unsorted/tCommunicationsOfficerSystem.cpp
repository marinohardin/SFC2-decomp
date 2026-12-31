//	tCommunicationsOfficerSystem.cpp: the communications officer's system.
// Evidence:  class (RTTI, vftable 0x0079b6f8, base tOfficerSystem; original file unknown)

#include <vector>
#include "unsorted/tOfficerSystem.h"
#include "unsorted/tValueI.h"

// MATCH-ONLY: both constructors are inline in the original; unsorted/tValueBase.h declares them out
// of line for other units' sake. Only with both inline here does VC6 call tValueI<tString>'s
// constructor (0x0043d2ef) for the first two members below and expand it for the third.
inline tNotifier::tNotifier()
{
}

inline tValueBase::tValueBase()
{
}

#include "unsorted/tCommunicationsOfficerSystem.h"











































// FUNCTION: STARFLEETOP 0x0043aaab
tCommunicationsOfficerSystem::tCommunicationsOfficerSystem(fn_owner_type *param_1, tIndividualShipSystem *param_2, const tShipSystemEntry *param_3, int param_4)
    : tOfficerSystem(param_1, param_2, param_3, param_4)
{
    int i;

    field_c4 = "";
    field_104 = "";
    field_144 = "";
    field_184 = 0;
    field_188 = 0;
    field_c0 = 0;
    for (i = 0; i < 5; i++)
    {
        field_18c[i] = true;
        field_194[i] = 0;
    }
    field_18c[4] = false;
    field_1a8 = 0;
    for (i = 0; i < 20; i++)
    {
        field_1ac[i].field_00 = -1;
        field_1ac[i].field_5c = 0;
    }
}

// The implicit destructor of its value members.
// FUNCTION: STARFLEETOP 0x0043ac79 ??1?$tValueI@VtString@@@@UAE@XZ

// The implicit constructor of the entries of field_1ac.
// FUNCTION: STARFLEETOP 0x0043acb4 ??0fn_0043acb4_Object@@QAE@XZ

// The implicit destructor of the entries of field_1ac.
// FUNCTION: STARFLEETOP 0x0043acd2 ??1fn_0043acb4_Object@@QAE@XZ

// FUNCTION: STARFLEETOP 0x0043ac5d
// FUNCTION: STARFLEETOP 0x0043ace5
tCommunicationsOfficerSystem::~tCommunicationsOfficerSystem()
{
    while (field_b0.size() != 0)
    {
        delete field_b0.back();
        field_b0.pop_back();
    }
    field_b0.erase(field_b0.begin(), field_b0.end());
}
