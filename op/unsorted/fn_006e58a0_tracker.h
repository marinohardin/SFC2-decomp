//	fn_006e58a0_tracker.h: the critical section and the trees WONAPI::AsyncOpWithTracker holds, as
//	WONAPI::HTTPGetOp's constructor (0x006e58a0) makes them and its destructor (0x006e5a30) destroys them.
// Evidence:  calls (original name and file unknown)

#ifndef fn_006e58a0_tracker_h
#define fn_006e58a0_tracker_h 1

#include "unsorted/fn_005d90f6_section.h"
#include "unsorted/fn_006e7d90_object.h"

// HYPOTHESIS: the section and the trees it guards; the original name is not known.
class fn_006e58a0_tracker
{
public:
	fn_005d90f6_section field_00;
	fn_006e7d90_object field_18;	// ends at WONAPI::AsyncOpWithTracker's +0x80, with its flag at +0x7c
};

#endif	// fn_006e58a0_tracker_h
