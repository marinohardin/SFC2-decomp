//	tObject_006e3000.h: the object that runs the timers.
// Evidence:  calls (original name and file unknown)

#ifndef tObject_006e3000_h
#define tObject_006e3000_h 1

#include <windows.h>
#include "unsorted/tObject_006e36a0.h"

class tObject_006e3000
{
public:
	void FUN_006e3000();
	unsigned long FUN_006e31b0();

	char m00[0x18];
	CRITICAL_SECTION mSection;
	tObject_006e36a0 m30;
	char m58[0x4];
	tObject_006e36a0 m5c;
	char m84[0x4];
	unsigned long mLastTick;
};

#endif
