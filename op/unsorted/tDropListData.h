//	tDropListData.h: tDropListData, the value object behind a drop-down list.
// Evidence:  class (RTTI: tDropListData, vtable 0x007a17c4; tValue<tListData>, vtable 0x007b6320;
// original file unknown)

#ifndef tDropListData_h
#define tDropListData_h 1

#include <vector>

#include "unsorted/fn_004bcd69_class.h"
#include "unsorted/tValueBase.h"

class tString;

// HYPOTHESIS: the five words tDropList takes over when the value changes (0x004c1e05); the names
// follow the members of tDropList they are copied to. Its out-of-line constructor (0x0060a82b)
// is the value object's.
class tListData
{
public:
	// HYPOTHESIS: inline in the value's constructor (0x0060a82b).
	tListData()
		: field_0( 1 ), field_4( 0x19 ), field_10( 0 )
	{
	}

	int field_0;	// tDropList::field_1a0
	int field_4;	// tDropList::field_1a4
	int field_8;	// tDropList::field_1a8
	int field_c;	// tDropList::field_1ac
	std::vector< tString > *field_10;	// tDropList::field_1b0, the entries
};

// The out-of-line constructor (0x0060a82b) and slot 1 (0x004bcf52), which copies the five words in.
template <>
class tValue<tListData> : public tValueBase
{
public:
	tValue();
	virtual void vfunction2( tListData param_1 );

	// MATCH-ONLY: a tListData; its constructor (0x004bcd69) is claimed under this other name.
	fn_004bcd69_class m18;
};

// HYPOTHESIS: it derives directly from tValue<tListData>, whose constructor it calls.
class tDropListData : public tValue<tListData>
{
public:
	tDropListData();	// 0x00607f98
	// The setter of the value's first member (0x004bcf15 compares it with the argument first) is
	// 0x004cf594, declared on tValueIntStat (unsorted/tShadowBase.h).
};

#endif	// tDropListData_h
