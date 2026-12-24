// Unit:      unsorted/fn_005B56D5.cpp
// Functions: 0x005b56d5 to 0x005b5ae0, 4 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)
#include <string>

#include "Common/GenericFile.h"

// HYPOTHESIS: the class is not named by the exe; it holds a settings section at +0x38, and the
// three functions are taken to be its members.
class fn_005b56d5_owner
{
public:
	tGFSection* fn_005b5a32( std::string name );
	bool fn_005b5a9e( void* target, tGFSection* section, void* context );
	void fn_005b5ae0( void* target, tGFSection* section, void* context );

	char	pad00[0x38];
	tGFSection*	m_38;
};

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
