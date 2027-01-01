// Unit:      unsorted/fn_005F9000.cpp
// Functions: 0x005f908d to 0x005f9f9b, 22 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)

#define XSTRING_OUT_OF_LINE_COPY_BUFFER	// MATCH-ONLY: _Copy of basic_string is called, never emitted here
#include <map>
#include "unsorted/fn_00402fe2_sstream.h"
#include <string.h>
#include <utility>
#include "Common/Crypto/CRC32.h"
#include "Common/MemberCallback.h"
#include "Common/Thread/Optex.h"
#include "Common/Thread/SingleAccessWrapper.h"
#include "Common/Timer/Timer.h"
#include "unsorted/fn_005fa6cb_owner.h"
#include "unsorted/nChat__tServerInfo.h"
#include "unsorted/c_00546027.h"
#include "unsorted/fn_00403d05_String.h"
#include "unsorted/fn_0042a480_object.h"
#include "unsorted/fn_0042cfaf_string.h"
#include "unsorted/fn_0046180d_Vector.h"
#include "unsorted/fn_004d2b75_map.h"
#include "unsorted/fn_00556ae8_tree.h"
#include "unsorted/fn_0052aad3_Iterator.h"
#include "unsorted/fn_0055fe12_value.h"
#include "unsorted/fn_005c8eb0_owner.h"
#include "unsorted/fn_005c95e7_str.h"
#include "unsorted/fn_005f745f_object.h"
#include "unsorted/tAccessPointer_0060422e.h"
#include "unsorted/tMetaClientChatCtlrC.h"
#include "unsorted/tObject_0092deb4.h"
#include "unsorted/fn_0053aa7a_find.h"
class fn_005fa766_owner;
class fn_005fa8b1_owner;
class fn_005fad13_owner;
class tCurrentTime;

// The chat library's callbacks, defined in unsorted/fn_005FA000.cpp.
void fn_005fae90(int a1, int a2, int a3, int a4, fn_005fa766_owner * a5);
void fn_005faea9(int a1, int a2, fn_005fa8b1_owner * a3);
void fn_005faf4d(int a1, int a2, int a3, fn_005fad13_owner * a4);
// HYPOTHESIS: the parameters follow those of 0x005ca48e, which the chat server's controller
// passes in its place.
void fn_005faebb( int chat, int a2, const char* nick, void* param );
long __fastcall fn_005c7fb7( tCurrentTime* param_1 );

// HYPOTHESIS: the callbacks handed to 0x006c2710, as fn_005CA000.cpp has them, with the object they
// are handed in the last word. Only the one that is set here has known parameters.
struct fn_005f97fd_callbacks
{
	void	(*m_00)();
	void	(*m_04)();
	void	(*m_08)( int, int, int, int, fn_005fa766_owner* );
	void	(*m_0c)();
	void*	m_10;
};

// HYPOTHESIS: C library calls that connect to the chat server and enter a channel; the parameter
// types are inferred from the pushes.
extern "C" long fn_006c2710( const char* server, long port, const char* a3, const char* a4,
	const char* a5, fn_005f97fd_callbacks* callbacks,
	void (*a7)( int, int, const char*, void* ), void (*a8)( int, int, fn_005fa8b1_owner* ),
	void* param, int a10 );
extern "C" void fn_006c2890( void* connection, const char* channel, int a3,
	fn_005f8066_callbacks* callbacks, void (*callback)( int, int, int, fn_005fad13_owner* ),
	void* param, int a7 );
extern "C" void fn_006c2910( void* connection, const char* channel, const char* message );
fn_005f745f_object* fn_005f72ab();

// The folded operator* (0x00604259), claimed in tMetaClientPlayerListPanel__tRemoveItem.cpp.
template<> int& tAccessPointer< int, int >::operator*();

// MATCH-ONLY: the cast names the folded Done (0x005f4352) by its one symbol, as
// Source/MetaClient/MetaClientCreator.cpp does.
template<> inline tAccessPointer< fn_0042a480_object, tSingleAccessWrapper< fn_0042a480_object > >::~tAccessPointer()
{
	reinterpret_cast<tAccessPointer_0060422e*>( this )->Done();
}

// The exe's operator+( const char *, const string & ) is the plain function fn_0057A000.cpp
// defines at 0x0057aa2e; declared here so this unit calls it instead of the library's template.
namespace std {
string operator+( const char* _L, const string& _R );
}

// MATCH-ONLY: the append overload the string operators use, written as the unit that claims it
// (0x00406003) writes it, so that the copy this unit compiles equals the original's rather than
// the header's.
template<> inline std::string& std::string::append( const std::string& _X, size_type _P, size_type _M )
{
	if (_X.size() < _P)
		_Xran();
	size_type _N = _X.size() - _P;
	if (_N < _M)
		_M = _N;
	if (npos - _Len <= _M)
		_Xlen();
	if (0 < _M && _Grow(_N = _Len + _M))
	{
		std::char_traits<char>::copy(_Ptr + _Len, &_X.c_str()[_P], _M);
		_Eos(_N);
	}
	return (*this);
}

inline tOptex::tGuard::~tGuard()
{
	if( fNeedToLeave )
	{
		fOptex->Leave();
	}
}

// MATCH-ONLY: the SDK's inline tOptex destructor with its body in view (the game's copy is 0x004296c8,
// claimed in tClientCharacter.cpp); with throw() no unwind state is set before the call.
inline tOptex::~tOptex() throw()
{
	if( fUse != tThreadState::kIgnoreThreadObject )
	{
		if( fUseCriticalSections && fpSharedInfo != NULL )
		{
			::DeleteCriticalSection( &fpSharedInfo->fCriticalSection );
		}
		if( fEvent != NULL )
		{
			::CloseHandle( fEvent );
		}
		if( fFileMapping == NULL )
		{
			delete fpSharedInfo;
		}
		else
		{
			::UnmapViewOfFile( fpSharedInfo );
			::CloseHandle( fFileMapping );
		}
	}
}

// MATCH-ONLY: inline in the SDK; Optex.h declares it only. Its out-of-line copy (0x004297fa) is
// claimed in unsorted/tClientCharacter.cpp. The original sets no unwind state before the guard's
// release below, so the compiler knew Leave cannot throw; here that takes the throw().
inline void tOptex::Leave() throw()
{
	if( fUse != tThreadState::kIgnoreThreadObject )
	{
		if( fUseCriticalSections )
		{
			::LeaveCriticalSection( &fpSharedInfo->fCriticalSection );
		}
		else if( --fpSharedInfo->fRecurseCount > 0 )
		{
			::InterlockedDecrement( &fpSharedInfo->fLockCount );
		}
		else
		{
			fpSharedInfo->fThreadId = 0;
			if( ::InterlockedDecrement( &fpSharedInfo->fLockCount ) > 0 )
			{
				::SetEvent( fEvent );
			}
		}
	}
}

// MATCH-ONLY: the value's destructor is inline where it is used, as in fn_005F745F.cpp.
inline fn_0055fe12_value::~fn_0055fe12_value()
{
}

// HYPOTHESIS: the callee takes two strings and returns one.
std::string __cdecl fn_005c8caf( const std::string & a1, const std::string & a2 );

// The SDK's template bodies, which Common/Callback.h and Common/MemberCallback.h leave to the
// units that instantiate them.
template< typename tnResult >
inline tCallback<tnResult>::~tCallback()
{}

template< typename tnMemberClass, typename tnResult >
inline tMemberCallback<tnMemberClass,tnResult>::~tMemberCallback()
{}

// Defined in unsorted/fn_005FB000.cpp.
template< typename tParam, typename tClass >
tMemberCallback< tClass, tParam > CreateCallback( tClass* object, void (tClass::*func)( tParam result ) );
void FUN_005fb9d1( const std::pair<const tChatChannel*, const tChatChannel*>& channels, const tMemberCallback< tMetaClientChatCtlrC, const tChatChannel& >& callback );
void FUN_005fba36( const std::pair<const std::string*, const std::string*>& strings, const tMemberCallback< tMetaClientChatCtlrC, const std::string& >& callback );
const std::string* FUN_005fba75( const std::pair<const std::string*, const std::string*>& strings, const std::string& value );
template<> std::vector<std::string>& std::map<int, std::vector<std::string> >::operator[]( const int& _Kv );
#include "unsorted/fn_005fb3df_tree.h"	// what the insert the map emits here calls

std::string fn_0042d100( const std::string& a1 );
std::string fn_005d11f8( const std::string& text );

// The string inserter (unsorted/fn_00404000.cpp) and str() (unsorted/fn_0042D000.cpp).
std::ostream& __cdecl fn_00404e8a( std::ostream& os, const std::string& str );
template<> std::string std::stringstream::str() const;

// FUNCTION: STARFLEETOP 0x005f908d
std::string fn_005fa6cb_owner::fn_005f908d( const std::string & a1 )
{
	return a1 + *(std::string*)( pad00 + 0x78 );
}

// FUNCTION: STARFLEETOP 0x005f90ae
std::string fn_005fa6cb_owner::fn_005f90ae( const std::string & a1 )
{
	const std::string& separator = *(std::string*)( pad00 + 0x78 );
	return a1.substr( 0, ( (const fn_00403d05_String&)a1 ).fn_00403d05( separator.c_str(), 0, separator.size() ) );
}

// HYPOTHESIS: a CRC of a name, as 0x005ca1ab's. A member that does not use this: 0x005fa5a8 loads
// its own this into ecx for the call.
// FUNCTION: STARFLEETOP 0x005f90e9
unsigned long tMetaClientChatCtlrC::fn_005f90e9( const std::string& name )
{
	char* buffer = new char[name.size()];
	strncpy( buffer, name.c_str(), name.size() );
	tCRC32 crc;
	unsigned long result = crc.UpdateCRC( tCRC32::kDefaultSeed, buffer, name.size() );
	delete[] buffer;
	return result;
}

// Whether the client may enter the channel named: it must be one of the channels, and its first
// word either no known name or the one of the client's own empire.
// HYPOTHESIS: the owner is tMetaClientChatCtlrC, whose channels are at +0x58, the string at +0x68
// and the map from a lower-case name to a number at +0x100.
// MATCH-ONLY: the casts name the folded and placeholder members by the classes they are claimed on.
// The goto puts the first return's cleanup where the original has it. Two plain returns, an else
// if, a flag and a loop all put that cleanup after the second test instead.
// HYPOTHESIS: not exact. The instructions are the original's, but its epilogue is after the last
// return; here it follows the first one.
// FUNCTION: STARFLEETOP 0x005f916d
bool fn_005fa6cb_owner::fn_005f916d(const std::string & a1)
{
	tOptex::tGuard guard( &m_16c );

	{
		typedef std::map< std::string, int > tMap;

		fn_0042cfaf_string text( (const fn_0042cfaf_string&)fn_0042d100( *(std::string*)( pad00 + 0x68 ) ) );
		std::string name = ( (fn_005c95e7_str&)text ).fn_0042d171( a1 );
		fn_004d2b75_map::fn_iterator it = ( (fn_004d2b75_map*)( pad00 + 0x100 ) )->fn_005d0e94( fn_005d11f8( name ) );

		std::vector< tChatChannel >& channels = *(std::vector< tChatChannel >*)( pad00 + 0x58 );
		std::vector< tChatChannel >::iterator channel = channels.begin();
		for( ; channel != channels.end(); ++channel )
		{
			if( fn_005d11f8( *(const std::string*)( (c_00427db2*)channel )->fn_0055e60f() ) == fn_005d11f8( "#" + a1 ) )
			{
				break;
			}
		}
		bool result;
		if( channel == channels.end() )
		{
			result = false;
		}
		else
		{
			result = (tMap::iterator&)it == ( (tMap*)( pad00 + 0x100 ) )->end()
				|| ( (fn_0042a480_object&)*(tAccessPointer< int, int >&)gObject_0092deb4->fn_004d16b2() ).FUN_0042aa2b() == ( *(tMap::iterator&)it ).second;
			if( !result )
			{
				goto refused;
			}
		}
		return result;
	}

refused:
	guard.Leave();
	return false;
}

// FUNCTION: STARFLEETOP 0x005f935d
long fn_005fa6cb_owner::fn_005f935d( long a1 )
{
	tOptex::tGuard guard( &m_16c );

	std::map<long, float>::iterator it = ( (std::map<long, float>*)( pad00 + 0x114 ) )->find( a1 );
	return it == ( (std::map<long, float>*)( pad00 + 0x114 ) )->end() ? 0 : *(long*)&( *it ).second;
}

// HYPOTHESIS: the owner's +0x68 is a string and the optex at +0x16c guards the call, as in
// 0x005c97f4.
// FUNCTION: STARFLEETOP 0x005f93c4
std::string fn_005fa6cb_owner::fn_005f93c4( const std::string & a1 )
{
	tOptex::tGuard guard( &m_16c );
	return std::string( fn_005c8caf( "#" + a1 + *(std::string*)( pad00 + 0x68 ), std::string( " " ) ) );
}

// HYPOTHESIS: the owner is the class of 0x005f93c4, which takes the optex at the same +0x16c.
// FUNCTION: STARFLEETOP 0x005f94ca
void fn_005fa6cb_owner::fn_005f94ca( const nChat::tServerInfo & a1 )
{
	tOptex::tGuard guard( &m_16c );

	*(nChat::tServerInfo*)( pad00 + 8 ) = a1;

	guard.Leave();
}

// HYPOTHESIS: the owner is the class of 0x005f94ca, which takes the optex at the same +0x16c.
// FUNCTION: STARFLEETOP 0x005f9514
void fn_005fa6cb_owner::fn_005f9514( const std::string & a1 )
{
	tOptex::tGuard guard( &m_16c );

	*(std::string*)( pad00 + 0xbc ) = a1;

	guard.Leave();
}

// FUNCTION: STARFLEETOP 0x005f9569
void tMetaClientChatCtlrC::fn_005f9569( const std::string& text )
{
	tOptex::tGuard guard( &field_16c );

	if( field_88 )
	{
		std::string message;
		int channel;
		fn_005f9d8c( text, &message, &channel );
		fn_005fa004( message, channel );
		fn_005fa076( message, channel );
	}

	guard.Leave();
}

// MATCH-ONLY: the casts name 0x005f93c4 and 0x005f9a21 by the class they are claimed on.
// FUNCTION: STARFLEETOP 0x005f9602
void tMetaClientChatCtlrC::fn_005f9602( const std::string& name )
{
	tOptex::tGuard guard( &field_16c );

	if( name != ( (fn_005fa6cb_owner*)this )->fn_005f93c4( field_dc ) )
	{
		( (fn_005fa6cb_owner*)this )->fn_005f9a21( field_cc );
		field_cc = name;
	}

	guard.Leave();
}

// MATCH-ONLY: the casts name 0x005f935d and 0x005f9f9b by the class they are claimed on.
// HYPOTHESIS: the members are tTimers and the callbacks they signal, as the constructor stores them.
// FUNCTION: STARFLEETOP 0x005f969a
void tMetaClientChatCtlrC::fn_005f969a()
{
	tOptex::tGuard guard( &field_16c );

	if( fn_005f97fd() )
	{
		( (tTimer*)field_180 )->StartTimer( 300, 300, (tTimer::iTimerCallback*)field_184, 0 );
		( (tTimer*)field_188 )->StartTimer( 60000, 60000, (tTimer::iTimerCallback*)field_18c, 0 );
	}
	else
	{
		std::string message( "Chat unavailable; please try again later." );
		( (fn_005fa6cb_owner*)this )->fn_005f9f9b( message, ( (fn_005fa6cb_owner*)this )->fn_005f935d( 0x3f2 ) );
	}
}

// FUNCTION: STARFLEETOP 0x005f9767
void fn_005fa6cb_owner::fn_005f9767()
{
	tOptex::tGuard guard( &m_16c );

	fn_005f9933( *(std::string*)( pad00 + 0xbc ) );
}

// FUNCTION: STARFLEETOP 0x005f97b2
void fn_005fa6cb_owner::fn_005f97b2()
{
	tOptex::tGuard guard( &m_16c );

	fn_005f9933( m_dc );
}

// Connects to the chat server; the answer is whether there is a connection.
// MATCH-ONLY: the server description's getters and the pointer's operator* are folded with other
// classes'; the casts reach them, and 0x005f908d, under the names they are claimed with.
// FUNCTION: STARFLEETOP 0x005f97fd
bool tMetaClientChatCtlrC::fn_005f97fd()
{
	tOptex::tGuard guard( &field_16c );

	fn_005f97fd_callbacks callbacks;
	memset( &callbacks, 0, sizeof( callbacks ) );
	callbacks.m_08 = fn_005fae90;
	callbacks.m_10 = this;

	field_88 = (void*)fn_006c2710( ( (const std::string*)( (c_00427db2*)&field_8 )->fn_0055e60f() )->c_str(),
		fn_005c7fb7( (tCurrentTime*)&field_8 ),
		( (fn_005fa6cb_owner*)this )->fn_005f908d( field_ec ).c_str(),
		( (fn_0042a480_object&)*(tAccessPointer< int, int >&)gObject_0092deb4->fn_004d16b2() ).FUN_0042a99a().c_str(),
		field_ec.c_str(),
		&callbacks, fn_005faebb, fn_005faea9, this, 1 );

	if( field_88 != NULL )
	{
		return true;
	}
	return false;
}

// HYPOTHESIS: the word at +0x88 is the connection and +0x8c the channel callbacks, as
// tMetaClientChatCtlrC has them.
// FUNCTION: STARFLEETOP 0x005f9933
void fn_005fa6cb_owner::fn_005f9933( const std::string & a1 )
{
	tOptex::tGuard guard( &m_16c );

	if( *(void**)( pad00 + 0x88 ) == NULL )
	{
		return;
	}

	if( fn_005f916d( a1 ) )
	{
		std::string channel = fn_005f93c4( a1 );
		fn_006c2890( *(void**)( pad00 + 0x88 ), channel.c_str(), 0,
			(fn_005f8066_callbacks*)( pad00 + 0x8c ), fn_005faf4d, this, 0 );
	}
	else
	{
		std::string message( "You do not have permission to enter the specified group." );
		fn_005f9f9b( message, fn_005f935d( 0x3f2 ) );
	}
}

// FUNCTION: STARFLEETOP 0x005f9a21
void fn_005fa6cb_owner::fn_005f9a21( const std::string & a1 )
{
	tOptex::tGuard guard( &m_16c );

	void* connection = *(void**)( pad00 + 0x88 );
	if( connection != NULL && !a1.empty() )
	{
		fn_006c2910( connection, a1.c_str(), "" );
	}
}

// HYPOTHESIS: the range 0x005fb9d1 and 0x005fba36 take is made from the whole vector by an inline
// constructor: the callback, the later argument, is made before the vector's ends are read.
template< typename tnElement >
struct fn_005f9a6d_range
	: public std::pair< const tnElement*, const tnElement* >
{
	fn_005f9a6d_range( const std::vector< tnElement >& elements )
		: std::pair< const tnElement*, const tnElement* >( elements.begin(), elements.end() )
	{}
};

// MATCH-ONLY: here and in the two functions below, the casts name 0x005f935d and 0x005f9f9b by the
// class they are claimed on.
// FUNCTION: STARFLEETOP 0x005f9a6d
void tMetaClientChatCtlrC::fn_005f9a6d()
{
	( (fn_005fa6cb_owner*)this )->fn_005f9f9b( std::string( "Available channels ( * == current channel ): " ), ( (fn_005fa6cb_owner*)this )->fn_005f935d( 0x3ef ) );

	FUN_005fb9d1( fn_005f9a6d_range< tChatChannel >( field_58 ), CreateCallback( this, &tMetaClientChatCtlrC::fn_005f9bed ) );
}

// HYPOTHESIS: the map at +0x128 holds a vector of strings under each number, not a string: the
// words at +0x14 and +0x18 of a node are handed on as the ends of a range of strings.
typedef std::map< int, std::vector< std::string > > fn_005f9b09_map;

// Prints the strings of every command but 0x3e8.
// MATCH-ONLY: the cast names the iterator's folded increment (0x0052aad3) by its claim.
// FUNCTION: STARFLEETOP 0x005f9b09
void tMetaClientChatCtlrC::fn_005f9b09()
{
	( (fn_005fa6cb_owner*)this )->fn_005f9f9b( std::string( "Available commands: " ), ( (fn_005fa6cb_owner*)this )->fn_005f935d( 0x3f0 ) );

	for( fn_005f9b09_map::const_iterator it = ( (fn_005f9b09_map*)&field_128 )->begin(); it != ( (fn_005f9b09_map*)&field_128 )->end(); ( (fn_0052aad3_Iterator&)it ).fn_0052aad3() )
	{
		if( ( *it ).first == 0x3e8 )
		{
			continue;
		}
		FUN_005fba36( fn_005f9a6d_range< std::string >( ( *it ).second ), CreateCallback( this, &tMetaClientChatCtlrC::fn_005f9bdc ) );
	}
}

// Prints one string of the command list.
// FUNCTION: STARFLEETOP 0x005f9bdc
void tMetaClientChatCtlrC::fn_005f9bdc( const std::string& text )
{
	( (fn_005fa6cb_owner*)this )->fn_005f9f9b( text, 0x202020 );
}

// Prints one channel's name, marked when it is the current one; the client's own is left out.
// MATCH-ONLY: the casts name the channel's folded getters by the classes they are claimed on.
// FUNCTION: STARFLEETOP 0x005f9bed
void tMetaClientChatCtlrC::fn_005f9bed( const tChatChannel& channel )
{
	if( *(const std::string*)( (c_00427db2*)&channel )->fn_0055e60f() == "#" + field_dc )
	{
		return;
	}

	std::stringstream stream;
	if( ( (fn_005c8eb0_owner*)&channel )->fn_005c8eb0() == field_cc )
	{
		stream << "( * ) ";
	}
	else
	{
		stream << "(   ) ";
	}
	fn_00404e8a( stream, *(const std::string*)( (c_00427db2*)&channel )->fn_0055e60f() );
	( (fn_005fa6cb_owner*)this )->fn_005f9f9b( fn_005c8caf( stream.str(), std::string( "#" ) ), ( (fn_005fa6cb_owner*)this )->fn_005f935d( 0x3ef ) );
}

// Splits the text typed into the command it starts with and the rest; plain text is 0x3eb.
// HYPOTHESIS: the strings under 0x3e8 are the characters that open a command.
// MATCH-ONLY: the cast names the iterator's folded increment (0x0052aad3) by its claim.
// FUNCTION: STARFLEETOP 0x005f9d8c
void tMetaClientChatCtlrC::fn_005f9d8c( const std::string& text, std::string* message, int* channel )
{
	tOptex::tGuard guard( &field_16c );

	*channel = 0x3eb;
	*message = text;

	if( text.empty() )
	{
		return;
	}

	const std::string* found = FUN_005fba75( fn_005f9a6d_range< std::string >( ( *(fn_005f9b09_map*)&field_128 )[0x3e8] ), text.substr( 0, 1 ) );
	if( found != ( *(fn_005f9b09_map*)&field_128 )[0x3e8].end() )
	{
		for( fn_005f9b09_map::const_iterator it = ( (fn_005f9b09_map*)&field_128 )->begin(); it != ( (fn_005f9b09_map*)&field_128 )->end(); ( (fn_0052aad3_Iterator&)it ).fn_0052aad3() )
		{
			if( ( *it ).first != 0x3e8 && fn_005f9ea5( ( *it ).first, text, message, channel ) )
			{
				break;
			}
		}
	}
}

// MATCH-ONLY: the cast names the string's find (0x00403d05) by its claim.
// FUNCTION: STARFLEETOP 0x005f9ea5
bool tMetaClientChatCtlrC::fn_005f9ea5( int command, const std::string& text, std::string* message, int* channel )
{
	tOptex::tGuard guard( &field_16c );

	fn_005f9b09_map& commands = *(fn_005f9b09_map*)&field_128;
	for( const std::string* it = commands[command].begin(); it != commands[command].end(); ++it )
	{
		if( ( (const fn_00403d05_String&)text ).fn_00403d05( it->c_str(), 0, it->size() ) != std::string::npos )
		{
			*channel = command;
			*message = text.substr( text.size() - 1 < it->size() + 1 ? text.size() - 1 : it->size() + 1 );
			return true;
		}
	}
	return false;
}

// FUNCTION: STARFLEETOP 0x005f9f9b
void fn_005fa6cb_owner::fn_005f9f9b( const std::string & a1, int a2 )
{
	tOptex::tGuard guard( &m_16c );

	fn_005f72ab()->FUN_005f755c( fn_0055fe12_value( a1, a2 ) );
}
