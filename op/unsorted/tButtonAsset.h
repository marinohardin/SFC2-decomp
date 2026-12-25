//	tButtonAsset.h: tButtonAsset and the button assets derived from it.
// Evidence:  class (RTTI: tButtonAsset type descriptor 0x00882ff8, whose bases are tControlAsset
// and tAsset; tPushBtnAsset, tPushRectAsset, tTextButtonAsset and tValueBtnAsset derive from
// it; original file unknown)

#ifndef tButtonAsset_h
#define tButtonAsset_h 1

#include "unsorted/tAsset.h"
#include "unsorted/tSpriteCntl.h"

// The layouts come from the asset factory fn_00676a30; the sizes are the ones it allocates.
class tButtonAsset : public tControlAsset
{
public:
	tButtonAsset();
	virtual ~tButtonAsset();

	// HYPOTHESIS: field names and types unknown.
	// MATCH-ONLY: the destructors (tButtonAsset_dtor.h) need the two strings as members; the
	// other units read the same bytes by offset.
#ifdef tButtonAsset_strings
	tString field_B0;
	unsigned char field_D8[ 0xec - 0xd8 ];
	tString field_EC;
	unsigned char field_114[ 0x118 - 0x114 ];
#else
	unsigned char field_B0[ 0x118 - 0xb0 ];
#endif
};

class tPushBtnAsset : public tButtonAsset
{
public:
	tPushBtnAsset();
	virtual ~tPushBtnAsset();

	tSpriteCntl field_118;
};

inline tPushBtnAsset::tPushBtnAsset()
{
}

class tPushRectAsset : public tButtonAsset
{
public:
	tPushRectAsset();
	virtual ~tPushRectAsset();

	int field_118;
};

inline tPushRectAsset::tPushRectAsset()
{
}

class tTextButtonAsset : public tButtonAsset
{
public:
	tTextButtonAsset();
	virtual ~tTextButtonAsset();

	c_00684c00_Asset field_118;
};

inline tTextButtonAsset::tTextButtonAsset()
{
}

class tValueBtnAsset : public tButtonAsset
{
public:
	tValueBtnAsset();
	virtual ~tValueBtnAsset();

	short field_118;
	tSpriteCntl field_11C;
};

inline tValueBtnAsset::tValueBtnAsset()
{
	field_118 = 1;
}

#endif	// tButtonAsset_h
