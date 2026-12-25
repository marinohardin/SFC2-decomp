//	tQBoxRectListEx.h: name from the RTTI; original file unknown.

#ifndef tQBoxRectListEx_h
#define tQBoxRectListEx_h 1

#include "unsorted/tQBoxRectList.h"

// HYPOTHESIS: only the default constructor and the destructor are declared. The base and the
// block at +0x4, which the destructor frees, are from the destructor (0x00672a30); the block's
// type and the rest of the layout are not known.
class tQBoxRectListEx : public tQBoxRectList
{
public:
	tQBoxRectListEx();
	virtual ~tQBoxRectListEx();

protected:
	char*	field_04;
};

#endif	// tQBoxRectListEx_h
