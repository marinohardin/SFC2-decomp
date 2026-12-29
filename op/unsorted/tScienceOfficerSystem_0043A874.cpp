//	tScienceOfficerSystem_0043A874.cpp: tScienceOfficerSystem's destructor.
// Evidence:  page (RTTI names the class; original file unknown)

#include "unsorted/tScienceOfficerSystem.h"

// The class adds nothing the destructor has to destroy: it holds tOfficerSystem's and
// tRepairableShipSystem's inline destructors and nothing else.
// FUNCTION: STARFLEETOP 0x0043a874
// FUNCTION: STARFLEETOP 0x0043a890
tScienceOfficerSystem::~tScienceOfficerSystem()
{
}

// MATCH-ONLY: the compiler emits a class's vftable, and with it the deleting destructor
// (0x0043a874), only in a unit that constructs the class. The original constructs it inline in
// code that is not recovered; this is that use until it is (as in tCaptainOfficerSystem.cpp).
tScienceOfficerSystem* fn_new_science_officer_system(fn_owner_type* pOwner, tIndividualShipSystem* pGroup, const tShipSystemEntry* pEntry, int nFlag)
{
    return new tScienceOfficerSystem(pOwner, pGroup, pEntry, nFlag);
}
