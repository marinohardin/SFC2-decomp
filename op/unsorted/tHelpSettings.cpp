// Unit:      unsorted/tHelpSettings.cpp
// Functions: 0x00604831 to 0x006048a2, 3 in op/UNITS.tsv
// Evidence:  class (functions of this class outside every evidenced unit; original file unknown)
// Profile:   game-release (harness/units.json)

// The class is in unsorted/tHelpSettings.h; empty lines keep the line numbers.
#include "Tiger/tvectormath.h"
#include "unsorted/tHelpSettings.h"
#include "unsorted/fn_00604930_object.h"
















extern "C" int atexit(void (*func)(void));
void fn_004bd431();

// HYPOTHESIS: the atexit registration of std::ctype<unsigned short>::id (its guard, 0x00c8193c, is
// tested just before), written out: the compiler gives its own copy a stray library line, so it
// cannot be claimed by symbol. The destructor is the empty one at 0x004bd431.
// FUNCTION: STARFLEETOP 0x0060480e
void fn_0060480e()
{
	atexit( fn_004bd431 );
}

// HYPOTHESIS: a global tMatrix at 0x00c3a250; its name is not known.
// FUNCTION: STARFLEETOP 0x0060481f
tMatrix g_00c3a250;

// FUNCTION: STARFLEETOP 0x00604831
tHelpSettings::tHelpSettings()
{
	fn_0060496a();
}

// FUNCTION: STARFLEETOP 0x00604886
// MATCH-ONLY: the scalar deleting destructor is compiler-generated and has no source line, so
// it is written out as a member.
tHelpSettings* tHelpSettings::scalar_deleting_destructor( unsigned char flags )
{
	this->tHelpSettings::~tHelpSettings();
	if( flags & 1 )
		::operator delete( this );
	return this;
}

// FUNCTION: STARFLEETOP 0x006048a2
tHelpSettings::~tHelpSettings()
{
	void** it;
	if( field_04.m_first != field_04.m_last )
	{
		for( it = field_04.m_first; it != field_04.m_last; ++it )
		{
			delete (fn_00604930_object*)*it;
		}
	}
	for( it = field_14.m_first; it != field_14.m_last; ++it )
	{
		delete (fn_00604930_object*)*it;
	}
}
