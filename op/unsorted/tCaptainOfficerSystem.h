//	tCaptainOfficerSystem.h: the captain's officer system.
// Evidence:  class (RTTI; original file unknown)

#ifndef tCaptainOfficerSystem_h
#define tCaptainOfficerSystem_h 1

#include "unsorted/tOfficerSystem.h"

// The class adds nothing the destructor has to destroy: it holds tOfficerSystem's and
// tRepairableShipSystem's inline destructors and nothing else.
class tCaptainOfficerSystem : public tOfficerSystem
{
public:
    // Inline in 0x0043a591, which calls the base's constructor and stores this class's vftable.
    tCaptainOfficerSystem(fn_owner_type* pOwner, tIndividualShipSystem* pGroup, const tShipSystemEntry* pEntry, int nFlag)
        : tOfficerSystem(pOwner, pGroup, pEntry, nFlag) {}
    virtual ~tCaptainOfficerSystem();
};

// 0x0043a591 allocates 0xb0 bytes for it.
typedef char tCaptainOfficerSystem_size_is_0xb0[ sizeof( tCaptainOfficerSystem ) == 0xb0 ? 1 : -1 ];

#endif	// tCaptainOfficerSystem_h
