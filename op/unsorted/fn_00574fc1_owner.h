// unsorted/fn_00574fc1_owner.h

#if !defined( fn_00574fc1_owner_h )
#define fn_00574fc1_owner_h

#include "Switch/DataHandler.h"

// HYPOTHESIS: the object is a tDataHandler, perhaps indirectly: 0x00574fc1 calls the virtual at +0x1c on
// its own object and releases the result through a tRefCount at +0xc, as tDataHandler's slot 7
// returns it.
class fn_00574fc1_owner : public nSwitch::tDataHandler
{
public:
	void fn_00574fc1();
};

#endif
