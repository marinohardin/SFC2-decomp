//	tObject_006e3c80.h: the map around the timer table's second tree, shared by fn_006E3000.cpp and
//	fn_006E1000.cpp.
// Evidence:  calls (original name and file unknown)

#ifndef tObject_006e3c80_h
#define tObject_006e3c80_h 1

#include "unsorted/fn_0060ac82_tree.h"

// HYPOTHESIS: a map holding the second tree at +0; its erase(iterator) hands
// the iterator on to the tree's erase at 0x005d9441.
class tObject_006e3c80
{
public:
	fn_005d9441_tree::iterator FUN_006e3c80(fn_005d9441_tree::iterator _P);

	fn_005d9441_tree _Tr;
};

#endif	// tObject_006e3c80_h
