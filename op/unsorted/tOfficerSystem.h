//	tOfficerSystem.h: tOfficerSystem, the repairable ship system every officer system
//	(captain, science, communications, engineering, helm, security, weapons) derives from.
// Evidence:  class (RTTI; vftable 0x0079b0a0, slots 99..105 its own; original file unknown)

#ifndef tOfficerSystem_h
#define tOfficerSystem_h 1

#include "unsorted/tIndividualShipSystem.h"
#include "Tiger/tstring.h"

class tOfficerSystem : public tRepairableShipSystem
{
public:
    // body at 0x0043a2b3; tCommunicationsOfficerSystem's constructor (0x0043aaab) passes its own
    // four arguments on. HYPOTHESIS: the types, which are tHullSystem's (0x00439c49).
    tOfficerSystem(fn_owner_type *param_1, int param_2, int *param_3, int param_4);
    // MATCH-ONLY: no such constructor is known in the exe; the units that construct a derived
    // class only to have its vftable emitted (tCaptainOfficerSystem.cpp) use it.
    tOfficerSystem();
    // body at 0x0043a4dc; inline below, as the derived destructors hold a copy of it (0x0043a830).
    virtual ~tOfficerSystem();
    // vftable slot 22 (body at 0x0043a536): tRepairableShipSystem's, then field_80 under
    // the name "fOfficerRank".
    virtual unsigned mStreamOutSystemSpecificData(tSFCStream &s, unsigned int aFlags, unsigned int mode);
    // vftable slot 99 (body at 0x0044e547); stores its argument into field_80.
    virtual void vfunction100(long param_1);
    // vftable slot 100 (body at 0x0043a499); returns field_80.
    virtual long vfunction101();
    // HYPOTHESIS: vftable slots 101 and 102 store and return field_84; their bodies are
    // tCloakSystem's (0x004382be, 0x0043a4a0), which the linker kept once.
    virtual void vfunction102(int param_1);
    virtual int vfunction103();
    // vftable slot 103 (body at 0x0043a520); passes field_80 to slot 94 of the object at
    // 0x0092deb4.
    virtual void vfunction104();
    // vftable slot 104 (body at 0x0043a4a7); assigns its argument to field_88.
    virtual void vfunction105(const tString& param_1);
    // HYPOTHESIS: vftable slot 105 (body at 0x0043a4b9); returns field_88's address.
    virtual tString* vfunction106();

    // +0x7c is tRepairableShipSystem's tail padding: the double at +0x48 makes the base 0x80.
    // HYPOTHESIS: the type; saved as "fOfficerRank" by slot 22.
    long field_80;
    int field_84;
    tString field_88;
};

inline tOfficerSystem::~tOfficerSystem()
{
}

// HYPOTHESIS: the size; tString is 0x28, and tEngineeringOfficerSystem's slot 38 (0x0043b534)
// reads its own members from +0xb0 on.
typedef char tOfficerSystem_size_is_0xb0[ sizeof( tOfficerSystem ) == 0xb0 ? 1 : -1 ];

#endif	// tOfficerSystem_h
