// Unit:      unsorted/fn_0068D000.cpp
// Functions: 0x0068d1c0 to 0x0068d250, 2 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   sdk-release (harness/units.json)

#define THTMLSEGMENT_INLINE_CONSTRUCTOR 1
#include "unsorted/tImageSegment.h"
#include "unsorted/tListBox_Base.h"	// g_00c69100
#include "unsorted/tScrollBar.h"	// c_tScrollBar_FieldA8

int fn_00675ec0( const tString &name );

// HYPOTHESIS: the image's name is the part of src between the last separator and the dot after it.
// FUNCTION: STARFLEETOP 0x0068d250
tImageSegment::tImageSegment( tString &src, unsigned short align, unsigned short kind, tDir dir )
{
	field_38 = src;
	field_60 = kind;
	field_64 = 0;
	field_68 = 0;
	field_6c = align;

	int start = 0;
	int length = src.mStrLen();
	for ( ;; )
	{
		int pos = src.find( "/", start );
		if ( pos < 0 || pos >= length )
			pos = src.find( "\\", start );
		if ( pos < 0 || pos >= length )
			break;
		start = pos + 1;
	}
	tString name = src.substr( start, src.find( ".", start ) - start );

	switch ( kind )
	{
		case 1:
			field_64 = fn_00675ec0( name );
			if ( field_64 )
				field_68 = g_00c69100.fn_006770a0( field_64 );
			if ( field_68 )
			{
				field_32 = field_68->field_00;
				field_34 = field_68->field_02;
			}
			break;
	}

	switch ( align )
	{
		case 0:
			field_36 = (unsigned short)field_34 >> 1;
			break;
		case 1:
			field_36 = 12;
			break;
		case 2:
			field_36 = field_34;
			break;
	}
}
