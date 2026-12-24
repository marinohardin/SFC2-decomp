// Unit:      unsorted/tClientSettings.cpp
// Functions: 0x0060730b to 0x00607359, 3 in op/UNITS.tsv
// Evidence:  class (functions of this class outside every evidenced unit; original file unknown)
// Profile:   game-release (harness/units.json)

#include <string>
#include "Common/Settings.h"

// HYPOTHESIS: a reduced declaration: the destructor and the deleting destructor only.
class tClientSettings : public tSettings
{
public:
	tClientSettings();
	virtual ~tClientSettings();
	tClientSettings* scalar_deleting_destructor( unsigned char flags );
};

// FUNCTION: STARFLEETOP 0x0060730b
tClientSettings::tClientSettings()
	: tSettings( std::string( "ClientSettings.gf" ) )
{
}

// MATCH-ONLY: the scalar deleting destructor is compiler-generated and has no source line, so
// it is written out as a member.
// FUNCTION: STARFLEETOP 0x0060733d
tClientSettings* tClientSettings::scalar_deleting_destructor( unsigned char flags )
{
	this->tClientSettings::~tClientSettings();
	if( flags & 1 )
		::operator delete( this );
	return this;
}
