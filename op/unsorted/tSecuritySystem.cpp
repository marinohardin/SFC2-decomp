// Unit:      unsorted/tSecuritySystem.cpp
// Functions: 0x004495fb to 0x004495fb, 1 in op/UNITS.tsv
// Evidence:  class (functions of this class outside every evidenced unit; original file unknown)
// Profile:   game-release (harness/units.json)

#include "unsorted/tIndividualShipSystem.h"

// HYPOTHESIS: aRecord's type is not known; the constructor reads two levels from it, its second
// and third integers.
class tSecuritySystem : public tRepairableShipSystem
{
public:
    tSecuritySystem(fn_owner_type* aOwner, int aParent, const int* aRecord, int aUnused);
};

// FUNCTION: STARFLEETOP 0x004495fb
tSecuritySystem::tSecuritySystem(fn_owner_type* aOwner, int aParent, const int* aRecord, int aUnused)
{
    field_78 = 0;
    field_28 = aParent;
    field_2c = aOwner;
    field_0c = 0x53;
    field_1c = 0x14;
    vfunction94(6, -1);
    // MATCH-ONLY: a direct call on this in a constructor binds statically; the original calls
    // both through the vftable.
    tIndividualShipSystem* system = this;
    system->vfunction49(aRecord[2] - field_14);
    system->vfunction47(aRecord[1] - field_10);
}
