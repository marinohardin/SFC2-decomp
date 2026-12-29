// Unit:      unsorted/tSndZipInfoMgr.cpp
// Functions: 0x0066cec0 to 0x0066cf70, 2 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   sdk-release (harness/units.json)

#include <ctype.h>
#include <stdlib.h>
#include "Tiger/tbasicsoundfilezip.h"

// HYPOTHESIS: the name compare function bsearch is given (0x00628540), as tZipInfoMgr's.
int		fn_00628540( const char *, const char ** );

// FUNCTION: STARFLEETOP 0x0066cec0
const tSndZipInfoMgr::tSndZipEntry *tSndZipInfoMgr::fn_0066cec0( const char *pName ) const
{
	if ( field_4 == 0 )
		return 0;

	char name[260];
	for ( int i = 0; i < 260; i++ )
	{
		name[i] = tolower( pName[i] );
		if ( name[i] == '\\' )
			name[i] = '/';
		if ( name[i] == 0 )
			break;
	}

	return (const tSndZipEntry *)bsearch( name, field_0, field_4, sizeof( tSndZipEntry ),
		(int (*)( const void *, const void * ))fn_00628540 );
}
