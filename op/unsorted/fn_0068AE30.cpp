// Unit:      unsorted/fn_0068AE30.cpp
// Functions: 0x0068ae30 to 0x0068ae30, 1 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   sdk-release (harness/units.json)

#include "Tiger/tgfsys.h"
#include "Tiger/tstring.h"

// Writes the path into the string as a "file://" address: the volume, the directories, the file.
// FUNCTION: STARFLEETOP 0x0068ae30
void fn_0068ae30( tString &s, tPath path )
{
	s = path.mGetName();
	tDir	dir = path.mGetParentDir();
	while ( true )
	{
		tString	name( dir.mGetName() );
		if ( name == "" && !dir.mGetParentDir().mValid() )
			break;
		s = name + "/" + s;
		dir = dir.mGetParentDir();
	}
	s = tString( "file://" ) + path.mGetParentDir().mGetParentVol().mGetName() + "/" + s;
}
