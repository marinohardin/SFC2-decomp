//	tMessengerRelayS.h
#if !defined( tMessengerRelayS_h )
#define tMessengerRelayS_h

#include "unsorted/tRelay.h"

namespace nSwitch { class tAsyncProcedure; }

// Name from the exe's RTTI.
// The base is tRelay: the vtable at 0x007b4704 keeps tRelay's slot 13 (0x005d3c14) and
// tAsyncDataHandler's slot 11 (0x0071b620), and this slot locks tRelay's optex at +0xb8.
class tMessengerRelayS : public tRelay
{
public:
	tMessengerRelayS();
	virtual void fn_slot4();
	// Slot 3 is 0x005eff00, a body the linker shares with tMissionRelayC.
	virtual bool fn_slot3();
	void fn_005cf1af( nSwitch::tAsyncProcedure** result );

	// +0xd0: not recovered; the factory (0x005cf323) allocates 0xd4 bytes.
	int32u	field_d0;



};

#endif
