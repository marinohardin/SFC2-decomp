// Unit:      unsorted/tSFCStream_00672AA0.cpp
// Functions: 0x00672aa0 to 0x00672aa0, 1 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   sdk-release (harness/units.json)

#include <stdlib.h>

#include "unsorted/sfcstreams.h"
#include "unsorted/tQBoxRectListEx.h"
#include "unsorted/tGLRectI.h"

// HYPOTHESIS: the object is the list of rectangles (0x00672f80 calls it on the global 0x00c68c10)
// and the argument a rectangle; the symbol table has the function under the stream's name.
// Appends the rectangle, growing the block by sixteen entries.
// FUNCTION: STARFLEETOP 0x00672aa0
void tSFCStream::mWriteStringToStream( char *str )
{
	tQBoxRectListEx *list = (tQBoxRectListEx *)this;
	if ( list->field_08 + 1 >= list->field_0c )
	{
		int capacity = list->field_0c + 16;
		char *entries = (char *)realloc( list->field_04, capacity * sizeof( tGLRectI ) );
		if ( !entries )
			return;
		list->field_0c = capacity;
		list->field_04 = entries;
	}
	( (tGLRectI *)list->field_04 )[list->field_08] = *(tGLRectI *)str;
	list->field_08++;
}
