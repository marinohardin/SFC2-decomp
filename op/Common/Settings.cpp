#define XSTRING_OUT_OF_LINE_ASSIGN	// MATCH-ONLY: assign of basic_string is called, never emitted here
#define XSTRING_OUT_OF_LINE_COMPARE	// MATCH-ONLY: compare of basic_string is called, never emitted here
#define XSTRING_OUT_OF_LINE_GROW	// MATCH-ONLY: _Grow of basic_string is called, never emitted here
#include <windows.h>
#include <string.h>
#include <algorithm>
#include <functional>
#include "Common/Settings.h"
#include "Common/GenericFile.h"
#include "Common/Exceptions/Validate.h"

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

// FUNCTION: STARFLEETOP 0x006f7570
bool tSettings::CheckSectionName( const std::string& name )
{
	if( fSection->FindItem( name, tGFItem::eGFItemType( 0 ) ) )
	{
		return true;
	}

	return fSection->FindItem( name, tGFItem::eGFItemType( 1 ) ) ? true : false;
}

// FUNCTION: STARFLEETOP 0x006f75d0
void tSettings::GetValue( const std::string& name, std::string* value )
{
	tGFEntry::eGFEntryType type;
	bool result = fSection->GetEntry( name, value, &type );
#line 187 "..\\Common\\Settings.cpp"
	validate( result && type == tGFEntry::eGFEntryType_String );
#line 74 "Settings.cpp"
}
