//	c_00432e26.h: the session record 0x00432e26 builds.
// Evidence:  calls (original name and file unknown)

#ifndef c_00432e26_h
#define c_00432e26_h 1

#include <windows.h>
#include "unsorted/fn_0060f640_str.h"
#include "unsorted/fn_00432c88_Object.h"

// HYPOTHESIS: the 0x180-byte record 0x00432e26 builds and slot 0x30 of field_8D00 fills; its
// name is not known. field_20 is compared with the 0x1000 that fn_00433d8a sends.
class c_00432e26
{
public:
	c_00432e26();
	virtual ~c_00432e26() {}

	fn_0060f640_str field_4;
	fn_00432c88_Object field_10;	// HYPOTHESIS: the session's id
	int field_20;
	short field_24;	// HYPOTHESIS: 0x00432a9e and 0x00432cea copy both shorts
	short field_26;
	char field_28[ 10 ];	// the bytes fn_00433ca0 copies to its fn_004309ad_Object
	char pad32[ 0x17c - 0x32 ];
	short field_17C;	// HYPOTHESIS: how many bytes field_28 holds
};

#endif	// c_00432e26_h
