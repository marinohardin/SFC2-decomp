// Unit:      unsorted/fn_005B56D5.cpp
// Functions: 0x005b56d5 to 0x005b5ae0, 4 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)
#include <stdio.h>
#include <string>

#include "Common/GenericFile.h"

// The names of the two data types a file can hold; the second is "binary".
extern const char* g_0086fe9c;
extern const char* g_0086fea0;

// HYPOTHESIS: the class is not named by the exe; it holds a section at +0x2c and a settings section
// at +0x38, and the four functions are taken to be its members.
class fn_005b56d5_owner
{
public:
	bool fn_005b56d5( int type );
	tGFSection* fn_005b5a32( std::string name );
	bool fn_005b5a9e( void* target, tGFSection* section, void* context );
	void fn_005b5ae0( void* target, tGFSection* section, void* context );

	char	pad00[0x2c];
	tGFSection*	m_2c;
	char	pad30[0x8];
	tGFSection*	m_38;
};

// FUNCTION: STARFLEETOP 0x005b56d5
bool fn_005b56d5_owner::fn_005b56d5( int type )
{
	char text[32];

	if( m_2c ) {
		switch( type ) {
		case 0:
			m_2c->AddEntry( "Data/type", g_0086fe9c, tGFEntry::eGFEntryType( 2 ) );
			m_2c->vfunction20( "Warning" );
			m_2c->vfunction21( "Data/Sizes" );
			m_2c->vfunction21( "Data/Offsets" );
			break;

		case 1:
			m_2c->AddEntry( "Data/type", g_0086fea0, tGFEntry::eGFEntryType( 2 ) );
			m_2c->AddEntry( "Warning", "Do not manually edit this file.", tGFEntry::eGFEntryType( 2 ) );
			m_2c->AddEntry( "Data/Offsets/Data", "0", tGFEntry::eGFEntryType( 0 ) );
			m_2c->AddEntry( "Data/Offsets/Text", "0", tGFEntry::eGFEntryType( 0 ) );
			sprintf( text, "%d", sizeof( char* ) );
			m_2c->AddEntry( "Data/Sizes/string", text, tGFEntry::eGFEntryType( 0 ) );
			sprintf( text, "%d", sizeof( int ) );
			m_2c->AddEntry( "Data/Sizes/int", text, tGFEntry::eGFEntryType( 0 ) );
			sprintf( text, "%d", sizeof( float ) );
			m_2c->AddEntry( "Data/Sizes/float", text, tGFEntry::eGFEntryType( 0 ) );
			sprintf( text, "%d", sizeof( int ) );
			m_2c->AddEntry( "Data/Sizes/index", text, tGFEntry::eGFEntryType( 0 ) );
			break;
		}
		return true;
	}
	return false;
}

// FUNCTION: STARFLEETOP 0x005b5a32
tGFSection* fn_005b56d5_owner::fn_005b5a32( std::string name )
{
	return m_38 ? m_38->FindSection( name ) : 0;
}

// FUNCTION: STARFLEETOP 0x005b5a9e
bool fn_005b56d5_owner::fn_005b5a9e( void* target, tGFSection* section, void* context )
{
	if( section && context ) {
		for( tGFSection* child = section->GetFirstSection(); child; child = child->GetNextSection() )
			fn_005b5ae0( target, child, context );
		return true;
	}
	return false;
}
