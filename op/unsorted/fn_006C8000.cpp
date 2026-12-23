// Unit:      unsorted/fn_006C8000.cpp
// Functions: 0x006c83d0 to 0x006c83d0, 1 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   sdk-release (harness/units.json)

#include <stdlib.h>
#include <string.h>

// FUNCTION: STARFLEETOP 0x006c83d0
char* fn_006c83d0( const char* path, int* pSize )
{
	if ( path && *path == '\\' )
	{
		path++;
		int length = 0;
		while ( path[length] && path[length] != '\\' )
			length++;
		char* copy = (char*)malloc( length + 1 );
		if ( copy )
		{
			memcpy( copy, path, length );
			copy[length] = 0;
			*pSize = length + 1;
			return copy;
		}
	}
	return 0;
}
