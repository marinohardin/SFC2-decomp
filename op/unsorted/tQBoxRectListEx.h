//	tQBoxRectListEx.h: name from the RTTI; original file unknown.

#ifndef tQBoxRectListEx_h
#define tQBoxRectListEx_h 1

#include "unsorted/tQBoxRectList.h"

// HYPOTHESIS: the base and the block at +0x4, which the destructor frees, are from the destructor
// (0x00672a30); the block's type is not known, nor the layout past +0x10.
class tQBoxRectListEx : public tQBoxRectList
{
public:
	tQBoxRectListEx();
	virtual ~tQBoxRectListEx();
	virtual char*	fn_00672a60();
	virtual char*	fn_00672a80();

	char*	field_04;
	// HYPOTHESIS: +0x8 is the count of 16-byte entries at +0x4 (0x00672f80 clears it), +0x10 the next one to return;
	// +0xc is not known.
	int	field_08;
	int	field_0c;
	int	field_10;
};

#endif	// tQBoxRectListEx_h
