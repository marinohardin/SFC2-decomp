//	tNetSessionBase.h: tNetSessionBase, a network session's description.
// Evidence:  class (vftable 0x007986a4; original file unknown)

#ifndef tNetSessionBase_h
#define tNetSessionBase_h 1

#include "unsorted/fn_0060f640_str.h"
#include "unsorted/fn_00432c88_Object.h"

class tNetSessionBase
{
public:
	// HYPOTHESIS: 0x00617bc0 passes DirectPlay's session record: its name, id, flags, most and
	// current players, and four longs of data.
	tNetSessionBase( fn_0060f640_str name, GUID id, unsigned long flags, unsigned long maxPlayers,
		unsigned long players, const void* pData, int size );
	virtual ~tNetSessionBase();

	fn_0060f640_str field_04;
	fn_00432c88_Object field_10;
	unsigned long field_20;
	unsigned short field_24;
	unsigned short field_26;
	char field_28[0x154];
	short field_17C;
};

#endif	// tNetSessionBase_h
