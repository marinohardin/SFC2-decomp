//	tMessengerRelayS.h
#if !defined( tMessengerRelayS_h )
#define tMessengerRelayS_h

#include "unsorted/tRelay.h"
#include "unsorted/fn_005cf073_owner.h"

namespace nSwitch { class tAsyncProcedure; }

void fn_005d80e0( void * );

// HYPOTHESIS: the class of the member at +0xd0; 0x005cf073 is called on it and it ends with the
// empty body at 0x005d80e0, which the linker shares among classes.
// MATCH-ONLY: inline constructor and destructor, so the calls are made while the members are
// built and destroyed; the destructor goes through the table's free-function name.
class fn_005cf097_member : public fn_005cf073_owner
{
public:
	fn_005cf097_member() { fn_005cf073(); }
	~fn_005cf097_member()
	{
		typedef void (__fastcall *fn_005d80e0_Call)( void * );
		((fn_005d80e0_Call)fn_005d80e0)( this );
	}

	int32u	field_00;
};

// Name from the exe's RTTI.
// The base is tRelay: the vtable at 0x007b4704 keeps tRelay's slot 13 (0x005d3c14) and
// tAsyncDataHandler's slot 11 (0x0071b620), and this slot locks tRelay's optex at +0xb8.
class tMessengerRelayS : public tRelay
{
public:
	tMessengerRelayS();
	virtual ~tMessengerRelayS();
	virtual void fn_slot4();
	// Slot 3 is 0x005eff00, a body the linker shares with tMissionRelayC.
	virtual bool fn_slot3();
	void fn_005cf1af( nSwitch::tAsyncProcedure** result );

	// +0xd0: not recovered; the factory (0x005cf323) allocates 0xd4 bytes.
	fn_005cf097_member	field_d0;
};

#endif
