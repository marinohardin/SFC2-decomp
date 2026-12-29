//	tHETTacticalSubState.h: tHETTacticalSubState, the tactical sub-state of the HET command.
// Evidence:  class (RTTI .?AVtHETTacticalSubState@@, parent tTacticalSubState, vtable
//            0x007a09e8; original file unknown)

#ifndef tHETTacticalSubState_h
#define tHETTacticalSubState_h 1

#include "unsorted/tTacticalSubState.h"

// HYPOTHESIS: slots 1 to 3 are placeholders; only slot 4 (the name) is known from 0x00499146.
class tHETTacticalSubState : public tTacticalSubState
{
public:
// MATCH-ONLY: tHETTacticalSubState.cpp leaves the constructor implicit, so that its `new` inlines it
// and the unit emits the vtable and the deleting destructor.
#ifndef tHETTacticalSubState_IMPLICIT_CONSTRUCTOR
	tHETTacticalSubState();		// 0x00499165
#endif
	virtual ~tHETTacticalSubState();
	virtual void vfunction1();
	virtual void vfunction2();
	virtual void vfunction3();
	virtual char *vfunction4();
};

typedef char tHETTacticalSubState_size_is_0x8[sizeof(tHETTacticalSubState) == 0x8 ? 1 : -1];

#endif	// tHETTacticalSubState_h
