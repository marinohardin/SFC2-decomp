// Unit:      unsorted/tEntityNameManager.cpp
// Profile:   game-release (harness/units.json)

#include "Tiger/tgStrMgr.h"
#include "unsorted/fn_00424d28_class.h"
#include <vector>

// HYPOTHESIS: the base and the vector at +0x48 are read from the destructor's calls; the 4 bytes
// at +0x44 are not touched by it.
class tEntityNameManager : public tStrMgrCore
{
public:
	virtual ~tEntityNameManager();
	// HYPOTHESIS: listed in this class's vtable; the slot (perhaps an override of mDone) is not confirmed.
	virtual void fn_00424d0d();

	void fn_00424cfa();

	char field_44[4];
	std::vector<tString> field_48;
};

// FUNCTION: STARFLEETOP 0x00424c81
// FUNCTION: STARFLEETOP 0x00424c9d
tEntityNameManager::~tEntityNameManager()
{
	fn_00424d0d();
}

// HYPOTHESIS: a member of this class: it sits among its functions, reads the untouched bytes at
// +0x44 as a flag and calls vtable slot 3, mLoadStringFile's file-name form.
// FUNCTION: STARFLEETOP 0x00424cfa
void tEntityNameManager::fn_00424cfa()
{
	if (!field_44[0])
		mLoadStringFile("assets/strings/shipnames.txt", false);
}

// HYPOTHESIS: the clear at 0x00424d28 is declared on its own class, so this object is cast to it.
// FUNCTION: STARFLEETOP 0x00424d0d
void tEntityNameManager::fn_00424d0d()
{
	if (field_44[0])
	{
		((fn_00424d28_class *)this)->fn_00424d28();
		field_44[0] = 0;
		tStrMgrCore::mDone();
	}
}
