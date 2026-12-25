//	tFillObj.h: name from the RTTI; original file unknown.

#ifndef tFillObj_h
#define tFillObj_h 1

#include "unsorted/tVisObject.h"

// HYPOTHESIS: 0x64 bytes, vtable 0x007b89f0, a value at +0x60.
class tFillObj : public tObjBase
{
public:
	void *m60;
};

#endif	// tFillObj_h
