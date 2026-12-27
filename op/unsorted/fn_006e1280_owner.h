//	fn_006e1280_owner.h: the timed operations' container, shared by fn_006DF000.cpp, fn_006E0000.cpp
//	and fn_006E1000.cpp.
// Evidence:  calls (original name and file unknown)

#ifndef fn_006e1280_owner_h
#define fn_006e1280_owner_h 1

#include <windows.h>

class fn_006e0520_owner;

// HYPOTHESIS: the object at +0x3c of the operation: a critical section and the timer table it
// guards. The table (fn_006e1280_table.h) is kept in raw words, so that a unit that only calls the
// object does not see the trees.
class fn_006e1280_owner
{
public:
	fn_006e0520_owner* fn_006e0fd0(fn_006e0520_owner* object, unsigned long time);
	void fn_006e1280();

	CRITICAL_SECTION mSection;
	long m18[0xb];
};

#endif	// fn_006e1280_owner_h
