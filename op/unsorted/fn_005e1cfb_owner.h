//	fn_005e1cfb_owner.h
//
#if !defined( fn_005e1cfb_owner_h )
#define fn_005e1cfb_owner_h

#include <vector>
#include "unsorted/tOscillatingAnimationIterator.h"
#include "unsorted/tWinClock.h"

// HYPOTHESIS: the owner and the callees are unknown; the shape is the only evidence.
class fn_005e1cfb_owner
{
public:
	fn_005e1cfb_owner * fn_005e1cfb(int a1);
	int fn_005e1d0d(int);
	void fn_005e1d82(long value);
	int fn_005e1d92();
	void fn_005e1dc8();
	int fn_005e1df2();

	// HYPOTHESIS: the layout is tAnimatingSprite's (unsorted/tAnimatingSprite.h); +0 is its vftable.
	char field_00[4];
	std::vector<long> field_04;
	tOscillatingAnimationIterator field_14;
	bool field_28;
	unsigned long field_2c;
	tClock* field_30;
	unsigned long field_34;
};

#endif
