//	unsorted/tDataValidatorS.h
//
//	tDataValidatorS. Its functions are in unsorted/tDataValidatorS.cpp.

#if !defined( tDataValidatorS_h )
#define tDataValidatorS_h

#include "unsorted/tMapRelayS.h"

// HYPOTHESIS: the member at tDataValidatorS +0xd8. Only its destructor (0x005a359f, not yet
// written) is known; the symbol table gives it no class, and its size is not recovered.
class fn_005a359f_Object
{
public:
	fn_005a359f_Object();				// STARFLEETOP 0x005a32a1
	~fn_005a359f_Object();
	// HYPOTHESIS: no argument and no result; called under tDataValidatorS's lock.
	void	fn_005a37c3();
};

// Name from the exe's RTTI (.?AVtDataValidatorS@@).
// Base tRelay from the RTTI hierarchy; the slots are its vtable at 0x007b3970.
class tDataValidatorS : public tRelay
{
public:
	tDataValidatorS();						// STARFLEETOP 0x005a28ad
	virtual ~tDataValidatorS();				// STARFLEETOP 0x005a2948
	// Slot 3 (0x005a29b2): calls tRelay's slot 13 under the optex.
	virtual bool	fn_slot3( void );
	// Slot 4 (0x005a29f8).
	virtual void	fn_slot4( void );

	// Registered by slot 4 as callbacks, so members of this class; not yet written.
	void	fn_005a3003( nSwitch::tAsyncProcedure** result );
	void	fn_005a3067( nSwitch::tAsyncProcedure** result );
	void	fn_005a30ce( nSwitch::tAsyncProcedure** result );
	void	fn_005a3135( nSwitch::tAsyncProcedure** result );
	void	fn_005a3197( nSwitch::tAsyncProcedure** result );
	void	fn_005a31fe( nSwitch::tAsyncProcedure** result );

protected:
	// The destructor ends members at +0xd8 and +0xd4, so the class is larger than the 0xd0 of the
	// class recovery.
	// +0xd0: not recovered.
	int32u					field_d0;
	// +0xd4: ended with the shared empty body at 0x005d80e0, as tCharacterRelayS's member is.
	// HYPOTHESIS: the class of tMapRelayS's last member.
	fn_005c19a3_Object		field_d4;
	// +0xd8: ended with 0x005a359f.
	fn_005a359f_Object		field_d8;
	// HYPOTHESIS: the rest is not recovered; the size is the allocation at 0x005a4e61.
	char					field_d9[0x314 - 0xd9];
};
typedef char tDataValidatorS_size_is_0x314[sizeof(tDataValidatorS) == 0x314 ? 1 : -1];

#endif
