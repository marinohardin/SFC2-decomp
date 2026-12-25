//	tAsset.h: tAsset, tBoundAsset and tStaticTextAsset, the assets a screen is built from.
// Evidence:  class (RTTI: tAsset type descriptor 0x00853978, tStaticTextAsset 0x008546f0, whose
// bases are tBoundAsset and tAsset; original file unknown)

#ifndef tAsset_h
#define tAsset_h 1

#include "unsorted/tNetControl.h"	// tString
#include <vector>

class tStream;

class c_00678500;

// HYPOTHESIS: only what tListBox_Base::vfunction37 reads is declared; slot names unknown.
class tAsset
{
public:
	tAsset();
	virtual ~tAsset();
	short fn_00675bf0();
	// MATCH-ONLY: the compiler's deleting destructor, written out as a member.
	tAsset* fn_00677d00( unsigned int flags );
	// vftable 0x007b7ad8: slot 0 the destructor (deleting form 0x00677d00), slots 1 to 3 are
	// empty functions that return 0 or nothing (0x006db8f0, 0x006d1e40, 0x0069f470), and the
	// two stream slots follow.
	// The derived assets override them (tVisGroupAsset, the control assets) with a member of
	// c_00678500's type: slot 1 takes an id and makes an object for it, slot 2 assigns that
	// member from the argument, slot 3 returns its address.
	virtual void *vfunction2( int id );
	virtual void vfunction3( const c_00678500& x );
	virtual c_00678500 *vfunction4();
	virtual tStream& vfunction5( tStream& s );
	virtual tStream& vfunction6( tStream& s );

	int field_04;
	// HYPOTHESIS: field names and types unknown; the second string sits at an odd 2-byte offset.
#pragma pack(push, 1)
	tString field_08;
	short field_30;
	tString field_32;
	short field_5A;
#pragma pack(pop)
};
typedef char tAsset_size_check[ sizeof( tAsset ) == 0x5c ? 1 : -1 ];


// MATCH-ONLY: the original inlines this destructor into the derived ones.
// FUNCTION: STARFLEETOP 0x00677ca0
inline tAsset::~tAsset()
{
}

// The layouts below come from the asset factory fn_00676a30, which inlines most constructors;
// the sizes are the ones it allocates.
#pragma pack(push, 1)
class tCastItem : public tAsset
{
public:
	tCastItem();
	virtual ~tCastItem();
	virtual tStream& vfunction5( tStream& s );
	virtual tStream& vfunction6( tStream& s );

	// HYPOTHESIS: field names and types unknown.
	int field_5C;
	short field_60;
	int field_62;
	int field_66;
};

class tBmpAsset : public tCastItem
{
public:
	tBmpAsset();
	virtual ~tBmpAsset();
	virtual tStream& vfunction5( tStream& s );
	virtual tStream& vfunction6( tStream& s );

	// HYPOTHESIS: field names and types unknown.
	unsigned char field_6A;
	unsigned char field_6B;
	unsigned char field_6C;
};
#pragma pack(pop)

inline tCastItem::tCastItem()
{
	field_62 = 0;
	field_5C = 0;
	field_60 = 0;
	field_66 = 0;
}

// HYPOTHESIS: 0x00695180 releases the buffer held in field_66.
void fn_00695180( void *p ) throw();

// The original holds a copy of this destructor (0x00677e50) and expands it into ~tBmpAsset;
// one inline definition, claimed here, so every copy is a COMDAT any copy will do.
// FUNCTION: STARFLEETOP 0x00677e30
// FUNCTION: STARFLEETOP 0x00677e50
inline tCastItem::~tCastItem()
{
	if ( field_66 )
		fn_00695180( (void*)field_66 );
}

// MATCH-ONLY: the original expands this constructor in some callers (fn_00676a30 kind 1) and has
// an out-of-line copy for others; tBmpAsset.cpp defines that copy itself.
#ifndef tBmpAsset_out_of_line
inline tBmpAsset::tBmpAsset()
{
	field_6A = 0xff;
	field_6C = 0xff;
	field_6B = 0;
}
#endif

class tBoundAsset : public tAsset
{
public:
	tBoundAsset();
	virtual ~tBoundAsset();
	virtual tStream& vfunction5( tStream& s );
	virtual tStream& vfunction6( tStream& s );

	short field_5C;	// HYPOTHESIS: the width
	short field_5E;	// HYPOTHESIS: the height
};

class tStaticTextAsset : public tBoundAsset
{
public:
	tStaticTextAsset();
	virtual ~tStaticTextAsset();
	virtual tStream& vfunction5( tStream& s );	// 0x0067bc30
	virtual tStream& vfunction6( tStream& s );	// 0x0067bca0

	// HYPOTHESIS: the factory builds 0x3c bytes at +0x60 with one constructor (0x0068a440), so
	// these four are probably one member of a class not declared yet.
	tString field_60;	// HYPOTHESIS: the text
	unsigned int field_88;	// HYPOTHESIS: the font: size in the low byte, style in the high byte
	unsigned int field_8C;	// HYPOTHESIS: a colour
	unsigned int field_90;	// HYPOTHESIS: a second colour
	unsigned char field_94[ 0x9c - 0x94 ];
};

class tGenericRectAsset : public tBoundAsset
{
public:
	tGenericRectAsset();
	// The destructor is implicit: 0x0067c130 stores no vftable of this class.
	virtual tStream& vfunction5( tStream& s );	// 0x0067c030
	virtual tStream& vfunction6( tStream& s );	// 0x0067c0a0

	tString field_60;	// HYPOTHESIS: a name
};

inline tGenericRectAsset::tGenericRectAsset()
{
}

class tBrowserAsset : public tBoundAsset
{
public:
	tBrowserAsset();
	virtual ~tBrowserAsset();
	virtual tStream& vfunction5( tStream& s );	// 0x0067bde0
	virtual tStream& vfunction6( tStream& s );	// 0x0067be90

	tString field_60;	// HYPOTHESIS: a name
	int field_88;
};

inline tBrowserAsset::tBrowserAsset()
{
	field_88 = 0;
}

class tGenericBmpAsset : public tBmpAsset
{
public:
	tGenericBmpAsset();
	virtual ~tGenericBmpAsset();
	virtual tStream& vfunction5( tStream& s );	// 0x0067c1a0
	virtual tStream& vfunction6( tStream& s );	// 0x0067c260

	tString field_70;	// HYPOTHESIS: a name
};

inline tGenericBmpAsset::tGenericBmpAsset()
{
}

// HYPOTHESIS: a 0x50-byte member of tControlAsset and tVisGroupAsset; constructor 0x00678500.
// The factory's unwind states show no destructor.
class c_00678500
{
public:
	c_00678500();
	tStream& fn_0067f5d0( tStream& s );	// HYPOTHESIS: the stream writer, by its caller 0x0067b2b0
	tStream& fn_0067f6e0( tStream& s );	// HYPOTHESIS: the stream reader, by its caller 0x0067aef0

	unsigned char field_00[ 0x50 ];
};

// HYPOTHESIS: a 0x30-byte member of tTextButtonAsset; constructor 0x00684c00.
class c_00684c00
{
public:
	c_00684c00();
#ifndef tButtonAsset_strings	// MATCH-ONLY: the button destructors make no call for it
	~c_00684c00();
#endif
	// HYPOTHESIS: the stream reader and writer, by their callers 0x00679f20 and 0x00679e10.
	tStream& fn_00684c30( tStream& s );
	tStream& fn_00684c90( tStream& s );
#ifdef c_00684c00_draw	// seen by tTextButton's unit alone
	// HYPOTHESIS: both as tTextButton calls them: one takes the object at 0x00c69308 when the
	// asset is loaded (0x00686b50), the other draws the button inside the area (0x006867f0).
	void fn_00684cf0( const c_00684c00& x );
	void fn_00684d30( class tObjBase *object, const struct tRect *area );
#endif

	unsigned char field_00[ 0x30 ];
};

// RTTI: tControlAsset's bases are tAsset; tSliderAsset's are tControlAsset and tAsset
// (type descriptor 0x00853b50).
class tControlAsset : public tAsset
{
public:
	tControlAsset();
	virtual ~tControlAsset();
	virtual void vfunction3( const c_00678500& x );	// 0x00678f50: assigns field_60
	virtual tStream& vfunction5( tStream& s );	// 0x00684a30
	virtual tStream& vfunction6( tStream& s );	// 0x00684a50
	int field_5C;
	c_00678500 field_60;
};
// FUNCTION: STARFLEETOP 0x00678ce0
inline tControlAsset::tControlAsset()
{
	field_5C = 0;
}

class tSliderAsset : public tControlAsset
{
public:
	tSliderAsset();
	virtual ~tSliderAsset();
	virtual tStream& vfunction5( tStream& s );
	virtual tStream& vfunction6( tStream& s );

	// HYPOTHESIS: field types and names unknown; tScrollBar::mLoad (0x004c878a) reads these.
	short field_B0;	// HYPOTHESIS: the bar's width
	short field_B2;	// HYPOTHESIS: the bar's height
	int field_B4;	// HYPOTHESIS: identifies the thumb's image
	tString field_B8;	// HYPOTHESIS: a name; the part before the first '.' is kept
};

inline tSliderAsset::tSliderAsset()
{
	field_B2 = 0;
	field_B0 = 0;
	field_B4 = 0;
}

class tScrollBoxAsset : public tControlAsset
{
public:
	tScrollBoxAsset();
	virtual ~tScrollBoxAsset();
	virtual tStream& vfunction5( tStream& s );
	virtual tStream& vfunction6( tStream& s );

	short field_B0;
	short field_B2;
	int field_B4;
	int field_B8;
	tString field_BC;	// HYPOTHESIS: a name
};

inline tScrollBoxAsset::tScrollBoxAsset()
{
	field_B2 = 0;
	field_B0 = 0;
}

class tNavigatorAsset : public tControlAsset
{
public:
	tNavigatorAsset();
	virtual ~tNavigatorAsset();
	virtual tStream& vfunction5( tStream& s );
	virtual tStream& vfunction6( tStream& s );

	short field_B0;
	short field_B2;
	tString field_B4;	// HYPOTHESIS: a name
	int field_DC;
	int field_E0;
};

inline tNavigatorAsset::tNavigatorAsset()
{
	field_B2 = 0;
	field_B0 = 0;
	field_E0 = 0;
	field_DC = 0;
}

class tTextEditAsset : public tControlAsset
{
public:
	tTextEditAsset();
	virtual ~tTextEditAsset();
	void *scalar_deleting_destructor( unsigned char flags );

	// HYPOTHESIS: field names and types unknown.
	unsigned char field_B0[ 0x14c - 0xb0 ];
};

class tTableAsset : public tAsset
{
public:
	tTableAsset();
	virtual ~tTableAsset();
	// MATCH-ONLY: the deleting destructor, written out in its unit.
	tTableAsset *scalar_deleting_destructor( unsigned char flags );

	// HYPOTHESIS: field names and types unknown.
	short field_5C;
	short field_5E;
	short field_60;
	short field_62;
	short field_64;
	short field_66;
	int field_68;
	// HYPOTHESIS: the element type is unknown; the constructor shows a vector's allocator byte
	// and three null pointers.
	std::vector<int> field_6C;
};

#endif	// tAsset_h
