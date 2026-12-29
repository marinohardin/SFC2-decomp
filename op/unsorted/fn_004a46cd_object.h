//	fn_004a46cd_object.h: the class 0x004a46cd is claimed on.
// Evidence:  calls (original name and file unknown)

#ifndef fn_004a46cd_object_h
#define fn_004a46cd_object_h 1

#include "unsorted/tValueBase.h"

// HYPOTHESIS: the owner is unknown: a value object holding a long; the function sets it and
// returns the object.
class fn_004a46cd_object : public tValue<long>
{
public:
	fn_004a46cd_object &fn_004a46cd( long value );
};

#endif	// fn_004a46cd_object_h
