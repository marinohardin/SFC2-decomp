#define XSTRING_OUT_OF_LINE_ASSIGN	// MATCH-ONLY: assign of basic_string is called, never emitted here
#define XSTRING_OUT_OF_LINE_COMPARE	// MATCH-ONLY: compare of basic_string is called, never emitted here
#define XSTRING_OUT_OF_LINE_GROW	// MATCH-ONLY: _Grow of basic_string is called, never emitted here
#include <windows.h>
#include <string.h>
#include <algorithm>
#include <functional>
#include "Common/Settings.h"
#include "Common/GenericFile.h"

// The two inlined basic_string::_Tidy calls lack the toolchain's _FROZEN test (the library
// difference noted at 0x00708820); the rest of 0x006f6b80 lines up.
// FUNCTION: STARFLEETOP 0x006f6b80
// FUNCTION: STARFLEETOP 0x006f6b60
tSettings::~tSettings()
{
	if( fSection )
	{
		delete fSection;
		fSection = 0;
	}
}

// The folders under fString18, in descending order.
// FUNCTION: STARFLEETOP 0x006f6d90
void tSettings::CreateProfileList()
{
	std::string pattern = fString18 + "\\*.*";

	WIN32_FIND_DATA findData;
	HANDLE find = FindFirstFile( pattern.c_str(), &findData );
	if( find != INVALID_HANDLE_VALUE )
	{
		do
		{
			if( ( findData.dwFileAttributes & FILE_ATTRIBUTE_DIRECTORY ) &&
				strcmp( findData.cFileName, "." ) != 0 &&
				strcmp( findData.cFileName, ".." ) != 0 )
			{
				fProfiles.push_back( findData.cFileName );
			}
		}
		while( FindNextFile( find, &findData ) );

		FindClose( find );

		std::sort( fProfiles.begin(), fProfiles.end(), std::greater< std::string >() );
	}
}
