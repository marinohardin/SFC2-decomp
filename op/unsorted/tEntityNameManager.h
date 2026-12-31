//	tEntityNameManager.h
// Evidence:  class (RTTI)

#ifndef tEntityNameManager_h
#define tEntityNameManager_h 1

#include "Tiger/tgStrMgr.h"
#include <vector>

// HYPOTHESIS: the base and the vector at +0x48 are read from the destructor's calls; the 4 bytes
// at +0x44 are not touched by it.
class tEntityNameManager : public tStrMgrCore
{
public:
// MATCH-ONLY: only the unit that defines the constructor declares it; seeing it changes the code
// of 0x00458b0c.
#ifdef tEntityNameManager_CONSTRUCTOR
	tEntityNameManager();
#endif
	virtual ~tEntityNameManager();
	// HYPOTHESIS: listed in this class's vtable; the slot (perhaps an override of mDone) is not confirmed.
	virtual void fn_00424d0d();

	void fn_00424cfa();

	char field_44[4];
	std::vector<tString> field_48;
};

#endif	// tEntityNameManager_h
