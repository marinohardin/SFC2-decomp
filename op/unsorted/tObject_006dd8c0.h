//	tObject_006dd8c0.h: the list of keys whose erase is 0x006dd8c0.
// Evidence:  calls (original name and file unknown)

#ifndef tObject_006dd8c0_h
#define tObject_006dd8c0_h 1

#include <list>
#include "unsorted/tElement_006d56b0.h"

// HYPOTHESIS: a std::list and the member of its owner that erases one entry and returns the
// next, as 0x006e3750 does.
class tObject_006dd8c0
{
public:
	std::list<tElement_006d56b0>::iterator fn_006dd8c0( std::list<tElement_006d56b0>::iterator where );

	std::list<tElement_006d56b0> mList;
};

#endif	// tObject_006dd8c0_h
