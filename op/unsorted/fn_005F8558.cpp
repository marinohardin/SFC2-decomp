// Unit:      unsorted/fn_005F8558.cpp
// Functions: 0x005f8558 to 0x005f8c0b, 3 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)

#include <string>
#include <vector>

#include "Common/Settings.h"
#include "unsorted/fn_005faf63_map.h"
#include "unsorted/tMetaClientChatCtlrC.h"

// Inline in the SDK; Optex.h declares it only.
inline tOptex::tGuard::~tGuard()
{
	if( fNeedToLeave )
	{
		fOptex->Leave();
	}
}

// The copy unsorted/fn_00402000.cpp defines (0x00402d42).
template<> std::vector<std::string>::~vector();

tSettings *fn_0040c868();
std::string fn_005d11f8( const std::string& text );

// Numbers the names of the races' chat channels in the map at +0x100.
// MATCH-ONLY: the cast names the map's operator[] by the class it is claimed on.
// FUNCTION: STARFLEETOP 0x005f8b14
void tMetaClientChatCtlrC::fn_005f8b14()
{
	tOptex::tGuard guard( &field_16c );

	{
		tSettings* settings = fn_0040c868();
		std::vector<std::string> names;
		settings->GetList( "Chat/Race/Channels", &names, NULL );

		int index = 0;
		for( std::vector<std::string>::iterator name = names.begin(); name != names.end(); ++name, ++index )
		{
			( (fn_005faf63_map*)&field_100 )->fn_005faf63( fn_005d11f8( *name ) ) = index;
		}
	}

	guard.Leave();
}
