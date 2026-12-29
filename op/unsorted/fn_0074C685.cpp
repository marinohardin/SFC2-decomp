// Unit:      unsorted/fn_0074C685.cpp
// Functions: 0x0074c685 to 0x0074c69d, 3 in op/UNITS.tsv
// Evidence:  marker (functions with no unit or class evidence from an object start the exe shows; original file unknown)
// Profile:   game-release (harness/units.json)

#include <stdio.h>

class fn_00404230_Item;
extern const unsigned long g_007bd460[];
extern const char* g_0089253c[];

// FUNCTION: STARFLEETOP 0x0074c69d
fn_00404230_Item* fn_0074c69d( unsigned long name, unsigned long mode )
{
	unsigned long atEnd = mode & 4;
	mode &= ~4;
	int index = 0;
	while ( g_007bd460[index] && g_007bd460[index] != mode )
		++index;
	if ( g_007bd460[index] )
	{
		FILE* stream = fopen( (const char*)name, g_0089253c[index] );
		if ( stream )
		{
			if ( !atEnd || !fseek( stream, 0, SEEK_END ) )
				return (fn_00404230_Item*)stream;
			fclose( stream );
		}
	}
	return 0;
}
