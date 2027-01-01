//	fn_004bd1ee_object.h: the object that the owning pointer at 0x0091a288 deletes.
// Evidence:  its destructor (0x004bd1ee), which 0x004bd187 and 0x004bd1d1 call (original class unknown)

#ifndef fn_004bd1ee_object_h
#define fn_004bd1ee_object_h 1

#include "Common/Thread/Optex.h"
#include "unsorted/fn_005d6a72_list.h"

// HYPOTHESIS: a class derived from that list that owns a lock at +0xc.
class fn_004bd1ee_object : public fn_005d6a72_list
{
public:
	tOptex m0c;
};

#endif	// fn_004bd1ee_object_h
