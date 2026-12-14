//	tCaptainOfficerSystem.cpp: the captain's officer system.
// Evidence:  class (RTTI; original file unknown)

#include "unsorted/tOfficerSystem.h"

// The class adds nothing the destructor has to destroy: it holds tOfficerSystem's and
// tRepairableShipSystem's inline destructors and nothing else.
class tCaptainOfficerSystem : public tOfficerSystem
{
public:
    virtual ~tCaptainOfficerSystem();
};

// FUNCTION: STARFLEETOP 0x0043a814
// FUNCTION: STARFLEETOP 0x0043a830
tCaptainOfficerSystem::~tCaptainOfficerSystem()
{
}

// MATCH-ONLY: the compiler emits a class's vftable, and with it the deleting destructor
// (0x0043a814), only in a unit that constructs the class. The original constructs it inline in
// 0x0043a591, which is not recovered; this is that use until it is.
tCaptainOfficerSystem* fn_new_captain_officer_system()
{
    return new tCaptainOfficerSystem;
}
