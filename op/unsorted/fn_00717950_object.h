//	unsorted/fn_00717950_object.h: the object 0x00717950 is called on.

#if !defined( fn_00717950_object_h )
#define fn_00717950_object_h

#include "unsorted/nSwitch__tAddress.h"

// HYPOTHESIS: an address: the destructor of tMetaClientMapPanel calls 0x00717d90 on the one at +0xd8
// and releases the tRefCount at +0xc.
class fn_00717950_object : public nSwitch::tAddress
{
public:
	bool fn_00717950();
};

#endif
