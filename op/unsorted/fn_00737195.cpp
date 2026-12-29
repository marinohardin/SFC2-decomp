// Unit:      unsorted/fn_00737195.cpp
// Functions: 0x00737195 to 0x00737356, 5 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)

#include <stdio.h>

void fn_0073a9ef( FILE* stream );
void fn_0073aa41( FILE* stream );
extern "C" int __cdecl _fclose_lk( FILE* stream );

// FUNCTION: STARFLEETOP 0x00737325
int __cdecl fclose( FILE* stream )
{
	int result = EOF;
	if ( stream->_flag & _IOSTRG )
		stream->_flag = 0;
	else
	{
		fn_0073a9ef( stream );
		result = _fclose_lk( stream );
		fn_0073aa41( stream );
	}
	return result;
}
