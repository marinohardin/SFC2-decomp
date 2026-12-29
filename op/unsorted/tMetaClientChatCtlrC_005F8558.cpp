// Unit:      unsorted/tMetaClientChatCtlrC_005F8558.cpp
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
#include "unsorted/fn_005fb1c2_map.h"
// The copies unsorted/fn_005FB000.cpp defines (0x005fb124, 0x005fb06b).
template<> std::vector<std::string>::iterator std::vector<std::string>::insert( iterator _P, const std::string& _X );
template<> std::vector<std::string>& std::map<int, std::vector<std::string> >::operator[]( const int& _Kv );
#include "unsorted/fn_005fb3df_tree.h"	// what the insert the map emits here calls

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

// HYPOTHESIS: the map at +0x128 holds a vector of strings under each number, as 0x005f9b09 has it.
typedef std::map< int, std::vector< std::string > > fn_005f8c0b_map;

// HYPOTHESIS: a macro or a block for each string, which is made before its number is stored for
// operator[] and dies before the next one.
#define fn_005f8c0b_add( commands, command, literal ) \
	{ \
		std::string text( literal ); \
		( commands )[command].push_back( text ); \
	}

// Fills the map at +0x128 with the strings of each command; those under 0x3e8 open a command.
// FUNCTION: STARFLEETOP 0x005f8c0b
void tMetaClientChatCtlrC::fn_005f8c0b()
{
	tOptex::tGuard guard( &field_16c );

	fn_005f8c0b_add( *(fn_005f8c0b_map*)&field_128, 0x3e8, "/" );
	fn_005f8c0b_add( *(fn_005f8c0b_map*)&field_128, 0x3e8, ":" );
	fn_005f8c0b_add( *(fn_005f8c0b_map*)&field_128, 0x3e9, "/emote" );
	fn_005f8c0b_add( *(fn_005f8c0b_map*)&field_128, 0x3e9, ":" );
	fn_005f8c0b_add( *(fn_005f8c0b_map*)&field_128, 0x3ec, "/join" );
	fn_005f8c0b_add( *(fn_005f8c0b_map*)&field_128, 0x3ef, "/list" );
	fn_005f8c0b_add( *(fn_005f8c0b_map*)&field_128, 0x3ef, "/channels" );
	fn_005f8c0b_add( *(fn_005f8c0b_map*)&field_128, 0x3ee, "/afk" );
	fn_005f8c0b_add( *(fn_005f8c0b_map*)&field_128, 0x3ee, "/away" );
	fn_005f8c0b_add( *(fn_005f8c0b_map*)&field_128, 0x3ea, "/tell" );
	fn_005f8c0b_add( *(fn_005f8c0b_map*)&field_128, 0x3ea, "/whisper" );
	fn_005f8c0b_add( *(fn_005f8c0b_map*)&field_128, 0x3f0, "/help" );
	fn_005f8c0b_add( *(fn_005f8c0b_map*)&field_128, 0x3f0, "/?" );
}
