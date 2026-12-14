//	fn_00585bde_owner.h: a class with a tOptex at +0x0 and a string at +0x14; its name is not
//	known. 0x00585bde fills the string from the settings under the tOptex.

#if !defined( fn_00585bde_owner_h )
#define fn_00585bde_owner_h

#include <stddef.h>
#include <string>

#include "Common/Thread/Optex.h"

class fn_00585bde_owner {
public:
	// HYPOTHESIS: 0x00583c5c, in another unit, takes the same lock, calls 0x00585bde and then
	// 0x00583c9d on the same object.
	void fn_00583c5c();
	void fn_00583c9d();
	void fn_00585bde();
	tOptex fAccess;
	std::string fValue;
};

// HYPOTHESIS: only the members above are known, so only the string's offset is checked.
typedef char fn_00585bde_owner_fValue_at_0x14[ offsetof( fn_00585bde_owner, fValue ) == 0x14 ? 1 : -1 ];

#endif
