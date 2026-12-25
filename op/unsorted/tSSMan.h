//	tSSMan.h: tSSMan (RTTI, vtable 0x007a1778), the base of tTacticalSubStateMan.
// Evidence:  class (RTTI; original file unknown)

#ifndef tSSMan_h
#define tSSMan_h 1

// The vtable has five slots: the destructor (0x004bc959 is the scalar deleting destructor),
// 0x0040c74d, and three _purecall (0x00737f86) slots that tTacticalSubStateMan fills. The class
// holds nothing but the vtable pointer (4 bytes).
// HYPOTHESIS: 0x0040c74d takes one argument and calls slots 2, 4 and 3 of this object: the
// current sub-state (slot 2), the one the argument names (slot 4), and switching to it (slot 3),
// as tTacticalSubStateMan::vfunction6 (0x004bc91e) calls slots 4 and 3.
class tSSMan
{
public:
	tSSMan() {}
	virtual ~tSSMan();
	virtual void vfunction2(int);
	virtual void *vfunction3() = 0;
	virtual void vfunction4(void *) = 0;
	virtual void *vfunction5(int) = 0;
};

// MATCH-ONLY: inline, so that tTacticalSubStateMan's destructor stores only this vftable, as the
// original's 7 bytes at 0x004bc952 do. unsorted/tSSMan.cpp emits the one claimed here.
// FUNCTION: STARFLEETOP 0x004bc959
inline tSSMan::~tSSMan()
{
}

typedef char tSSMan_size_check[ sizeof( tSSMan ) == 0x4 ? 1 : -1 ];

#endif
