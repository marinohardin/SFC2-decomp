//	tTextSegment.h: name from the RTTI; original file unknown.

#ifndef tTextSegment_h
#define tTextSegment_h 1

#include "Tiger/tstring.h"
#include "unsorted/tHTMLSegment.h"

struct fn_0068bb30_State;

// Object size 0x6c: 0x0068bfd0 allocates it. HYPOTHESIS: the base and the member types; only what
// the units here need is declared.
class tTextSegment : public tHTMLSegment
{
public:
	tTextSegment();	// 0x0068d0a0
	virtual ~tTextSegment();
	// HYPOTHESIS: a is the address of the text's settings, which 0x0068d110 copies to field_38;
	// tTextLine passes it on as an int.
	virtual void vfunction2( int a, short b );	// 0x0068d110
	virtual void vfunction3( tSurface *surface, tPoint *point, const tRect *area );	// 0x0068cf80
	virtual tTextSegment *vfunction5( int width, bool *broken );	// 0x0068caf0
	virtual tTextSegment *vfunction6( int width, bool *broken );	// 0x0068cdc0
	void fn_0068c940( const fn_0068bb30_State *state );	// HYPOTHESIS: measures the text again
	tTextSegment *fn_0068c9d0();	// HYPOTHESIS: splits off the text after the last space; 0 without one
	void fn_0068d1c0( unsigned short c, const fn_0068bb30_State *state );	// HYPOTHESIS: appends the character
	tTextSegment *fn_0068ee30( unsigned char flags );

	// HYPOTHESIS: the three are one fn_0068bb30_State (unsorted/tTextLine.h): the font and its
	// flags, the text's colour and the colour behind it. The constructor sets the first to 0x1010a.
	int field_38;
	int field_3c;
	int field_40;
	tString field_44;
};

typedef char tTextSegment_size_is_0x6c[ sizeof( tTextSegment ) == 0x6c ? 1 : -1 ];

#endif	// tTextSegment_h
