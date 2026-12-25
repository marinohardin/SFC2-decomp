//	fn_0055e87b_owner.h: the class whose getters unsorted/fn_0055E877.cpp rebuilds, shared with the
//	units that call them.

#if !defined( fn_0055e87b_owner_h )
#define fn_0055e87b_owner_h

#include <vector>

#include "unsorted/tShip.h"

// HYPOTHESIS: a class with a ship vector at +0x2c and a dword at +0x3c, which
// its getters return; its name and the fields' types are not recovered.
class fn_0055e87b_owner {
public:
	std::vector< tShip > fn_0055e87b();
	long& fn_0055e89a();
	char fn_0055e87b_pad0[0x2c];
	std::vector< tShip > fValue2c;
	long fValue3c;
};

#endif
