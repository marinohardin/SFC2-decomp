//	fn_006e1280_table.h: the timer table of fn_006e1280_owner, shared by fn_006E0000.cpp and
//	fn_006E1000.cpp.
// Evidence:  the functions that use it (original name and file unknown)

#ifndef fn_006e1280_table_h
#define fn_006e1280_table_h 1

#include "unsorted/fn_0060ac82_tree.h"
#include "unsorted/fn_006e1280_owner.h"

class fn_006e0cd0_ref;
class fn_006e1160_ref;

// HYPOTHESIS: the operations by their time, and the place of each by its object. The inline
// members are defined in the units that expand them.
class fn_006e1280_table
{
public:
	bool fn_insert(const unsigned long& time, const fn_006e0cd0_ref& object);	// fn_006E0000.cpp
	bool fn_remove(const fn_006e1160_ref& object);	// fn_006E1000.cpp
	fn_0060ac82_tree::iterator fn_erase(fn_0060ac82_tree::iterator where);	// fn_006E1000.cpp

	fn_0060ac82_tree mTimers;
	fn_005d9441_tree m14;
	bool m28;	// several entries may have one time
};

#endif	// fn_006e1280_table_h
