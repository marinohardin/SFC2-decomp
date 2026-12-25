// Unit:      unsorted/tImageSegment.cpp
// Functions: 0x0068d3d0 to 0x0068d610, 4 in op/UNITS.tsv
// Evidence:  class (functions of this class outside every evidenced unit; original file unknown)
// Profile:   sdk-release (harness/units.json)

#include <ctype.h>
#include <new>
#include "Tiger/tgfsys.h"
#define THTMLSEGMENT_INLINE_DESTRUCTOR
#include "unsorted/tHTMLSegment.h"
#include "unsorted/tListBox_Base.h"	// g_00c69100
#include "unsorted/tSurface.h"

// HYPOTHESIS: only what the functions here need is declared; the layout is partly recovered.
class tImageSegment : public tHTMLSegment
{
public:
	// HYPOTHESIS: 0x0068d250, as fn_0068d480 calls it; kind is taken as what field_60 holds.
	tImageSegment( tString &src, int align, int kind, tDir dir );
	virtual ~tImageSegment();
	virtual void vfunction3( tSurface *surface, tPoint *point, const tRect *area );	// 0x0068d610
	tImageSegment *fn_0068d3d0( unsigned char flags );

	tString field_38;
	int field_60;	// HYPOTHESIS: the kind of image: 1 an asset, 2 one the segment owns
	int field_64;	// HYPOTHESIS: the asset's id
	c_tScrollBar_FieldA8 *field_68;
	int field_6c;	// HYPOTHESIS: only the size fn_0068d480 allocates shows it
};

typedef char tImageSegment_size_is_0x70[ sizeof( tImageSegment ) == 0x70 ? 1 : -1 ];

// MATCH-ONLY: spells out the compiler-generated deleting destructor; it stands above the
// destructor's definition, so the call stays out of line.
// FUNCTION: STARFLEETOP 0x0068d3d0
tImageSegment *tImageSegment::fn_0068d3d0( unsigned char flags )
{
	this->tImageSegment::~tImageSegment();
	if ( flags & 1 )
		::operator delete( this );
	return this;
}

// FUNCTION: STARFLEETOP 0x0068d3f0
tImageSegment::~tImageSegment()
{
	if ( field_68 )
	{
		switch ( field_60 )
		{
			case 1:
				g_00c69100.fn_006773e0( field_64 );
				break;
			case 2:
				::operator delete( field_68 );
				break;
		}
	}
}

// HYPOTHESIS: makes the segment for an image file, its kind chosen by the file name's extension;
// 0 when the name has none or an unknown one.
// FUNCTION: STARFLEETOP 0x0068d480
tImageSegment *fn_0068d480( tString &src, int align, tDir dir )
{
	int length = src.mStrLen();
	int pos = src.rfind( "." );
	if ( pos >= 0 && pos < length )
	{
		int kind;
		pos++;
		tString extension = src.substr( pos, length - pos );

		for ( int i = 0; i < extension.mStrLen(); i++ )
			extension[ i ] = toupper( extension[ i ] );

		if ( extension == "SPR" )
			kind = 1;
		else if ( extension == "JPG" || extension == "JPEG" )
			kind = 2;
		else
			return 0;

		return new tImageSegment( src, align, kind, dir );
	}
	return 0;
}

// FUNCTION: STARFLEETOP 0x0068d610
void tImageSegment::vfunction3( tSurface *surface, tPoint *point, const tRect *area )
{
	if ( field_60 > 0 )
	{
		if ( field_60 <= 2 )
		{
			if ( field_68 )
			{
				surface->fn_00675280( field_68, point->x, point->y - field_36, area, 0, 1 );
				point->x += field_32;
			}
			else
				point->x += field_32;
		}
		else
			point->x += field_32;
	}
	else
		point->x += field_32;
}
