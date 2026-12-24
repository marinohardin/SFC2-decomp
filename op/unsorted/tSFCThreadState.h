//	tSFCThreadState.h: tSFCThreadState (RTTI; original file unknown).

#ifndef tSFCThreadState_h
#define tSFCThreadState_h 1

#include <memory>
#include "Common/Thread/ThreadState.h"

// HYPOTHESIS: only what 0x005d4c97 needs; 0x005d4d01 is its constructor.
class tSFCThreadState : public tThreadState
{
	friend tThreadState *fn_005d4c97();
	// HYPOTHESIS: the destructor is private (the symbol table's name), so its owner is a friend.
	friend class std::auto_ptr<tSFCThreadState>;

	tSFCThreadState();
	virtual ~tSFCThreadState();
};

#endif	// tSFCThreadState_h
