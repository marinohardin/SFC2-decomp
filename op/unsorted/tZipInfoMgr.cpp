// Unit:      unsorted/tZipInfoMgr.cpp
// Functions: 0x006284c0 to 0x006284c0, 1 in op/UNITS.tsv
// Evidence:  class (the class of the exe's symbol; original file unknown)
// Profile:   sdk-release (harness/units.json)

#include <ctype.h>
#include <stdlib.h>

#include "Tiger/tbasicfile.h"
#include "Tiger/tZipInfoMgr.h"


// HYPOTHESIS: the name compare function bsearch is given (0x00628540).
int		fn_00628540( const char *, const char ** );

// FUNCTION: STARFLEETOP 0x006284c0
const tZipInfoMgr::tZipEntry *tZipInfoMgr::mFindEntry( const char *pName ) const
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

	return (const tZipEntry *)bsearch( name, field_0, field_4, sizeof( tZipEntry ),
		(int (*)( const void *, const void * ))fn_00628540 );
}
