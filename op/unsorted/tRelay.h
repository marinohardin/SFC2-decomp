//	unsorted/tRelay.h
//
//	tRelay, the base of the metaclient relays, the server relays and tMetaClientPanel. Its
//	functions are in unsorted/tRelay.cpp.
//
//	Name from the exe's RTTI (.?AVtRelay@@); its base nSwitch::tAsyncDataHandler from the RTTI
//	hierarchy and the destructor (STARFLEETOP 0x005d3bf7 ends in tAsyncDataHandler's); its size
//	(0xd0) from the class recovery and from tMessengerRelayC and tPlayerRelayC, which add no
//	member and are allocated with 0xd0 bytes (0x0060185b, 0x006001a8). The slots are its vtable
//	at 0x007b49bc.

#if !defined( tRelay_h )
#define tRelay_h

#include "Common/Thread/Optex.h"
#include "Switch/AsyncDataHandler.h"

class tRelay : public nSwitch::tAsyncDataHandler
{
public:
	tRelay();								// STARFLEETOP 0x005d3b7c
	virtual ~tRelay();						// STARFLEETOP 0x005d3bf7

	// Slot 4 is 0x005d80e0, an empty body the linker shares with other classes.
	virtual void	fn_slot4( void );
	// Slot 13 (0x005d3c14), the first slot this class adds. The derived relays' slot 3 calls it
	// with no argument under the optex at +0xb8.
	// HYPOTHESIS: no argument and no result; only those calls confirm it.
	virtual void	fn_005d3c14( void );

protected:
	// +0xb8: the lock the derived relays' slots take (tCharacterRelayS's 0x0059a622 and the six
	// alike, tDataBaseHandler's 0x00574f77, tMissionRelayC's 0x005eff00); the destructor of
	// tMissionRelayC does not destroy it, so it is this class's.
	tOptex	field_b8;
	// +0xcc: not recovered.
	int32u	field_cc;
};

typedef char tRelay_size_is_0xd0[sizeof(tRelay) == 0xd0 ? 1 : -1];

#endif
