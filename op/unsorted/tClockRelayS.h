//	tClockRelayS.h
//
//	The server's clock relay. Its functions are in unsorted/tClockRelayS.cpp and its constructor
//	in unsorted/fn_005C6000.cpp.

#if !defined( tClockRelayS_h )
#define tClockRelayS_h

#include <string>

#include "unsorted/tMapRelayS.h"
#include "unsorted/fn_005c799e_Object.h"
#include "unsorted/fn_005c75f8_Object.h"
#include "unsorted/nSwitch__tAddress.h"
#include "unsorted/tCurrentTime.h"
#include "unsorted/tObject_00583828.h"

// MATCH-ONLY: the member's class under a name of its own: unsorted/tClockRelayS.cpp expands the
// destructor with an unwind state 0x005c753e does not have, and VC6 emits what it expands. The exe
// folds its constructor with the one claimed as tObject_00583828's, which builds the optex too, so
// the member is built through that name, as unsorted/tChatCtlrS.h does. The __forceinline keeps
// both destructors expanded in 0x005c664b.
struct fn_005c664b_member
{
	struct tLock
	{
		tLock( void* object ) { ( (tObject_00583828*)( (void**)this - 1 ) )->tObject_00583828::tObject_00583828( object ); }
		__forceinline ~tLock() { ( (tOptex*)this )->~tOptex(); }

		char	field_00[sizeof( tOptex )];
	};

	fn_005c664b_member( void* object ) : field_04( object ) {}
	__forceinline ~fn_005c664b_member() { ( (fn_005c75f8_Object*)this )->fn_005c75f8(); }

	void*	field_00;
	tLock	field_04;
};

// Name from the exe's RTTI.
// Base tRelay from the RTTI hierarchy; the slots are its vtable at 0x007b43e8.
class tClockRelayS : public tRelay
{
public:
	tClockRelayS();							// STARFLEETOP 0x005c64b0
	virtual ~tClockRelayS();				// STARFLEETOP 0x005c664b
	// Slot 4 (0x005c675d).
	virtual void	fn_slot4( void );
	// Slot 3 (0x005c6888): calls tRelay's slot 13 under the optex.
	virtual bool	fn_slot3( void );

	// Registered by slot 4 as callbacks, so members of this class; not yet written.
	void	fn_005c68ce( nSwitch::tAsyncProcedure** result );
	void	fn_005c6996( nSwitch::tAsyncProcedure** result );

protected:
	// The members and their order are the destructor's (0x005c664b), last destroyed first.
	// +0xd0: released through the tRefCount at +0xc of the pointee, as tMapRelayS's +0xd8.
	tSmartPtr<nSwitch::tAddress>	field_d0;
	// +0xd4, +0xd8: deleted through slot 0 under the optex.
	// HYPOTHESIS: tObjects. Only the virtual destructor in slot 0 is evidence.
	tObject*	field_d4;
	tObject*	field_d8;
	fn_005c799e_Object	field_dc;
	// +0x100: ended by ~tStreamable alone, 0x30 bytes.
	// HYPOTHESIS: the clock's current time.
	tCurrentTime	field_100;
	fn_005c664b_member	field_130;
	// +0x148: ended by the empty body at 0x005d80e0.
	// HYPOTHESIS: the class of tMapRelayS's last member, which ends with the same shared body.
	fn_005c19a3_Object	field_148;
	// +0x14c: ended by the inlined basic_string::_Tidy( true ).
	std::string	field_14c;
	// +0x15c: not recovered; the destructor does not touch it.
	int32u	field_15c;
	// HYPOTHESIS: two flags; the constructor clears a byte for each.
	bool	field_160;
	bool	field_161;
	nSwitch::tAddress	field_164;
};

#endif
