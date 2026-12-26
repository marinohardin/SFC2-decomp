// Unit:      unsorted/fn_005F9000.cpp
// Functions: 0x005f908d to 0x005f9f9b, 22 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)

#include <map>
#include <string.h>
#include "Common/Crypto/CRC32.h"
#include "Common/Thread/Optex.h"
#include "Common/Thread/SingleAccessWrapper.h"
#include "Common/Timer/Timer.h"
#include "unsorted/fn_005fa6cb_owner.h"
#include "unsorted/nChat__tServerInfo.h"
#include "unsorted/c_00546027.h"
#include "unsorted/fn_00403d05_String.h"
#include "unsorted/fn_0042a480_object.h"
#include "unsorted/fn_0055fe12_value.h"
#include "unsorted/fn_005f745f_object.h"
#include "unsorted/tAccessPointer_0060422e.h"
#include "unsorted/tMetaClientChatCtlrC.h"
#include "unsorted/tObject_0092deb4.h"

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

// HYPOTHESIS: a CRC of a name, as 0x005ca1ab's; no this pointer is read, so a free __stdcall
// function.
// FUNCTION: STARFLEETOP 0x005f90e9
unsigned long __stdcall fn_005f90e9( const std::string& name )
{
	char* buffer = new char[name.size()];
	strncpy( buffer, name.c_str(), name.size() );
	tCRC32 crc;
	unsigned long result = crc.UpdateCRC( tCRC32::kDefaultSeed, buffer, name.size() );
	delete[] buffer;
	return result;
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

// FUNCTION: STARFLEETOP 0x005f9f9b
void fn_005fa6cb_owner::fn_005f9f9b( const std::string & a1, int a2 )
{
	tOptex::tGuard guard( &m_16c );

	fn_005f72ab()->FUN_005f755c( fn_0055fe12_value( a1, a2 ) );
}
