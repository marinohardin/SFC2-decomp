// Unit:      unsorted/tImageSegment.cpp
// Functions: 0x0068d3d0 to 0x0068d610, 4 in op/UNITS.tsv
// Evidence:  class (functions of this class outside every evidenced unit; original file unknown)
// Profile:   sdk-release (harness/units.json)

#include <new>
#include "unsorted/tHTMLSegment.h"
#include "unsorted/tSurface.h"

// HYPOTHESIS: only what the functions here need is declared; the layout is partly recovered.
class tImageSegment : public tHTMLSegment
{
public:
	virtual ~tImageSegment();
	virtual void vfunction3( tSurface *surface, tPoint *point, const tRect *area );	// 0x0068d610
	tImageSegment *fn_0068d3d0( unsigned char flags );

	char pad_38[0x60 - 0x38];
	int field_60;	// HYPOTHESIS: the state of the image's loading
	int field_64;
	c_tScrollBar_FieldA8 *field_68;
};

// MATCH-ONLY: spells out the compiler-generated deleting destructor, so that the destructor
// is not defined here.
// FUNCTION: STARFLEETOP 0x0068d3d0
tImageSegment *tImageSegment::fn_0068d3d0( unsigned char flags )
{
	this->tImageSegment::~tImageSegment();
	if ( flags & 1 )
		::operator delete( this );
	return this;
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
