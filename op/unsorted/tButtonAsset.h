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
	virtual tStream& vfunction5( tStream& s );
	virtual tStream& vfunction6( tStream& s );

	// HYPOTHESIS: field names and types unknown.
	// MATCH-ONLY: the destructors (tButtonAsset_dtor.h) need the two strings as members; the
	// other units read the same bytes by offset.
#ifdef tButtonAsset_strings
	fn_0068a440_Object field_B0;	// built by 0x0068a440
	tString field_EC;
	int field_114;
#else
	unsigned char field_B0[ 0x118 - 0xb0 ];
#endif
};

class tPushBtnAsset : public tButtonAsset
{
public:
	tPushBtnAsset();
	virtual ~tPushBtnAsset();
	virtual tStream& vfunction5( tStream& s );
	virtual tStream& vfunction6( tStream& s );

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
	virtual tStream& vfunction5( tStream& s );
	virtual tStream& vfunction6( tStream& s );

	// HYPOTHESIS: a width and a height, as in tBoundAsset; 0x00679af0 writes them as two shorts.
	short field_118;
	short field_11A;
};

inline tPushRectAsset::tPushRectAsset()
{
}

class tTextButtonAsset : public tButtonAsset
{
public:
	tTextButtonAsset();
	virtual ~tTextButtonAsset();
	virtual tStream& vfunction5( tStream& s );
	virtual tStream& vfunction6( tStream& s );

	c_00684c00 field_118;
	// HYPOTHESIS: a width and a height, as in tPushRectAsset; 0x00679e10 writes them as two shorts.
	short field_148;
	short field_14A;
};

inline tTextButtonAsset::tTextButtonAsset()
{
}

class tValueBtnAsset : public tButtonAsset
{
public:
	tValueBtnAsset();
	virtual ~tValueBtnAsset();
	virtual tStream& vfunction5( tStream& s );
	virtual tStream& vfunction6( tStream& s );

	short field_118;
	tSpriteCntl field_11C;
};

inline tValueBtnAsset::tValueBtnAsset()
{
	field_118 = 1;
}

#endif	// tButtonAsset_h
