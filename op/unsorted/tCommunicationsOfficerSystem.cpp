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

// HYPOTHESIS: an element of the array at +0x1ac, 0x60 bytes; its real name is not recovered. The
// implicit constructor (0x0043acb4, 30 bytes) and destructor (0x0043acd2, 19 bytes) have the sizes
// of one array construction and destruction each, and two tStrings fit. Whether the strings start
// at +0x4 or +0x8 is not known.
struct fn_0043acb4_Object
{
    long field_00;
    long field_04;
    tString field_08[2];
    long field_58;
    long field_5c;
};

typedef char fn_0043acb4_Object_size_is_0x60[ sizeof( fn_0043acb4_Object ) == 0x60 ? 1 : -1 ];

// HYPOTHESIS: what the vector at +0xb0 points to; its real name is not recovered. The destructor
// (0x0043ace5) deletes each one: a tString at +0x4 is destroyed and the memory freed, with no
// virtual call. Members after the string, if any, are not known.
struct fn_0043ace5_Object
{
    long field_00;
    tString field_04;
};

class tCommunicationsOfficerSystem : public tOfficerSystem
{
public:
    tCommunicationsOfficerSystem(fn_owner_type *param_1, tIndividualShipSystem *param_2, const tShipSystemEntry *param_3, int param_4);
    // body at 0x0043ace5
    virtual ~tCommunicationsOfficerSystem();

    std::vector<fn_0043ace5_Object *> field_b0;
    long field_c0;
    tValueI<tString> field_c4;
    tValueI<tString> field_104;
    tValueI<tString> field_144;
    long field_184;
    long field_188;
    bool field_18c[5];
    long field_194[5];
    long field_1a8;
    fn_0043acb4_Object field_1ac[20];
};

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
