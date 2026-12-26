//	tAccessPointer_0060422e.h: the access pointer 0x0060422e destroys.
// Evidence:  its destructor's body; units that share the folded Done name it through this class

#ifndef tAccessPointer_0060422e_h
#define tAccessPointer_0060422e_h 1

#include "Common/Thread/Optex.h"

// HYPOTHESIS: the SDK's tAccessPointer, whose destructor releases the lock through Done
// (0x005f4352) and then destroys the tOptex it holds first.
class tAccessPointer_0060422e
{
public:
	tOptex	field_00;
	void*	field_14;	// the guarded pointer
	const void*	field_18;	// the wrapper that guards it
	~tAccessPointer_0060422e();
	void Done();
};

#endif // tAccessPointer_0060422e_h
