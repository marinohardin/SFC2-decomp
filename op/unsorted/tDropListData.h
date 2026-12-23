//	tDropListData.h: tDropListData, the value object behind a drop-down list.
// Evidence:  class (RTTI: tDropListData, vtable 0x007a17c4; tValue<tListData>, vtable 0x007b6320;
// original file unknown)

#ifndef tDropListData_h
#define tDropListData_h 1

#include "unsorted/tValueBase.h"

// HYPOTHESIS: the five words tDropList takes over when the value changes (0x004c1e05); the names
// follow the members of tDropList they are copied to. Its out-of-line constructor (0x0060a82b)
// is the value object's.
class tListData
{
public:
	int field_0;	// tDropList::field_1a0
	int field_4;	// tDropList::field_1a4
	int field_8;	// tDropList::field_1a8
	int field_c;	// tDropList::field_1ac
	void *field_10;	// tDropList::field_1b0, the entries
};

// Only the out-of-line constructor (0x0060a82b) is declared; the other slots are not known.
template <>
class tValue<tListData> : public tValueBase
{
public:
	tValue();

	tListData m18;
};

// HYPOTHESIS: it derives directly from tValue<tListData>, whose constructor it calls.
class tDropListData : public tValue<tListData>
{
public:
	tDropListData();	// 0x00607f98
};

#endif	// tDropListData_h
