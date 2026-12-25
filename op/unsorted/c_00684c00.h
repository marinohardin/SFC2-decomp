//	c_00684c00.h: the member 0x00684c00 builds, and the longer one the assets hold.
// Evidence:  class (two of it side by side in tTextEdit, at +0x150 and +0x180; original file unknown)

#ifndef c_00684c00_h
#define c_00684c00_h 1

class tStream;

// HYPOTHESIS: the class 0x00684c00 builds. tTextEdit's constructor (0x00697160) builds two of
// them 0x30 bytes apart, and its unwind states show no destructor.
class c_00684c00
{
public:
	c_00684c00();	// 0x00684c00
	// HYPOTHESIS: the stream reader and writer; tTextEditAsset's slots 6 and 5 (0x006983d0,
	// 0x00698300) go on with the stream they return.
	tStream& fn_00684c30( tStream& s );
	tStream& fn_00684c90( tStream& s );
	// HYPOTHESIS: the argument's type; tTextEdit (0x00697230) passes the address of a global.
	void fn_00684cf0( void *a );

	unsigned char field_00[ 0x30 ];
};

typedef char c_00684c00_size_is_0x30[ sizeof( c_00684c00 ) == 0x30 ? 1 : -1 ];

// HYPOTHESIS: what tTextButtonAsset and tTextEditAsset hold at +0x118, 0x34 bytes: a c_00684c00
// and a short. The short may be a member of each asset instead.
class c_00684c00_Asset : public c_00684c00
{
public:
	c_00684c00_Asset() {}
#ifndef tButtonAsset_strings	// MATCH-ONLY: the button destructors make no call for it
	~c_00684c00_Asset();
#endif

	short field_30;	// HYPOTHESIS: tTextEditAsset's constructor (0x006980b0) clears it
	unsigned char field_32[ 0x34 - 0x32 ];
};

#endif	// c_00684c00_h
