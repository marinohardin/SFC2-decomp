//	tSecurityRelayCreator.h: tSecurityRelayCreator, which makes a tSecurityRelayC.
// Evidence:  class (original file unknown)

#ifndef tSecurityRelayCreator_h
#define tSecurityRelayCreator_h 1

#include "unsorted/tMetaClientCreator.h"
#include "unsorted/tSecurityRelayC.h"

// HYPOTHESIS: derives from tMetaClientCreator, whose constructor its constructor calls.
class tSecurityRelayCreator : public tMetaClientCreator
{
public:
	tSecurityRelayCreator();
	virtual ~tSecurityRelayCreator();
	virtual void vfunction3();
	// MATCH-ONLY: the compiler's deleting destructor, written out as a member.
	tSecurityRelayCreator* scalar_deleting_destructor( unsigned char flags );
	// HYPOTHESIS: vtable slot 3, which makes the object; declared non-virtual, as only its
	// bytes are evidence.
	tSecurityRelayC *fn_006070a3();
};

#endif	// tSecurityRelayCreator_h
