//	tTextLine.h: name from the RTTI; original file unknown.

#ifndef tTextLine_h
#define tTextLine_h 1

#include <vector>
#include "Tiger/tstring.h"
#include "unsorted/tHTMLLine.h"
#include "unsorted/tTextSegment.h"

// HYPOTHESIS: two small members of tTextLine with inline constructors, read from the store order
// in 0x0068bb30; their names and member types are not known.
struct fn_0068bb30_Flags
{
	fn_0068bb30_Flags() { field_05 = 0; field_04 = 0; field_00 = 0; field_02 = 0; }
	// HYPOTHESIS: an inline member that adds the margins, read from the order in which 0x0068c260
	// subtracts them.
	int fn_0068c260_Margins() const { return field_05 + field_04; }

	unsigned char field_00;	// HYPOTHESIS: the alignment: 1 centres the line, 2 sets it to the right
	short field_02;
	unsigned char field_04;	// HYPOTHESIS: the left margin
	unsigned char field_05;	// HYPOTHESIS: the right margin
};

struct fn_0068bb30_State
{
	fn_0068bb30_State() : field_00( 0x1010a ), field_08( 0 ) {}

	int field_00;
	int field_04;
	int field_08;
};

// Vftable 0x007b87e4, ten slots. HYPOTHESIS: the member types and the slots' argument types
// (unsorted/tHTMLLine.h).
class tTextLine : public tHTMLLine
{
public:
#ifdef TTEXTLINE_NOTHROW_CONSTRUCTOR
	// MATCH-ONLY: 0x0068d900 has no unwinding state for this constructor, as where its body is seen.
	tTextLine( int a, short b ) throw();
#else
	tTextLine( int a, short b );
#endif
	virtual ~tTextLine();
	virtual void vfunction4( short a );	// 0x0068ef10
	virtual void vfunction5( tSurface *surface, tPoint *point, const tRect *area, bool whole );	// 0x0068c260
	virtual short vfunction6( tPoint point );	// 0x0068c7e0
	virtual int vfunction7( const tString &a );	// 0x0068c890
	virtual void vfunction8( int a );	// 0x0068bb10
#ifdef THTMLLINE_SHORT_LINK	// MATCH-ONLY: see unsorted/tHTMLLine.h
	virtual void vfunction9( int a, short b, tString &c );
#else
	virtual void vfunction9( int a, int b, tString &c );	// 0x0068bfd0
#endif
	virtual void vfunction10( std::vector<tHTMLLine*> *lines, unsigned int width );	// 0x0068c4a0
	tTextLine *fn_0068bb90( unsigned char flags );
	void fn_0068bc40( int a, int b );
	void fn_0068bd70();	// HYPOTHESIS: measures the line again after its segments changed
	// HYPOTHESIS: appends the segment; one that does not fit goes to a new line, which is returned
	// (0 otherwise).
	tTextLine *fn_0068bdb0( tTextSegment *segment, int b );
	tTextLine *fn_0068c0f0( int a );	// HYPOTHESIS: makes an empty line with this one's settings
	// HYPOTHESIS: appends the character; it always returns 0, and the type is taken from fn_0068bdb0.
	tTextLine *fn_0068c140( unsigned short c, const fn_0068bb30_State *state );

#ifndef THTMLLINE_COMMON_MEMBERS	// MATCH-ONLY: see unsorted/tHTMLLine.h
	char field_04;
	unsigned short field_06;	// HYPOTHESIS: the height
	unsigned short field_08;	// HYPOTHESIS: the width of the segments
#endif
	int field_0c;
	// HYPOTHESIS: the line's segments, which it owns; the last one is used as a tTextSegment.
	std::vector<tTextSegment *> field_10;
	unsigned short field_20;	// HYPOTHESIS: the base line, from the top
	unsigned short field_22;	// HYPOTHESIS: the width of the page
	fn_0068bb30_Flags field_24;
	fn_0068bb30_State field_2c;
	short field_38;	// HYPOTHESIS: a list item's number; below 0 the item has a square instead
};

#endif	// tTextLine_h
