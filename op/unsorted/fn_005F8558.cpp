// Unit:      unsorted/fn_005F8558.cpp
// Functions: 0x005f8558 to 0x005f8c0b, 3 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)

#include <string>
#include <vector>

#include "Common/Settings.h"
#include "unsorted/fn_005717f7_vector.h"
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

class tObject;
// Claimed in unsorted/fn_00425000.cpp (0x00425ed6).
template<> std::vector< tObject* >::iterator std::vector< tObject* >::erase( iterator _F, iterator _L );

// Reads the chat's settings: its strings and the colors in the map at +0x114.
// HYPOTHESIS: each color's three numbers are put together by the RGB macro.
// MATCH-ONLY: the vector of numbers is declared, and emptied, by the types its folded destructor
// (0x00571a7a) and range erase (0x00425ed6) are claimed with.
// FUNCTION: STARFLEETOP 0x005f8558
void tMetaClientChatCtlrC::fn_005f8558()
{
	tOptex::tGuard guard( &field_16c );

	{
		tSettings* settings = fn_0040c868();
		settings->GetValue( "Chat/General/SystemServicesGroup", &field_dc );

		fn_005717f7_vector values;
		std::vector< long >& color = (std::vector< long >&)values;

		( (std::vector< tObject* >&)values ).clear();
		settings->GetList( "Chat/ChannelColor/Normal", &color, NULL );
		field_114[ 0x3eb ] = RGB( color[0], color[1], color[2] );

		( (std::vector< tObject* >&)values ).clear();
		settings->GetList( "Chat/ChannelColor/Emote", &color, NULL );
		field_114[ 0x3e9 ] = RGB( color[0], color[1], color[2] );

		( (std::vector< tObject* >&)values ).clear();
		settings->GetList( "Chat/ChannelColor/Broadcast", &color, NULL );
		field_114[ 0x3f1 ] = RGB( color[0], color[1], color[2] );

		( (std::vector< tObject* >&)values ).clear();
		settings->GetList( "Chat/ChannelColor/Tell", &color, NULL );
		field_114[ 0x3ea ] = RGB( color[0], color[1], color[2] );

		( (std::vector< tObject* >&)values ).clear();
		settings->GetList( "Chat/ChannelColor/Error", &color, NULL );
		field_114[ 0x3f2 ] = RGB( color[0], color[1], color[2] );

		( (std::vector< tObject* >&)values ).clear();
		settings->GetList( "Chat/ChannelColor/System", &color, NULL );
		field_114[ 0x3f3 ] = RGB( color[0], color[1], color[2] );

		( (std::vector< tObject* >&)values ).clear();
		settings->GetList( "Chat/ChannelColor/ListChannels", &color, NULL );
		field_114[ 0x3ef ] = RGB( color[0], color[1], color[2] );

		settings->GetValue( "Chat/Notices/AFKOn", &field_13c );
		settings->GetValue( "Chat/Notices/AFKOff", &field_14c );
		settings->GetValue( "Chat/Notices/StayAlive", &field_15c );
	}

	guard.Leave();
}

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
