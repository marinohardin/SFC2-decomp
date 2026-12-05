// Unit:      unsorted/tEntityNameManager.cpp
// Profile:   game-release (harness/units.json)

#include "Tiger/tgStrMgr.h"
#include <vector>

// HYPOTHESIS: the base and the vector at +0x48 are read from the destructor's calls; the 4 bytes
// at +0x44 are not touched by it.
class tEntityNameManager : public tStrMgrCore
{
public:
	virtual ~tEntityNameManager();
	// HYPOTHESIS: listed in this class's vtable; the slot (perhaps an override of mDone) is not confirmed.
	virtual void fn_00424d0d();

	char field_44[4];
	std::vector<tString> field_48;
};

// FUNCTION: STARFLEETOP 0x00424c81
// FUNCTION: STARFLEETOP 0x00424c9d
tEntityNameManager::~tEntityNameManager()
{
	fn_00424d0d();
}
