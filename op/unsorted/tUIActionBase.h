//	tUIActionBase.h: tUIActionBase, the base of the actions a push button tells what it does.
// Evidence:  class (RTTI type descriptor 0x00854a98; original file unknown)

#ifndef tUIActionBase_h
#define tUIActionBase_h 1

#include "Tiger/tstring.h"
#include "unsorted/tValueBase.h"

// HYPOTHESIS: RTTI type descriptor 0x00854a98 (tUIActionBase, derived from tNotifier).
class tUIActionBase : public tNotifier
{
public:
	virtual ~tUIActionBase();
	// HYPOTHESIS: slot 1 as tActionBase's; slot 2 as 0x0067f090 calls it: the sender, a code, the
	// event of the button's machine and a string, empty there.
	virtual int vfunction2( void *sender, long code );
	virtual void vfunction3( void *sender, long code, int event, const tString &text );
};

#endif	// tUIActionBase_h
