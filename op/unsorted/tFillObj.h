//	tFillObj.h: name from the RTTI; original file unknown.

#ifndef tFillObj_h
#define tFillObj_h 1

#include "unsorted/tVisObject.h"

// HYPOTHESIS: 0x64 bytes, vtable 0x007b89f0, a value at +0x60.
class tFillObj : public tObjBase
{
public:
	// 0x00694070: fills the area with the colour while shown.
	void fn_00694070( const tRect *area );

	void *m60;	// HYPOTHESIS: 0x00694070 passes it as the fill's colour
};

#endif	// tFillObj_h
