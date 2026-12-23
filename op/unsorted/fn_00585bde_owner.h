//	fn_00585bde_owner.h: a class with a tOptex at +0x0 and a string at +0x14; its name is not
//	known. 0x00585bde fills the string from the settings under the tOptex. tMissionMatcherCtlrS holds
//	one at +0x1c.

#if !defined( fn_00585bde_owner_h )
#define fn_00585bde_owner_h

#include <stddef.h>
#include <string>
#include <vector>

#include "Common/Thread/Optex.h"

class fn_00585bde_owner {
public:
	// body at 0x005838ff: sets the default of every setting.
	fn_00585bde_owner();
	// body at 0x00583be7.
	~fn_00585bde_owner();

	// HYPOTHESIS: 0x00583c5c, in another unit, takes the same lock, calls 0x00585bde and then
	// 0x00583c9d on the same object.
	void fn_00583c5c();
	void fn_00583c9d();
	void fn_00585bde();
	tOptex fAccess;
	std::string fValue;
	// HYPOTHESIS: ints, floats and flags the constructor sets one by one; not laid out yet.
	char field_24[0x100];
	// "Metaverse" from the constructor.
	std::string field_124;
	char field_134[0x50];
	// Two vectors: the destructor calls 0x00402d42, std::vector<std::string>'s destructor. The words
	// after the second are not laid out yet.
	std::vector<std::string> field_184;
	std::vector<std::string> field_194;
	char field_1a4[0x10];
};

// The size is the distance to the next member of tMissionMatcherCtlrS.
typedef char fn_00585bde_owner_size_is_0x1b4[ sizeof( fn_00585bde_owner ) == 0x1b4 ? 1 : -1 ];
typedef char fn_00585bde_owner_fValue_at_0x14[ offsetof( fn_00585bde_owner, fValue ) == 0x14 ? 1 : -1 ];

#endif
