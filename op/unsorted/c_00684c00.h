//	c_00684c00.h: the object 0x00684c00 builds.
// Evidence:  class (two of it side by side in tTextEdit, at +0x150 and +0x180; original file unknown)

#ifndef c_00684c00_h
#define c_00684c00_h 1

class tObjBase;
class tStream;
struct tRect;

// HYPOTHESIS: a 0x30-byte member of tTextButtonAsset, tTextEditAsset, tTextButton and tTextEdit;
// tTextEdit's constructor (0x00697160) builds two of them side by side, and its unwind states
// show no destructor.
class c_00684c00
{
public:
	c_00684c00();	// 0x00684c00
#ifdef c_00684c00_destructor	// MATCH-ONLY: only the asset factory's unwind states call one
	~c_00684c00();
#endif
	// HYPOTHESIS: the stream reader and writer, by their callers (0x00679f20 and 0x00679e10,
	// tTextEditAsset's 0x006983d0 and 0x00698300), which go on with the stream they return.
	tStream& fn_00684c30( tStream& s );
	tStream& fn_00684c90( tStream& s );
	// HYPOTHESIS: takes the global object handed to it when an asset is loaded (0x00686b50,
	// 0x00697230).
	void fn_00684cf0( const c_00684c00& x );
	// HYPOTHESIS: draws the object inside the area (0x006867f0).
	void fn_00684d30( tObjBase *object, const tRect *area );

	unsigned char field_00[ 0x30 ];
};

typedef char c_00684c00_size_is_0x30[ sizeof( c_00684c00 ) == 0x30 ? 1 : -1 ];

#endif	// c_00684c00_h
