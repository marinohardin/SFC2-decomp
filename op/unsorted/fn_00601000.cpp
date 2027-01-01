#include "unsorted/fn_00402fe2_sstream.h"
#include <string>
#include "unsorted/tMedalsPanelCreator.h"

extern "C" int atexit( void ( *func )( void ) );

void fn_004bd431();

// The string inserter (unsorted/fn_00404000.cpp).
std::ostream& __cdecl fn_00404e8a( std::ostream& os, const std::string& str );
// Claimed in unsorted/fn_0042D000.cpp (0x0042d292).
template<> std::basic_string<char, std::char_traits<char>, std::allocator<char> > std::basic_stringstream<char, std::char_traits<char>, std::allocator<char> >::str() const;

// The prefixes of the medals' control names, defined in unsorted/fn_00600BE5.cpp.
#include "unsorted/g_00c39f18_Owner.h"
#include "unsorted/g_00c39f08_Owner.h"
#include "unsorted/g_00c39ef8_Owner.h"

// The control name of a medal: 1 to 5 are the rank medals, 6 to 9 the mission medals, the rest the
// special ones; each group counts from 0.
// FUNCTION: STARFLEETOP 0x00601054
std::string __stdcall fn_00601054( int index )
{
	std::stringstream name;
	if( index >= 1 && index <= 5 )
		fn_00404e8a( name, g_00c39f18_Owner::g_00c39f18 ) << index - 1;
	else if( index >= 6 && index <= 9 )
		fn_00404e8a( name, g_00c39f08_Owner::g_00c39f08 ) << index - 6;
	else
		fn_00404e8a( name, g_00c39ef8_Owner::g_00c39ef8 ) << index - 10;
	return name.str();
}

// HYPOTHESIS: arranges at exit the cleanup at 0x004bd431 (Ghidra labels it tApp3dBase::vfunction5, unconfirmed).
// FUNCTION: STARFLEETOP 0x00601141
void fn_00601141()
{
	atexit( fn_004bd431 );
}

// HYPOTHESIS: arranges at exit the same cleanup at 0x004bd431 as the function above.
// FUNCTION: STARFLEETOP 0x0060114d
void fn_0060114d()
{
	atexit( fn_004bd431 );
}

// HYPOTHESIS: arranges the same cleanup at 0x004bd431 as the two functions above.
// FUNCTION: STARFLEETOP 0x00601159
void fn_00601159()
{
	atexit( fn_004bd431 );
}

// FUNCTION: STARFLEETOP 0x00601165
tMedalsPanelCreator::tMedalsPanelCreator()
	: tMetaClientCreator( "MedalsPanel" )
{
}

// FUNCTION: STARFLEETOP 0x006011d2
// FUNCTION: STARFLEETOP 0x006011ee
tMedalsPanelCreator::~tMedalsPanelCreator()
{
	// MATCH-ONLY: empty body; the original's 11 bytes only restore the vtable and run the base destructor, and both addresses are exact.
}
