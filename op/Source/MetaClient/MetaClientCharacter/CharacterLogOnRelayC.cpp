// Unit:      Source/MetaClient/MetaClientCharacter/CharacterLogOnRelayC.cpp
// Functions: 0x005f132a to 0x005f15a5, 8 in op/UNITS.tsv
// Evidence:  assert-path (the original's assertion strings name this file)
// Profile:   game-release (harness/units.json)
#include "unsorted/tRelay.h"
class tCharacterLogOnRelayC;

#include "Source/MetaClient/MetaClientCharacter/nAsyncClientCharacterProcedures__tCharacterLoggedOn.h"
// nAsyncClientCharacterProcedures::tCharacterLoggedOn is in the header above; empty lines keep
// the line numbers.
#include "unsorted/nAsyncClientCharacterProcedures__tCharacterCreated.h"










// Base tRelay from the RTTI hierarchy, slots from the vtable at 0x007b552c; 0xd4 bytes by the class recovery.
class tCharacterLogOnRelayC : public tRelay
{
public:
	// HYPOTHESIS: the parameter is named from the validate text; its type is not known.
	tCharacterLogOnRelayC( void* ctlr );
	void fn_005f1409( nAsyncClientCharacterProcedures::tCharacterCreated** out );
	void fn_005f144d( nAsyncClientCharacterProcedures::tCharacterLoggedOn** out );
	virtual ~tCharacterLogOnRelayC(); virtual void fn_slot4( void );	// slot 4 0x005f13b1
	// HYPOTHESIS: the type of the member is not recovered.
	void*	field_d0;
};
typedef char tCharacterLogOnRelayC_size_is_0xd4[sizeof(tCharacterLogOnRelayC) == 0xd4 ? 1 : -1];
#include "Common/Exceptions/Validate.h"

// FUNCTION: STARFLEETOP 0x005f132a
tCharacterLogOnRelayC::tCharacterLogOnRelayC( void* ctlr ) :
	field_d0( ctlr )
{
#line 32
	validate( ctlr );
}
#line 45 "CharacterLogOnRelayC.cpp"

// FUNCTION: STARFLEETOP 0x005f1409
void tCharacterLogOnRelayC::fn_005f1409( nAsyncClientCharacterProcedures::tCharacterCreated** out )
{
	*out = new nAsyncClientCharacterProcedures::tCharacterCreated( this, field_d0 );
}

// FUNCTION: STARFLEETOP 0x005f144d
void tCharacterLogOnRelayC::fn_005f144d( nAsyncClientCharacterProcedures::tCharacterLoggedOn** out )
{
	*out = new nAsyncClientCharacterProcedures::tCharacterLoggedOn( this, field_d0 );
}
