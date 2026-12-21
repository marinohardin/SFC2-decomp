// Unit:      unsorted/fn_0048D000.cpp
// Functions: 0x0048dee8 to 0x0048dee8, 1 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)

#include "unsorted/tGenericRect.h"

// HYPOTHESIS: returns the index-th child of the object that is a tGenericRect (counted from 0).
// FUNCTION: STARFLEETOP 0x0048dee8
tGenericRect *fn_0048dee8( int index, tObjBase *parent )
{
	for ( tObjBase *child = parent->field_24; child; child = child->field_04 )
	{
		tGenericRect *rect = dynamic_cast<tGenericRect *>( child );
		if ( rect )
		{
			if ( index == 0 )
				return rect;
			index--;
		}
	}
	return 0;
}
