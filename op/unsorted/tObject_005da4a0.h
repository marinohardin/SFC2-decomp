//	tObject_005da4a0.h: the class whose method is 0x005da4a0, shared by unsorted/tAICaptain.cpp
//	and unsorted/fn_005D6000.cpp.
// Evidence:  calls (original name and file unknown)

#ifndef tObject_005da4a0_h
#define tObject_005da4a0_h 1

// HYPOTHESIS: the object at 0x0090bf18; its method 0x005da4a0 returns a truth value that
// 0x0051e454 needs before it updates anything.
class tObject_005da4a0
{
public:
	bool fn_005da4a0();
	// HYPOTHESIS: ends the object before 0x005d64f4 frees it.
	void fn_005da3d9();
};

#endif	// tObject_005da4a0_h
