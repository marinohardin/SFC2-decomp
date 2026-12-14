#ifndef tPlayerRelayCCreator_h
#define tPlayerRelayCCreator_h

#include "unsorted/tMetaClientCreator.h"
#include "unsorted/tRelay.h"

// Name from the exe's RTTI; base tRelay from the RTTI hierarchy, the slots from its vtable at
// 0x007b5bfc. It adds no member: tPlayerRelayCCreator::vfunction3 allocates 0xd0 bytes.
class tPlayerRelayC : public tRelay {
public:
    tPlayerRelayC();                            // STARFLEETOP 0x005ff9d4
    virtual ~tPlayerRelayC();                   // STARFLEETOP 0x005ffa02
    // Slot 3 (0x005ffa4b).
    virtual bool fn_slot3( void );
    // Slot 4 (0x005ffd11).
    virtual void fn_slot4( void );
};

typedef char tPlayerRelayC_size_is_0xd0[ sizeof( tPlayerRelayC ) == 0xd0 ? 1 : -1 ];

// HYPOTHESIS: derives from tMetaClientCreator: it is 0x44 bytes and its users call the inherited
// function at 0x00607460 on it (0x006084e4).
class tPlayerRelayCCreator : public tMetaClientCreator {
public:
    tPlayerRelayCCreator();
    virtual ~tPlayerRelayCCreator();
    virtual void vfunction3();
};

typedef char tPlayerRelayCCreator_size_is_0x44[ sizeof( tPlayerRelayCCreator ) == 0x44 ? 1 : -1 ];

#endif
