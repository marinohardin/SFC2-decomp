//	unsorted/tCharacterRelayS.h
//
//	tCharacterRelayS. Its functions are in unsorted/tCharacterRelayS.cpp.

#if !defined( tCharacterRelayS_h )
#define tCharacterRelayS_h

#include "unsorted/tMapRelayS.h"

// Name from the exe's RTTI (.?AVtCharacterRelayS@@).
// Base tRelay from the RTTI hierarchy; the slots are its vtable at 0x007b37b8.
class tCharacterRelayS : public tRelay
{
public:
	tCharacterRelayS();						// STARFLEETOP 0x0059a51c
	virtual ~tCharacterRelayS();			// STARFLEETOP 0x0059a59f
	// Slot 3 (0x0059a622): calls tRelay's slot 13 under the optex.
	virtual bool	fn_slot3( void );
	// Slot 4 (0x0059a668).
	virtual void	fn_slot4( void );

protected:
	// +0xd0: the destructor deletes it through slot 0 under the optex.
	// HYPOTHESIS: a tObject. Only the virtual destructor in slot 0 is evidence.
	tObject*	field_d0;
	// +0xd4: the destructor ends it with the empty body at 0x005d80e0, so the class is at least
	// 0xd8 bytes, not the 0xd4 of the class recovery.
	// HYPOTHESIS: the class of tMapRelayS's last member, which ends with the same shared body.
	fn_005c19a3_Object	field_d4;
};
typedef char tCharacterRelayS_size_is_0xd8[sizeof(tCharacterRelayS) == 0xd8 ? 1 : -1];

#endif
