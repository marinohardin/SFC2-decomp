//	unsorted/fn_005b56d5_owner.h
//
//	The functions of this class are in unsorted/fn_005B56D5.cpp.

#if !defined( fn_005b56d5_owner_h )
#define fn_005b56d5_owner_h

#include <string>
#include "Common/GenericFile.h"

// HYPOTHESIS: the class is not named by the exe; it holds a section at +0x2c and a settings section
// at +0x38, and the four functions are taken to be its members.
class fn_005b56d5_owner
{
public:
	bool fn_005b56d5( int type );
	tGFSection* fn_005b5a32( std::string name );
	bool fn_005b5a9e( void* target, tGFSection* section, void* context );
	bool fn_005b5ae0( void* target, tGFSection* section, void* context );	// true (0x005b600a) or false (0x005b6010)

	char	pad00[0x2c];
	tGFSection*	m_2c;
	char	pad30[0x8];
	tGFSection*	m_38;
};

#endif
