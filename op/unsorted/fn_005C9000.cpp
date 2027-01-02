// Unit:      unsorted/fn_005C9000.cpp
// Functions: 0x005c946c to 0x005c9ea3, 17 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)
#define TCHATCHANNEL_DESTRUCTOR	// MATCH-ONLY: the destructor is the copy of 0x0055d636
#define XSTRING_OUT_OF_LINE_COPY_BUFFER	// MATCH-ONLY: _Copy of basic_string is called, never emitted here
#include "Common/Thread/Optex.h"
#include <vector>
#include "Common/Thread/SingleAccessWrapper.h"
#include "Common/Log/LogStream.h"
#include "unsorted/tChatChannel.h"
#include "unsorted/fn_00571a58_owner.h"
#include "unsorted/fn_005ca6ed_map.h"
#include "unsorted/nChat__tChannelSeed.h"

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

#include "unsorted/fn_005c94c0_owner.h"









#include "unsorted/fn_005c9767_owner.h"

// FUNCTION: STARFLEETOP 0x005c946c
tAccessPointer< std::vector< int >, tSingleAccessWrapper< std::vector< int > > > fn_005c9767_owner::fn_005c946c()
{
	tOptex::tGuard guard( &m_14c );
	return ( (tSingleAccessWrapper< std::vector< int > > &)m_134 ).Lock();
}

// FUNCTION: STARFLEETOP 0x005c94c0
int * fn_005c94c0_owner::fn_005c94c0()
{
	return &m_120;
}

#include "unsorted/fn_005c94c7_owner.h"











// FUNCTION: STARFLEETOP 0x005c94c7
char * fn_005c94c7_owner::fn_005c94c7()
{
	tOptex::tGuard guard( &m_14c );
	return &m_2c;
}

#include "unsorted/fn_005c94e7_owner.h"











// FUNCTION: STARFLEETOP 0x005c94e7
char * fn_005c94e7_owner::fn_005c94e7()
{
	tOptex::tGuard guard( &m_14c );
	return &m_7c;
}

#include "unsorted/fn_005c9507_owner.h"











// FUNCTION: STARFLEETOP 0x005c9507
char * fn_005c9507_owner::fn_005c9507()
{
	tOptex::tGuard guard( &m_14c );
	return &m_cc;
}

#include "unsorted/fn_005c952a_owner.h"











// FUNCTION: STARFLEETOP 0x005c952a
char * fn_005c952a_owner::fn_005c952a()
{
	tOptex::tGuard guard( &m_14c );
	return &m_8;
}

#include "unsorted/fn_005c954a_owner.h"







































// FUNCTION: STARFLEETOP 0x005c954a
void fn_005c954a_owner::fn_005c954a()
{
	tOptex::tGuard guard( &m_14c );

	fn_005c9ea3();
	if( fn_005c9d83() )
	{
		m_164->vfunction1( 300, 300, m_168, 0 );
		m_16c->vfunction1( 60000, 60000, m_170, 0 );
	}
	else
	{
		nLog::error << "Server FAILED TO CONNECT to chat server" << nLog::report;
	}
}













#include "unsorted/fn_005c95e7_str.h"








// FUNCTION: STARFLEETOP 0x005c95e7
void fn_005c9767_owner::fn_005c95e7(const char * a1)
{
	tOptex::tGuard guard( &m_14c );
	fn_005c95e7_str table;
	std::string first( a1 );
	std::string second( a1 );
	fn_005c9701( table.fn_0042d171( second ), table.fn_0042d1de( first ) );
}

// FUNCTION: STARFLEETOP 0x005c9701
void fn_005c9767_owner::fn_005c9701(const std::string & a1, const std::string & a2)
{
	tOptex::tGuard guard( &m_14c );
	fn_005c9767( tChatChannel( a1, a2 ) );
}

// The exe folds the wrappers' Lock (0x0042c709) and the pointers' operator* (0x00604259); the calls
// name the instances those are claimed as.
// FUNCTION: STARFLEETOP 0x005c9767
void fn_005c9767_owner::fn_005c9767(const tChatChannel & a1)
{
	tOptex::tGuard guard( &m_14c );
	( (std::vector< tChatChannel > &)*(tAccessPointer< int, int > &)( (tSingleAccessWrapper< std::vector< int > > &)m_134 ).Lock() ).push_back( a1 );
}

#include "unsorted/fn_005c97df_owner.h"















// FUNCTION: STARFLEETOP 0x005c97df
void fn_005c97df_owner::fn_005c97df(int a1)
{
	*m_120.fn_0055e1fd(a1) = false;
}

// HYPOTHESIS: the callee takes two strings and returns one; the owner is unknown, its +0x2c is a string and the optex at +0x14c guards the call.
std::string __cdecl fn_005c8caf( const std::string & a1, const std::string & a2 );

#include "unsorted/fn_005c97f4_owner.h"










// FUNCTION: STARFLEETOP 0x005c97f4
std::string fn_005c97f4_owner::fn_005c97f4( const std::string & a1 )
{
	tOptex::tGuard guard( &m_14c );
	return std::string( fn_005c8caf( "#" + a1 + m_2c, std::string( " " ) ) );
}

// HYPOTHESIS: the owner is unknown; the optex at +0x14c guards the access below.
#include "unsorted/fn_005c98fa_owner.h"









// FUNCTION: STARFLEETOP 0x005c98fa
int *fn_005c98fa_owner::fn_005c98fa()
{
	tOptex::tGuard guard( &m_14c );

	return &m_160;
}

#include "Common/Settings.h"
#include "unsorted/tChatCtlrS.h"

// HYPOTHESIS: fn_005d481f returns the server settings, fn_0040c868 the game's; names not known.
tSettings* fn_005d481f();
tSettings* fn_0040c868();

// FUNCTION: STARFLEETOP 0x005c991d
void tChatCtlrS::fn_005c991d()
{
	tOptex::tGuard guard( &m_14c );

	tSettings* serverSettings = fn_005d481f();
	std::vector< std::string > addresses;
	long port;
	std::string nickName;
	std::string name;
	std::string verboseName;
	serverSettings->GetList( "Chat/IRCServers/Address", &addresses, NULL );
	serverSettings->GetValue( "Chat/IRCServers/Port", &port );
	serverSettings->GetValue( "Chat/Server/NickName", &nickName );
	serverSettings->GetValue( "Chat/Server/Name", &name );
	serverSettings->GetValue( "Chat/Server/VerboseName", &verboseName );
	serverSettings->GetValue( "Chat/Server/NumChannelsPerNick", &m_0ec );
	m_07c.fn_005cb2ad( ( (fn_005c954a_owner*)this )->fn_005c9e21( addresses ), port, nickName, name, verboseName );

	tSettings* settings = fn_0040c868();
	settings->GetValue( "Chat/General/InitialGroup", &m_0cc );
	settings->GetList( "Chat/Race/Channels", &m_0dc, NULL );
	settings->GetValue( "Chat/Notices/AFKOn", &m_100 );
	settings->GetValue( "Chat/Notices/AFKOff", &m_110 );
	settings->GetValue( "Chat/General/SystemServicesGroup", &m_0f0 );
}

// FUNCTION: STARFLEETOP 0x005c9d83
bool fn_005c954a_owner::fn_005c9d83()
{
	tOptex::tGuard guard( &m_14c );

	long chat = fn_005ca0ea();
	int count = 0;
	for( std::vector< nChat::tChannelSeed * >::iterator it = m_1c.begin(); it != m_1c.end(); ++it )
	{
		if( ++count >= m_ec )
		{
			chat = fn_005ca0ea();
			count = 0;
		}
		if( chat == 0 )
		{
			return false;
		}
		( (fn_00571a58_owner &)( (fn_005ca6ed_map &)m_8 ).fn_005ca6ed( chat ) ).fn_00571a69( (int)it );
	}
	return true;
}

// HYPOTHESIS: a member of the class above, whose optex at +0x14c it locks.
// FUNCTION: STARFLEETOP 0x005c9e21
std::string fn_005c954a_owner::fn_005c9e21( const std::vector< std::string > & a1 )
{
	tOptex::tGuard guard( &m_14c );

	if( a1.size() != 0 )
	{
		return a1[0];
	}
	throw;
}

// FUNCTION: STARFLEETOP 0x005c9ea3
void fn_005c954a_owner::fn_005c9ea3()
{
	tOptex::tGuard guard( &m_14c );

	for( std::vector< std::string >::iterator it = m_dc.begin(); it != m_dc.end(); ++it )
	{
		AppendSeed( new nChat::tDecoratedChannelSeed( *it, m_2c ) );
	}
	AppendSeed( new nChat::tChannelSeed( "SystemBroadcast" ) );
	AppendSeed( new nChat::tDecoratedChannelSeed( "ServerBroadcast", m_2c ) );
	AppendSeed( new nChat::tDecoratedChannelSeed( m_cc, m_2c ) );
}
