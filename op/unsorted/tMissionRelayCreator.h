//	unsorted/tMissionRelayCreator.h
//
//	Used by unsorted/tMissionRelayCreator.cpp and unsorted/fn_005ED8E5.cpp.

#if !defined( tMissionRelayCreator_h )
#define tMissionRelayCreator_h

#include "unsorted/tMetaClientCreator.h"

// Name from the exe's RTTI. HYPOTHESIS: derives from tMetaClientCreator, as its sibling
// tMessengerRelayCreator does; only the members the bytes need are declared.
class tMissionRelayCreator : public tMetaClientCreator
{
public:
	// HYPOTHESIS: the argument's type and the member at +0x44.
	tMissionRelayCreator( void* param_1 );
	virtual ~tMissionRelayCreator();
	virtual void vfunction3();
	// HYPOTHESIS: vtable slot 3, which makes the object; declared non-virtual, as only its
	// bytes are evidence.
	class tMissionRelayC* fn_005f08b6();

	void* field_44;
};

#endif
