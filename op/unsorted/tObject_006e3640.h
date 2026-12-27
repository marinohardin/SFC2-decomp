//	tObject_006e3640.h: the list whose destructor unsorted/fn_006E3000.cpp holds.
// Evidence:  calls (original name and file unknown)

#ifndef tObject_006e3640_h
#define tObject_006e3640_h 1

#include <list>

#include "unsorted/tObject_005d6a66.h"

// HYPOTHESIS: FUN_006e3640 is VC6's std::list destructor inlined into the
// destructor of a class whose first member is the list.
class tObject_006e3640
{
public:
	~tObject_006e3640();
	std::list<tObject_005d6a66>::iterator FUN_006e3750(std::list<tObject_005d6a66>::iterator param_1);

	std::list<tObject_005d6a66> mList;
};

#endif	// tObject_006e3640_h
