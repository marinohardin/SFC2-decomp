//	Settings.h: tSettings, the profile settings read from a file.
//	Only the members matched code calls are declared; their signatures are the SDK library's
//	symbols (the two numeric GetList overloads at 0x006f7a00 and 0x006f7be0).

#if !defined( Settings_h )
#define Settings_h

#pragma once

#include <string>
#include <vector>

class tGFSection;

class tSettings
{
public:
	tSettings( std::string name, bool flag = true );
	virtual ~tSettings();
	void SelectProfile( const std::string& name );	// 0x006f6c60
	bool CheckSectionName( const std::string& name );
	void GetValue( const std::string& name, long* value );
	void GetList( const std::string& name, std::vector<std::string>* list, std::vector<std::string>* defaultList );
	void GetList( const std::string& name, std::vector< long >* values, std::vector< std::string >* strings );
	void GetList( const std::string& name, std::vector< float >* values, std::vector< std::string >* strings );
	void GetValue( const std::string& name, std::string* value );
	void GetValue( const std::string& name, float* value );
#if defined( SETTINGS_GET_SECTION_LIST )
	// MATCH-ONLY: behind a switch, so that the units that do not call it compile as before.
	void GetSectionList( const std::string& name, std::vector<std::string>* list );	// 0x006f7dc0
#endif

protected:
	void CreateProfileList();	// 0x006f6d90
#if defined( SETTINGS_READ_PROFILE )
	// MATCH-ONLY: behind a switch, so that the units that do not call it compile as before.
	void ReadProfile( const std::string& name );	// 0x006f6fc0
#endif

private:
	// HYPOTHESIS: member names; the types and offsets are the constructor's and destructor's.
	tGFSection* fSection;	// +0x04, new tGFSection in SelectProfile (0x006f6c60)
	std::string fString08;	// +0x08
	std::string fString18;	// +0x18
	std::vector<std::string> fProfiles;	// +0x28
};

#endif
