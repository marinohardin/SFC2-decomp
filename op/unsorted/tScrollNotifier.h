//	tScrollNotifier.h: name from the RTTI; original file unknown.

#ifndef tScrollNotifier_h
#define tScrollNotifier_h 1

#include "unsorted/tValueBase.h"

// HYPOTHESIS: a tNotifier; only the members the functions written so far need.
class tScrollNotifier : public tNotifier
{
public:
	tScrollNotifier();
	virtual ~tScrollNotifier();
	tScrollNotifier *scalar_deleting_destructor( unsigned char flags );
	// HYPOTHESIS: called by the constructor with no argument.
	void fn_00688240();

	// HYPOTHESIS: tScrollBox's next member starts 0x2c bytes after its tScrollNotifier
	// (0x006874c0); what fills the rest is not known.
	// HYPOTHESIS: a position that tScrollBox (0x00688a40) adds to a child's.
	short m18;
	short m1a;
	char m1c[0x2c - 0x1c];
};

#endif	// tScrollNotifier_h
