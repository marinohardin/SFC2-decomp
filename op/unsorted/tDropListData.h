//	tDropListData.h: tDropListData, the value object behind a drop list, and its tValue<tListData>.
// Evidence:  class (RTTI; original file unknown)

#ifndef tDropListData_h
#define tDropListData_h 1

#include "unsorted/tValueBase.h"

// Named by RTTI only as the argument of tValue<tListData>. 0x14 bytes: slot 1 (0x004bcf52) copies
// five dwords from the stack into the value at +0x18.
// HYPOTHESIS: the members' types; 0x0060a82b sets the first to 1, the second to 25 and the last
// to 0 (0x004bcd69 is the out-of-line copy of those stores).
class tListData
{
public:
	long m00;
	long m04;
	long m08;
	long m0c;
	long m10;
};

// RTTI: tValue<tListData> (vtable 0x007b6320), 0x2c bytes. The constructor's out-of-line copy is
// 0x0060a82b.
template <>
class tValue<tListData> : public tValueBase
{
public:
    tValue();
	virtual void vfunction2( tListData param_1 );

	tListData m18;
};

// RTTI: tDropListData (vtable 0x007a17c4).
// HYPOTHESIS: it derives directly from tValue<tListData>, whose constructor it calls.
class tDropListData : public tValue<tListData>
{
public:
    tDropListData();
	// HYPOTHESIS: sets the value's first member (0x004bcf15 compares it with the argument first).
	int fn_004cf594( int a1 );
};

typedef char tDropListData_size_is_0x2c[ sizeof( tDropListData ) == 0x2c ? 1 : -1 ];

#endif	// tDropListData_h
