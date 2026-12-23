//	tGLPixFmt.h: tGLPixFmt, a pixel format: four colour components and the format's id.
//	Names and signatures are the SDK library's symbols (??0tGLPixFmt@@QAE@W4ePixFmtID@0@@Z at
//	0x006a0ee0, ?mSetMask@tComponent@tGLPixFmt@@QAEXK@Z at 0x006a0e90, and the methods below);
//	vtable 0x007959d8 has one slot, the deleting destructor.

#ifndef tGLPixFmt_h
#define tGLPixFmt_h 1

#include "unsorted/tGLRgbQuad.h"

// Size 0x3c: the constructor (0x006a0ee0) clears four 0xc-byte components from +0x4, then sets
// the id at +0x34 and a byte count at +0x38 (1 and 8 for the palette format); tGLDC and
// tSWView3D keep 0x3c bytes for one.
class tGLPixFmt
{
public:
	// The values are not named by any symbol; 1 is the 8-bit palette format (the constructor).
	enum ePixFmtID
	{
	};

	// A colour component: 0x006b0b00 and 0x004b65af shift a colour byte right by the
	// second member and left by the third.
	class tComponent
	{
	public:
		void mSetMask( unsigned long mask );

		// HYPOTHESIS: the mask mSetMask stores
		unsigned long field_0000;
		unsigned long field_0004;
		unsigned long field_0008;
	};

	tGLPixFmt( ePixFmtID id );
	virtual ~tGLPixFmt();

	unsigned char mSetFormatRGB( unsigned long param_1, unsigned long param_2, unsigned long param_3, unsigned long param_4, unsigned long param_5 );
	unsigned char mSetFormatPAL8();
	// 0x006a11a0 and 0x006a11f0: the ids, then for id 10 the 0x30 bytes of the components.
	unsigned char operator!=( const tGLPixFmt& other ) const;
	unsigned char operator==( const tGLPixFmt& other ) const;
	static ePixFmtID mDeterminePixFmtID( unsigned long param_1, unsigned long param_2, unsigned long param_3, unsigned long param_4, unsigned long param_5 );
	// 0x006b0b00 (the SDK library) and the game's copy 0x004b65af take the colour as four
	// values or as a tGLRgbQuad: red is its byte 2 and goes through field_0004, green (byte 1)
	// through field_0010, blue (byte 0) through field_001c, the fourth byte through field_0028.
	unsigned long operator()( unsigned long r, unsigned long g, unsigned long b, unsigned long a ) const;
	unsigned long operator()( const tGLRgbQuad& color ) const;

	// HYPOTHESIS: red, green, blue and the fourth byte, in that order (operator() above).
	// HYPOTHESIS: one array of four in the original, whose element has a constructor that clears
	// it: the constructor (0x006a0ee0) and the assignments inlined at 0x006b11a0 and 0x006b1ee0
	// go through the components in a loop of four, which separate members do not give.
	tComponent field_0004;
	tComponent field_0010;
	tComponent field_001c;
	tComponent field_0028;
	// The id (the constructor stores 1 for the palette format)
	ePixFmtID field_0034;
	// HYPOTHESIS: the bits per pixel (8 for the palette format)
	unsigned long field_0038;
};

// The original expands this in its callers; unsorted/tSfcApp3d.cpp (0x0040b3bf) emits the copy.
// FUNCTION: STARFLEETOP 0x0040b4c6
// FUNCTION: STARFLEETOP 0x0040b4bf
inline tGLPixFmt::~tGLPixFmt()
{
}

// MATCH-ONLY: the body of operator()( r, g, b, a ) for the callers that expand it in place
// (0x006aedb0 and Gouraud, 0x006b0320). The original has one operator, expanded there and also
// emitted at 0x006b0b00; defined inline here, no unit emits it, and defined out of line only,
// the profile does not expand it. Red comes first here and blue first at 0x006b0b00: a free
// function's expansion orders the terms differently from the member's.
inline unsigned long PackColor( const tGLPixFmt *format, unsigned long r, unsigned long g, unsigned long b, unsigned long a )
{
	unsigned long pixel = ( ( r & 0xff ) >> format->field_0004.field_0004 ) << format->field_0004.field_0008;
	pixel |= ( ( g & 0xff ) >> format->field_0010.field_0004 ) << format->field_0010.field_0008;
	pixel |= ( ( b & 0xff ) >> format->field_001c.field_0004 ) << format->field_001c.field_0008;
	pixel |= ( ( a & 0xff ) >> format->field_0028.field_0004 ) << format->field_0028.field_0008;
	return pixel;
}

// HYPOTHESIS: the type and member names are descriptive.
struct tPixFmtEntry
{
	tGLPixFmt::ePixFmtID id;
	unsigned long bpp;
	unsigned long r;
	unsigned long g;
	unsigned long b;
	unsigned long a;
};

extern tPixFmtEntry g_00884758[8];

typedef char tGLPixFmt_tComponent_size_is_0xc[ sizeof( tGLPixFmt::tComponent ) == 0xc ? 1 : -1 ];
typedef char tGLPixFmt_size_is_0x3c[ sizeof( tGLPixFmt ) == 0x3c ? 1 : -1 ];

#endif // tGLPixFmt_h
