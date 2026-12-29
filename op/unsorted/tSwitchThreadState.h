//	tSwitchThreadState.h
#if !defined( tSwitchThreadState_h )
#define tSwitchThreadState_h

#include "Common/Thread/ThreadState.h"

// HYPOTHESIS: the base is what the constructor shows; only the members the decompiled units
// use are declared.
class tSwitchThreadState : public tThreadState
{
public:
	tSwitchThreadState();
	virtual ~tSwitchThreadState();
	void* scalar_deleting_destructor(unsigned char flags);
	// HYPOTHESIS: the override at 0x00713620, in the slot of the base's function.
	virtual void SetDefaultThreadObjectUse( eUse defaultThreadObjectUse );
	// HYPOTHESIS: the override at 0x007135d0, in the slot of the base's function.
	virtual eUse DefaultThreadObjectUse();

private:
	// Named by the assertion at 0x007135d0; 0x007134c0 allocates 0xc bytes.
	bool fSetup;
};

#endif
