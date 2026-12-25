//	tImageSegment.h: name from the RTTI; original file unknown.

#ifndef tImageSegment_h
#define tImageSegment_h 1

#include "Tiger/tstring.h"
#include "Tiger/tgfsys.h"
#include "unsorted/tHTMLSegment.h"

class c_tScrollBar_FieldA8;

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

tImageSegment *fn_0068d480( tString &src, int align, tDir dir );

#endif	// tImageSegment_h
