// Unit:      unsorted/fn_00759000.cpp
// Functions: 0x007595c0 to 0x00759600, 2 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   sdk-release (harness/units.json)

#include "Tiger/tFile.h"

// FUNCTION: STARFLEETOP 0x007595c0
tPath tFile::mPath( void )
{
	return fPath;
}

// FUNCTION: STARFLEETOP 0x00759600
unsigned char tFile::mWrite8u( unsigned char* value )
{
	return mWriteByte( value );
}
