//	unsorted/tCharacterRelayS.h
//
//	tCharacterRelayS. Its functions are in unsorted/tCharacterRelayS.cpp.

#if !defined( tCharacterRelayS_h )
#define tCharacterRelayS_h

#include "unsorted/tMapRelayS.h"

class tClientCharacter;
namespace nSwitch { class tUniqueName; }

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
	// HYPOTHESIS: the members fn_slot4 binds its callbacks to, typed like the other relays'.
	void fn_0059a9e2( nSwitch::tAsyncProcedure** result );
	void fn_0059aa4c( nSwitch::tAsyncProcedure** result );
	void fn_0059aab9( nSwitch::tAsyncProcedure** result );
	void fn_0059ab26( nSwitch::tAsyncProcedure** result );
	void fn_0059ab93( nSwitch::tAsyncProcedure** result );
	void fn_0059ac00( nSwitch::tAsyncProcedure** result );
	void fn_0059ac6d( nSwitch::tAsyncProcedure** result );
	void fn_0059acd7( nSwitch::tAsyncProcedure** result );
	void fn_0059ad41( nSwitch::tAsyncProcedure** result );
	void fn_0059adae( nSwitch::tAsyncProcedure** result );
	void fn_0059ae18( nSwitch::tAsyncProcedure** result );
	void fn_0059ae82( nSwitch::tAsyncProcedure** result );
	// Sends message 5, which fn_slot4 binds to the factory of tLogOnCharacter, to this relay's
	// own address. HYPOTHESIS: the parameters are two strings of the request (0x0055596a).
	void fn_0059b2a7( const std::string& param_1, const std::string& param_2 );
	// Sends message 6, a tCharacterRequest with only its first string set, to this relay's own
	// address.
	void fn_0059b389( const std::string& param_1 );
	// Sends message 2, a tCharacterResponse with the character and the result, to the handler
	// of that name. HYPOTHESIS: the parameters' meanings, from the calls they are passed to.
	void fn_0059b49e( const nSwitch::tUniqueName& name, const tClientCharacter& character, int32 result );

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
