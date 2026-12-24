#ifndef fn_00601747_class_h
#define fn_00601747_class_h 1

#include "Common/Thread/Optex.h"
#include "unsorted/tMetaClientCreator.h"

// HYPOTHESIS: the target of the callback that tMessengerRelayC::fn_slot4 (0x006016e0) makes with
// its own this, so it is that relay (tRelay's optex is at +0xb8 too) under a placeholder name,
// after its one method.
class fn_00601747_class
{
public:
	void fn_00601747( tMetaClientCreator** result );

	char		pad00[0xb8];
	tOptex		fOptex;
};

#endif	// fn_00601747_class_h
