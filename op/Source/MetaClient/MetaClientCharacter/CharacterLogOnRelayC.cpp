// Unit:      Source/MetaClient/MetaClientCharacter/CharacterLogOnRelayC.cpp
// Functions: 0x005f132a to 0x005f15a5, 8 in op/UNITS.tsv
// Evidence:  assert-path (the original's assertion strings name this file)
// Profile:   game-release (harness/units.json)
#include "unsorted/tRelay.h"
class tCharacterLogOnRelayC;

namespace nAsyncClientCharacterProcedures
{
	// HYPOTHESIS: the callee at 0x005f0baf is this class's constructor; the symbol table
	// lists it under the member callback template whose vtable it stores. Only the size
	// (0x4c) and the two constructor arguments are known.
	class tCharacterLoggedOn
	{
	public:
		tCharacterLoggedOn( tCharacterLogOnRelayC* relay, void* arg );

		char	pad00[0x4c];
	};
}

// Base tRelay from the RTTI hierarchy, slots from the vtable at 0x007b552c; 0xd4 bytes by the class recovery.
class tCharacterLogOnRelayC : public tRelay
{
public:
	void fn_005f144d( nAsyncClientCharacterProcedures::tCharacterLoggedOn** out );
	virtual ~tCharacterLogOnRelayC(); virtual void fn_slot4( void );	// 0x005f132a; slot 4 0x005f13b1
	// HYPOTHESIS: the type of the member is not recovered.
	void*	field_d0;
};
typedef char tCharacterLogOnRelayC_size_is_0xd4[sizeof(tCharacterLogOnRelayC) == 0xd4 ? 1 : -1];
// FUNCTION: STARFLEETOP 0x005f144d
void tCharacterLogOnRelayC::fn_005f144d( nAsyncClientCharacterProcedures::tCharacterLoggedOn** out )
{
	*out = new nAsyncClientCharacterProcedures::tCharacterLoggedOn( this, field_d0 );
}
