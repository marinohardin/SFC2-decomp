//	fn_0060583c_class.h: the class 0x0060583c is claimed on.

#ifndef fn_0060583c_class_h
#define fn_0060583c_class_h 1

#include "unsorted/tRelay.h"

// HYPOTHESIS: the class of 0x0060583c is not recovered; its lock (+0xb8), address (+0xac) and
// switch (+0xcc) are where a tRelay keeps them.
class fn_0060583c_class : public tRelay
{
public:
	void fn_0060583c( long value );
};

#endif	// fn_0060583c_class_h
