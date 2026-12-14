#ifndef tMessengerRelayCreator_h
#define tMessengerRelayCreator_h

#include "unsorted/tMetaClientCreator.h"
#include "unsorted/tRelay.h"

// Name from the exe's RTTI; base tRelay from the RTTI hierarchy, the slots from its vtable at
// 0x007b5d38. It adds no member: tMessengerRelayCreator::vfunction3 allocates 0xd0 bytes.
class tMessengerRelayC : public tRelay {
public:
    tMessengerRelayC();                         // STARFLEETOP 0x00601669
    virtual ~tMessengerRelayC();                // STARFLEETOP 0x00601697
    // Slot 3 is 0x005eff00, the body tMissionRelayC's vfunction4 shares.
    virtual bool fn_slot3( void );
    // Slot 4 (0x006016e0).
    virtual void fn_slot4( void );
};

typedef char tMessengerRelayC_size_is_0xd0[ sizeof( tMessengerRelayC ) == 0xd0 ? 1 : -1 ];

// HYPOTHESIS: derives from tMetaClientCreator: it is 0x44 bytes and its users call the inherited
// function at 0x00607460 on it (0x006084e4).
class tMessengerRelayCreator : public tMetaClientCreator {
public:
    tMessengerRelayCreator();
    virtual ~tMessengerRelayCreator();
    virtual void vfunction3();
};

typedef char tMessengerRelayCreator_size_is_0x44[ sizeof( tMessengerRelayCreator ) == 0x44 ? 1 : -1 ];

#endif
