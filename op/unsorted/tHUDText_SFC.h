//	tHUDText_SFC.h: tState_Namespace_HUDText::tHUDText_SFC, the lines of text drawn on the
//	tactical display, and its base tHUDText_Base.
// Evidence:  RTTI for both classes; vtables 0x007aae10 (tHUDText_Base: six slots, slots 1 to 5
//            _purecall) and 0x007aadf4 (tHUDText_SFC, all six filled); the constructor 0x0050a321
//            clears +4 to +0x18, +0x28 and +0x2c; 0x0050a3cd loads the font "Arial8" into +0x2c
//            and sets the byte at +0x28 when none loads (original file unknown)

#ifndef tHUDText_SFC_h
#define tHUDText_SFC_h 1

class tBitmapFontEx;

// HYPOTHESIS: also declared in unsorted/tHUDText_Base.cpp, with the destructor only; this is
// the full vtable.
class tHUDText_Base
{
public:
	virtual ~tHUDText_Base();							// slot 0, 0x0050a3a9
	virtual void vfunction2() = 0;						// slot 1
	virtual void vfunction3( const char *psz, int n ) = 0;		// slot 2
	virtual void vfunction4( const unsigned short *psz, int n ) = 0;	// slot 3
	virtual void vfunction5( int *pSurface ) = 0;		// slot 4
	virtual void vfunction6( int x0, int y0, int x1, int y1 ) = 0;	// slot 5
};
typedef char tHUDText_Base_size_is_0x4[ sizeof( tHUDText_Base ) == 0x4 ? 1 : -1 ];

namespace tState_Namespace_HUDText
{

class tHUDText_SFC : public tHUDText_Base
{
public:
	tHUDText_SFC();										// 0x0050a321
	virtual ~tHUDText_SFC();							// 0x0050a360
	// 0x0050b3c8: removes the first line (0x0050b4d9) until none is left.
	virtual void vfunction2();
	// 0x0050a66f: widens the text to 16 bits and adds it as a line (0x0050a552).
	virtual void vfunction3( const char *psz, int n );
	// 0x0050a60c: copies the text and adds it as a line (0x0050a552).
	virtual void vfunction4( const unsigned short *psz, int n );
	// 0x0050a419: draws the lines that fit between field_10 and field_18; the argument's slots
	// 3, 7, 8, 10 and 11 are called.
	virtual void vfunction5( int *pSurface );
	// 0x0050b659: stores the four arguments at +0xc to +0x18.
	virtual void vfunction6( int x0, int y0, int x1, int y1 );

	// HYPOTHESIS: members, since each reads or writes this class's fields through ECX.
	bool fn_0050a3cd();									// loads the font
	void fn_0050a4d2( int *pSurface, int x, int y, int *pLine );	// draws one line
	void fn_0050a552( int nLength, unsigned short *psz, int n );	// adds a line
	void fn_0050b4d9();									// removes the first line

	// HYPOTHESIS: the first line; each line holds the next at +0 and its height at +0xc.
	int *field_04;
	int field_08;
	int field_0c;				// the area vfunction6 sets: left
	int field_10;				// top
	int field_14;				// right
	int field_18;				// bottom
	int field_1c;				// set by vfunction5 from the surface (slot 3's result +0x38)
	int field_20;				// set by vfunction5 from the surface's slot 10
	int field_24;				// set by vfunction5 from the surface's slot 11
	char field_28;				// set when no font could be loaded
	tBitmapFontEx *field_2c;	// the font
};
typedef char tHUDText_SFC_size_is_0x30[ sizeof( tHUDText_SFC ) == 0x30 ? 1 : -1 ];

}	// namespace tState_Namespace_HUDText

#endif // tHUDText_SFC_h
