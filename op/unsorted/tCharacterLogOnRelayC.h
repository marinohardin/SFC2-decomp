//	unsorted/tCharacterLogOnRelayC.h
//
//	Used by Source/MetaClient/MetaClientCharacter/CharacterLogOnRelayC.cpp and
//	unsorted/tCharacterLogOnRelayCreator.cpp.

#if !defined( tCharacterLogOnRelayC_h )
#define tCharacterLogOnRelayC_h

#include "unsorted/tRelay.h"

namespace nAsyncClientCharacterProcedures { class tCharacterCreated; }
namespace nAsyncClientCharacterProcedures { class tCharacterLoggedOn; }

// Base tRelay from the RTTI hierarchy, slots from the vtable at 0x007b552c; 0xd4 bytes by the class
// recovery. The destructor is implicit (0x005f13ac is a jump to tRelay's).
class tCharacterLogOnRelayC : public tRelay
{
public:
	// HYPOTHESIS: the parameter is named from the validate text; its type is not known.
	tCharacterLogOnRelayC( void* ctlr );
	void fn_005f1409( nAsyncClientCharacterProcedures::tCharacterCreated** out );
	void fn_005f144d( nAsyncClientCharacterProcedures::tCharacterLoggedOn** out );
	virtual void fn_slot4( void );	// slot 4 0x005f13b1
	// HYPOTHESIS: the type of the member is not recovered.
	void*	field_d0;
};
typedef char tCharacterLogOnRelayC_size_is_0xd4[sizeof(tCharacterLogOnRelayC) == 0xd4 ? 1 : -1];

#endif
