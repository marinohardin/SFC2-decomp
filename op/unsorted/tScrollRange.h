//	tScrollRange.h: name from the RTTI; original file unknown.

#ifndef tScrollRange_h
#define tScrollRange_h 1

#include "unsorted/tMinMaxInt.h"

class tScrollBox;

// HYPOTHESIS: tScrollRange is a tMinMaxInt (its slot 1, 0x006883a0, calls tMinMaxInt's) that
// adds nothing its destructor has to release.
class tScrollRange : public tMinMaxInt
{
public:
	tScrollRange();	// 0x006873c0
	tScrollRange *fn_00687480( unsigned char flags );
	virtual void vfunction2( long param_1 );	// 0x006883a0
	// HYPOTHESIS: members of tScrollRange: tScrollBox (0x00688630) gives the first minus the
	// content's position and the second the length of the box's side.
	void fn_006883d0( long param_1 );
	void fn_006716f0( long param_1 );

	long m24;	// HYPOTHESIS: not read by any function written so far
	tScrollBox *m28;	// HYPOTHESIS: the box told when the value changes
};
typedef char tScrollRange_size_is_0x2c[ sizeof( tScrollRange ) == 0x2c ? 1 : -1 ];

#endif	// tScrollRange_h
