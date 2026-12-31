#define XSTRING_OUT_OF_LINE_FREEZE	// MATCH-ONLY: _Freeze of basic_string is called, never emitted here
#define XSTRING_OUT_OF_LINE_COMPARE	// MATCH-ONLY: compare of basic_string is called, never emitted here
#define XSTRING_OUT_OF_LINE_GROW	// MATCH-ONLY: _Grow of basic_string is called, never emitted here
#define SETTINGS_READ_PROFILE
#define SETTINGS_GET_SECTION_LIST
#include <ios>
// MATCH-ONLY: the library's stream members that the constructor calls are declared, never emitted here.
template<> void std::basic_ios< char, std::char_traits< char > >::setstate( std::ios_base::iostate _St, bool _Ex );	// 0x006f7ed0
#include "unsorted/fn_005b6086_istream.h"	// MATCH-ONLY: the istream constructor is called, never emitted here
#include <fstream>
template<> std::basic_filebuf< char, std::char_traits< char > >::basic_filebuf( FILE* _F );	// 0x004041d0
template<> std::basic_filebuf< char, std::char_traits< char > >::~basic_filebuf();	// 0x004034a5
template<> std::filebuf* std::filebuf::open( const char* _S, std::ios_base::openmode _M );	// 0x00404230
#include <windows.h>
#include <string.h>
#include <stdlib.h>
#include <algorithm>
#include <functional>
#include "Common/Settings.h"
#include "Common/GenericFile.h"
#include "Common/Exceptions/Validate.h"
#include "unsorted/fn_006f7fa0_sort.h"	// MATCH-ONLY: std::sort's _Sort is called, never emitted here
// Reads the profiles' folder from the settings file and lists the profiles in it.
// FUNCTION: STARFLEETOP 0x006f6820
tSettings::tSettings( std::string name, bool flag )
	: fSection( 0 ), fString08( name )
{
	tGFSection serverSettings;
	std::ifstream serverSettingsFile( name.c_str(), std::ios::in | std::ios::binary );
	if( !serverSettingsFile.good() )
	{
		nException::tValidationFailed failed( "serverSettingsFile.good()", "F:\\Projects\\Taldren\\Projects\\Common\\Settings.cpp", 24 );
		failed.ReportException();
	}

	serverSettings.ReadStream( &serverSettingsFile );
	serverSettings.GetEntry( "ProfilesPath", &fString18, 0 );

	CreateProfileList();

	if( flag )
	{
		SelectProfile( "" );
	}
}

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

// Reads the profile ".", then the named one into the same section.
// FUNCTION: STARFLEETOP 0x006f6c60
void tSettings::SelectProfile( const std::string& name )
{
	if( fSection )
		delete fSection;
	fSection = new tGFSection;

	ReadProfile( "." );
	if( !name.empty() )
	{
		ReadProfile( name );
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

// Copies every "*.gf" file in the profile's folder into the section of fSection that the file's
// "Name" entry names.
// FUNCTION: STARFLEETOP 0x006f6fc0
void tSettings::ReadProfile( const std::string& name )
{
	std::string path = fString18 + "/" + name + "/";
	std::string pattern = path + "*.gf";

	WIN32_FIND_DATA findData;
	HANDLE find = FindFirstFile( pattern.c_str(), &findData );
	if( find != INVALID_HANDLE_VALUE )
	{
		do
		{
			if( findData.dwFileAttributes & ~FILE_ATTRIBUTE_DIRECTORY )
			{
				std::string filename = path + findData.cFileName;
				std::ifstream settingFile( filename.c_str(), std::ios::in | std::ios::binary );
				if( !settingFile.good() )
				{
					nException::tValidationFailed failed( "settingFile.good()", "F:\\Projects\\Taldren\\Projects\\Common\\Settings.cpp", 139 );
					failed.ReportException();
				}

				tGFSection section;
				section.ReadStream( &settingFile );

				std::string sectionName;
				bool result = section.GetEntry( "Name", &sectionName, 0 );
				if( !result )
				{
					nException::tValidationFailed failed( "result", "F:\\Projects\\Taldren\\Projects\\Common\\Settings.cpp", 146 );
					failed.ReportException();
				}

				section.Rename( sectionName );
				tGFSection* profileSection = fSection->AddSection( sectionName );
				profileSection->Copy( section );
			}
		}
		while( FindNextFile( find, &findData ) );

		FindClose( find );
	}
}

// FUNCTION: STARFLEETOP 0x006f7410
void tGFItem::Rename( std::string name )
{
	field_0004 = name;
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
#line 173 "Settings.cpp"
}

// FUNCTION: STARFLEETOP 0x006f7640
void tSettings::GetValue( const std::string& name, long* value )
{
	std::string string;
	tGFEntry::eGFEntryType type;
	bool result = fSection->GetEntry( name, &string, &type );
#line 197 "..\\Common\\Settings.cpp"
	validate( result && type == tGFEntry::eGFEntryType_Int );
#line 184 "Settings.cpp"
	*value = atoi( string.c_str() );
}

// FUNCTION: STARFLEETOP 0x006f7730
void tSettings::GetValue( const std::string& name, float* value )
{
	std::string string;
	tGFEntry::eGFEntryType type;
	bool result = fSection->GetEntry( name, &string, &type );
#line 209 "..\\Common\\Settings.cpp"
	validate( result && type == tGFEntry::eGFEntryType_Float );
#line 196 "Settings.cpp"
	*value = atof( string.c_str() );
}

// The values of the section's entries, and their names when a list for them is given.
// FUNCTION: STARFLEETOP 0x006f7830
void tSettings::GetList( const std::string& name, std::vector<std::string>* list, std::vector<std::string>* names )
{
	tGFSection* section = fSection->FindSection( name );
#line 219 "..\\Common\\Settings.cpp"
	validate( section );
#line 207 "Settings.cpp"

	tGFEntry* entry = section->GetFirstEntry();
	while( entry )
	{
#line 225 "..\\Common\\Settings.cpp"
		validate( entry->GetEntryType() == tGFEntry::eGFEntryType_String );
#line 214 "Settings.cpp"

		std::string value;
		entry->GetEntryValue( &value, NULL );
		list->insert( list->end(), value );

		if( names )
		{
			names->push_back( entry->GetName() );
		}

		entry = entry->GetNextEntry();
	}
}

// MATCH-ONLY: the game keeps one insert for every vector of four-byte values, claimed at 0x00427883
// under this element type (unsorted/fn_00427382.cpp); it is called, never emitted here.
struct fn_00427883_entry;
template<> void std::vector< fn_00427883_entry* >::insert( iterator _P, size_type _M, fn_00427883_entry* const& _X );

// FUNCTION: STARFLEETOP 0x006f7a00
void tSettings::GetList( const std::string& name, std::vector< long >* values, std::vector< std::string >* strings )
{
	tGFSection* section = fSection->FindSection( name );
#line 245 "..\\Common\\Settings.cpp"
	validate( section );
#line 240 "Settings.cpp"

	tGFEntry* entry = section->GetFirstEntry();
	while( entry )
	{
#line 251 "..\\Common\\Settings.cpp"
		validate( entry->GetEntryType() == tGFEntry::eGFEntryType_Int );
#line 247 "Settings.cpp"

		std::string value;
		entry->GetEntryValue( &value, NULL );
		( (std::vector< fn_00427883_entry* >*)values )->push_back( (fn_00427883_entry*)atoi( value.c_str() ) );

		if( strings )
		{
			strings->push_back( entry->GetName() );
		}

		entry = entry->GetNextEntry();
	}
}

// MATCH-ONLY: the insert for four-byte values that the list of floats calls, claimed at 0x0043463f
// under this element type (unsorted/tNetControl_00434289.cpp); it is called, never emitted here.
class fn_00534461_entry;
template<> void std::vector< fn_00534461_entry* >::insert( iterator _P, size_type _M, fn_00534461_entry* const& _X );

// FUNCTION: STARFLEETOP 0x006f7be0
void tSettings::GetList( const std::string& name, std::vector< float >* values, std::vector< std::string >* strings )
{
	tGFSection* section = fSection->FindSection( name );
#line 271 "..\\Common\\Settings.cpp"
	validate( section );
#line 273 "Settings.cpp"

	tGFEntry* entry = section->GetFirstEntry();
	while( entry )
	{
#line 277 "..\\Common\\Settings.cpp"
		validate( entry->GetEntryType() == tGFEntry::eGFEntryType_Float );
#line 280 "Settings.cpp"

		std::string value;
		entry->GetEntryValue( &value, NULL );
		float number = atof( value.c_str() );
		( (std::vector< fn_00534461_entry* >*)values )->push_back( *(fn_00534461_entry**)&number );

		if( strings )
		{
			strings->push_back( entry->GetName() );
		}

		entry = entry->GetNextEntry();
	}
}

// The names of the sections directly below the named one.
// FUNCTION: STARFLEETOP 0x006f7dc0
void tSettings::GetSectionList( const std::string& name, std::vector<std::string>* list )
{
	tGFSection* section = fSection->FindSection( name );
#line 360 "..\\Common\\Settings.cpp"
	validate( section );
#line 303 "Settings.cpp"

	tGFSection* subSection = section->GetFirstSection();
	while( subSection )
	{
		list->push_back( subSection->GetName() );
		subSection = subSection->GetNextSection();
	}
}
