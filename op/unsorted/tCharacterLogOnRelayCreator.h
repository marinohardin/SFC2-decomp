//	unsorted/tCharacterLogOnRelayCreator.h
//
//	Used by unsorted/tCharacterLogOnRelayCreator.cpp and unsorted/tCharacterLogOnCtlrC_005F0F42.cpp.

#if !defined( tCharacterLogOnRelayCreator_h )
#define tCharacterLogOnRelayCreator_h

#include "unsorted/tMetaClientCreator.h"
#include "unsorted/tCharacterLogOnRelayC.h"

// HYPOTHESIS: derives from tMetaClientCreator, as its constructor shows; the argument's type and
// the member at +0x44 are guesses.
class tCharacterLogOnRelayCreator : public tMetaClientCreator
{
public:
	tCharacterLogOnRelayCreator( void* param_1 );
	virtual ~tCharacterLogOnRelayCreator();
	virtual void vfunction3();
	tCharacterLogOnRelayCreator* scalar_deleting_destructor( unsigned char flags );
	// HYPOTHESIS: vtable slot 3, which makes the object; declared non-virtual, as only its
	// bytes are evidence.
	tCharacterLogOnRelayC* fn_005f17ad();

	void* field_44;
};

#endif
