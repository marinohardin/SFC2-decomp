// Unit:      Common/Extractor.cpp
// Functions: 0x0070e6f0 to 0x0070edf0, 4 in op/UNITS.tsv
// Evidence:  sdk-member (an SDK library object compiled from this file has these functions)
// Profile:   sdk-release (harness/units.json)

// MATCH-ONLY: VC6 writes out the epilogue at each return in the first function of the file and shares
// one in the later ones, as the original's 0x0070e6f0 does. The stream initializer that this header
// defines is compiled before it; in the original the class's constructor and destructor (0x0070e6b0
// to 0x0070e6e0, in unsorted/tExtractor.cpp) come first.
#define XSTRING_OUT_OF_LINE_FIND_FIRST_OF	// MATCH-ONLY: find_first_of of basic_string is called, never emitted here
#define XSTRING_OUT_OF_LINE_FIND_LAST_OF	// MATCH-ONLY: find_last_of of basic_string is called, never emitted here
#define XSTRING_OUT_OF_LINE_GROW	// MATCH-ONLY: _Grow of basic_string is called, never emitted here
#define XSTRING_OUT_OF_LINE_ASSIGN	// MATCH-ONLY: assign( string, pos, n ) of basic_string is called, never emitted here
#define XSTRING_OUT_OF_LINE_FREEZE	// MATCH-ONLY: _Freeze of basic_string is called, never emitted here
#include <iostream>
#include "unsorted/tExtractor.h"
#include <windows.h>
// FUNCTION: STARFLEETOP 0x0070e6f0
std::string tExtractor::GetRawPathFromPathAndFilename( const std::string& pathAndFilename ) const
{
	std::string path( pathAndFilename );
	std::string::size_type slash = path.find_last_of( std::string( "\\" ) );
	if ( slash == std::string::npos )
	{
		slash = path.find_last_of( std::string( "/" ) );
		if ( slash == std::string::npos )
			return "C:\\";
	}
	return path.substr( 0, slash );
}
// FUNCTION: STARFLEETOP 0x0070e930
std::string tExtractor::GetFilenameFromFullPath( const std::string& fullPath ) const
{
	std::string path( fullPath );
	std::string::size_type slash = path.find_last_of( std::string( "\\" ) );
	if ( slash == std::string::npos )
	{
		slash = path.find_last_of( std::string( "/" ) );
		if ( slash == std::string::npos )
			return fullPath;
	}
	return path.substr( slash + 1, path.size() );
}
// FUNCTION: STARFLEETOP 0x0070eb40
std::string tExtractor::GetFullyQualifiedExecutablePath() const
{
	std::string path( GetCommandLineA() );

	int end;
	if ( path[0] == '"' )
	{
		path.erase( 0, 1 );
		end = path.find_first_of( "\"" );
		if ( end )
			path.erase( end );
	}
	else
	{
		end = path.find_first_of( " " );
		if ( end )
			path.erase( end );
	}
	return path;
}

extern "C" int atexit( void ( __cdecl * )() );
void fn_004bd431();

// HYPOTHESIS: registers the empty destructor at 0x004bd431 for a global not identified.
// FUNCTION: STARFLEETOP 0x0070edf0
void fn_0070edf0()
{
	atexit( fn_004bd431 );
}
