//	tTallyButton.h: tTallyButton, a value button that can be hidden.
// Evidence:  class (RTTI: tTallyButton is a tValueBtn; type descriptor 0x00854be0, vftables
// 0x007a4d74 and 0x007a4d68 for the part at +0x110; original file unknown)

#ifndef tTallyButton_h
#define tTallyButton_h 1

#include "unsorted/tValueBtn.h"

// The destructor is the 5-byte jump 0x004c8eee to tValueBtn's (0x004c18a1, which the analysis
// names tTallyButton's). Object size 0x180: the factory 0x004ca305 allocates it, and the
// constructor is inline there.
class tTallyButton : public tValueBtn
{
public:
	tTallyButton() { field_17c = true; }	// stored after the vftables
	// No destructor is declared: the implicit one is 0x004c8eee, the deleting form 0x004ca357.
	// 0x004ca390 (ret 4): tObjBase's slot 7 (0x0067d040) with the area unless field_17c is set.
	virtual void vfunction8( const tRect *area );
	// 0x004ca373 (ret 4): stores the flag in field_17c, then calls slot 17 when set, else
	// tObjBase's 0x0067ce90.
	virtual void vfunction15( bool hidden );

	bool field_17c;	// HYPOTHESIS: hidden; vfunction8 draws only while it is clear
};

typedef char tTallyButton_size_is_0x180[ sizeof( tTallyButton ) == 0x180 ? 1 : -1 ];

#endif	// tTallyButton_h
