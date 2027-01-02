// Unit:      unsorted/fn_005FA000.cpp
// Functions: 0x005fa004 to 0x005fafd2, 31 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)
#define XSTRING_OUT_OF_LINE_COPY_BUFFER	// MATCH-ONLY: _Copy of basic_string is called, never emitted here
#include "unsorted/fn_00402fe2_sstream.h"
#include <string>
#include <vector>
// MATCH-ONLY: the appends, written as the units that claim them write them (0x00406003, 0x0040ed42).
#include "unsorted/fn_00406003_append.h"

// MATCH-ONLY: the exe's operator+ of two strings (0x00461358) is claimed in unsorted/fn_00461000.cpp;
// declared as the plain function, so that this unit calls it and emits no copy.
namespace std
{
string operator+( const string& _L, const string& _R );
}

#include "Common/Thread/Optex.h"
#include "unsorted/tBattles.h"
#include "unsorted/tEntityControlShip.h"
#include "unsorted/fn_005f745f_object.h"
#include "unsorted/fn_005fa6cb_owner.h"
#include "unsorted/tMetaClientChatCtlrC.h"

inline tOptex::tGuard::~tGuard()
{
	if( fNeedToLeave )
	{
		fOptex->Leave();
	}
}

// MATCH-ONLY: inline in the SDK; Optex.h declares it only. Its out-of-line copy (0x004297fa) is
// claimed in unsorted/tClientCharacter.cpp. The original sets no unwind state before the guard's
// release in 0x005fa2d7, so the compiler knew Leave cannot throw; here that takes the throw().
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

// The assignment of this vector (0x0055d344) is in unsorted/fn_0055D344.cpp.
#include "unsorted/fn_0055d86e_elem.h"

template<> std::vector< fn_0055d86e_elem >& std::vector< fn_0055d86e_elem >::operator=( const std::vector< fn_0055d86e_elem >& _X );

#include "unsorted/fn_005fa55e_owner.h"











// HYPOTHESIS: the C library calls that send a chat message; 0x006c2950 is declared as
// unsorted/fn_005CA000.cpp declares it, 0x006c2a20 follows its pushes.
extern "C" void fn_006c2950( int32 chat, const char* channel, const char* message, int a4 );
extern "C" void fn_006c2a20( int32 chat, const char* name, const char* message, int a4 );

fn_005f745f_object* fn_005f72ab();
std::string fn_005d11f8( const std::string& text );

// The library's string::find_first_of (0x0042d2ac) is in unsorted/fn_0042D000.cpp.
template<> std::string::size_type std::string::find_first_of( const char* _S, size_type _P, size_type _N ) const;

// The exe's operator+( const char *, const string & ) is the plain function fn_0057A000.cpp
// defines at 0x0057aa2e; declared here so this unit calls it instead of the library's template.
namespace std {
string operator+( const char* _L, const string& _R );
}

// The string inserter (unsorted/fn_00404000.cpp) and str() (unsorted/fn_0042D000.cpp).
std::ostream& __cdecl fn_00404e8a( std::ostream& os, const std::string& str );
template<> std::string std::stringstream::str() const;

// FUNCTION: STARFLEETOP 0x005fa004
void tMetaClientChatCtlrC::fn_005fa004( const std::string& message, int channel )
{
	field_16c.Enter();

	if( !field_88 )
	{
		field_16c.Leave();
		return;
	}

	int type;
	switch( channel )
	{
	case 0x3e9:
		type = 1;
		break;
	case 0x3eb:
		type = 0;
		break;
	default:
		goto leave;
	}

	fn_006c2950( (int32)field_88, field_cc.c_str(), message.c_str(), type );

leave:
	field_16c.Leave();
}

// Carries out the command 0x005f9d8c found in the text typed.
// MATCH-ONLY: the casts name 0x005f9933 and 0x005f9a21 by the class they are claimed on.
// FUNCTION: STARFLEETOP 0x005fa076
void tMetaClientChatCtlrC::fn_005fa076( const std::string& message, int channel )
{
	tOptex::tGuard guard( &field_16c );

	switch( channel )
	{
	case 0x3ea:
		fn_005fa2d7( message );
		break;
	case 0x3ec:
		( (fn_005fa6cb_owner*)this )->fn_005f9933( message );
		break;
	case 0x3ed:
		( (fn_005fa6cb_owner*)this )->fn_005f9a21( message );
		break;
	case 0x3ee:
		fn_005fa649( !field_fc );
		break;
	case 0x3ef:
		fn_005f9a6d();
		break;
	case 0x3f0:
		fn_005f9b09();
		break;
	}

	guard.Leave();
}

// HYPOTHESIS: sends the text to the client's own channel; what the last argument, 2, selects is
// not known.
// MATCH-ONLY: here and in the two functions below, the casts name the members by the class they
// are claimed on.
// FUNCTION: STARFLEETOP 0x005fa117
void tMetaClientChatCtlrC::fn_005fa117( const std::string& text )
{
	tOptex::tGuard guard( &field_16c );

	if( field_88 )
	{
		fn_006c2950( (int32)field_88, ( (fn_005fa6cb_owner*)this )->fn_005fa6cb().c_str(), text.c_str(), 2 );
	}

	guard.Leave();
}

// Queues a player's AFK state, and tells the client when the player is itself.
// FUNCTION: STARFLEETOP 0x005fa1a4
void tMetaClientChatCtlrC::fn_005fa1a4( bool value, const std::string& name )
{
	std::string player = ( (fn_005fa6cb_owner*)this )->fn_005f90ae( name );
	int state = 0;

	if( value )
	{
		state = 2;
		if( player == field_ec )
		{
			( (fn_005fa6cb_owner*)this )->fn_005f9f9b( std::string( "You are now AFK ( Away From Keyboard )" ), 0x202020 );
		}
	}
	else
	{
		if( player == field_ec )
		{
			( (fn_005fa6cb_owner*)this )->fn_005f9f9b( std::string( "You are no longer AFK ( Away From Keyboard )" ), 0x202020 );
		}
	}

	fn_005f72ab()->FUN_005f745f( fn_005f74a6_entry( player, state, 3 ) );
}

// Sends a private message: the text is the player's name, a space and what to tell the player.
// FUNCTION: STARFLEETOP 0x005fa2d7
void tMetaClientChatCtlrC::fn_005fa2d7( const std::string& message )
{
	tOptex::tGuard guard( &field_16c );

	if( !field_88 )
	{
		return;
	}

	std::string name;
	std::string::size_type end = message.find_first_of( " ", 1 );
	if( end == std::string::npos )
	{
		return;
	}

	name = message.substr( 0, end );
	std::string text = message.substr( end );

	if( fn_005d11f8( name ) == fn_005d11f8( field_ec ) )
	{
		( (fn_005fa6cb_owner*)this )->fn_005f9f9b( std::string( "You can't talk to yourself" ), ( (fn_005fa6cb_owner*)this )->fn_005f935d( 0x3f2 ) );
	}
	else
	{
		std::string player = ( (fn_005fa6cb_owner*)this )->fn_005f908d( name );
		fn_006c2a20( (int32)field_88, player.c_str(), text.c_str(), 0 );
		( (fn_005fa6cb_owner*)this )->fn_005f9f9b( "You tell " + name + ": " + text, ( (fn_005fa6cb_owner*)this )->fn_005f935d( 0x3eb ) );
	}
}

// FUNCTION: STARFLEETOP 0x005fa530
void tMetaClientChatCtlrC::fn_005fa530( const std::string& name )
{
	if( field_88 )
	{
		fn_006c2a20( (int32)field_88, name.c_str(), "I'm sorry, but I'm AFK (Away From Keyboard) right now.", 0 );
	}
}

// FUNCTION: STARFLEETOP 0x005fa55e
void fn_005fa55e_owner::fn_005fa55e( const std::vector< fn_0055d86e_elem >& value )
{
	tOptex::tGuard guard( &m_16c );

	m_58 = value;

	guard.Leave();
}











// Claimed in unsorted/fn_0053F000.cpp (0x0053f34e).
template<> std::ostream& std::ostream::operator<<( unsigned long _X );

// Stores a name, and the text of its checksum behind it.
// FUNCTION: STARFLEETOP 0x005fa5a8
void tMetaClientChatCtlrC::fn_005fa5a8( const std::string& name )
{
	field_68 = name;

	std::stringstream stream;

	stream << fn_005f90e9( field_68 );
	field_78 = stream.str();
}

// FUNCTION: STARFLEETOP 0x005fa649
void tMetaClientChatCtlrC::fn_005fa649( bool value )
{
	field_fc = value;

	std::string text;
	if( field_fc )
	{
		text = field_13c;
	}
	else
	{
		text = field_14c;
	}

	fn_005fa117( text );
}

#include "unsorted/fn_005fa6c4_owner.h"
// The class is in unsorted/fn_005fa6c4_owner.h; empty lines keep the line numbers.








// FUNCTION: STARFLEETOP 0x005fa6c4
char fn_005fa6c4_owner::fn_005fa6c4()
{
	return m_fc;
}

#include "unsorted/fn_005fa6cb_owner.h"










// FUNCTION: STARFLEETOP 0x005fa6cb
std::string fn_005fa6cb_owner::fn_005fa6cb()
{
	return fn_005f93c4(m_dc);
}

// HYPOTHESIS: the owner and the callees are unknown; the shape is the only evidence.
class fn_005fa6e9_owner
{
public:
	int * fn_005fa6e9();

	char	pad00[0x13c];
	int	m_13c;
};

// FUNCTION: STARFLEETOP 0x005fa6e9
int * fn_005fa6e9_owner::fn_005fa6e9()
{
	return &m_13c;
}

int fn_006c2840(int a1);

#include "unsorted/fn_005fa6f0_owner.h"












// FUNCTION: STARFLEETOP 0x005fa6f0
void fn_005fa6f0_owner::fn_005fa6f0(int a1)
{
	m_16c.Enter();
	fn_006c2840(m_88);
	m_16c.Leave();
}

// FUNCTION: STARFLEETOP 0x005fa719
void tMetaClientChatCtlrC::fn_005fa719( int32u context )
{
	tOptex::tGuard guard( &field_16c );

	fn_005fa117( field_15c );

	guard.Leave();
}

// HYPOTHESIS: the class is tMetaClientChatCtlrC, by the members it calls; the claimed caller
// 0x005fae90 has this name in its symbol.
class fn_005fa766_owner
{
public:
	void fn_005fa766(int a1, int a2, int a3, int a4);
};

// Prints a private message, and answers it when the client is AFK.
// HYPOTHESIS: a2 is the sender's name and a3 the message, both C strings.
// MATCH-ONLY: here and in the function below, the casts name the members by the classes they are
// claimed on.
// FUNCTION: STARFLEETOP 0x005fa766
void fn_005fa766_owner::fn_005fa766(int a1, int a2, int a3, int a4)
{
	std::stringstream stream;
	std::string player = ( (fn_005fa6cb_owner*)this )->fn_005f90ae( std::string( (const char*)a2 ) );
	fn_00404e8a( stream, player ) << " tells you: " << (const char*)a3;
	( (fn_005fa6cb_owner*)this )->fn_005f9f9b( stream.str(), ( (fn_005fa6cb_owner*)this )->fn_005f935d( 0x3ea ) );

	if( ( (fn_005fa6c4_owner*)this )->fn_005fa6c4() )
	{
		( (tMetaClientChatCtlrC*)this )->fn_005fa530( std::string( (const char*)a2 ) );
	}
}

// HYPOTHESIS: the class is tMetaClientChatCtlrC, by the members it calls; the claimed caller
// 0x005faea9 has this name in its symbol.
class fn_005fa8b1_owner
{
public:
	void fn_005fa8b1(int a1, int a2);
};

// Tells the player whether the connection to the chat server was made, which a2 says.
// FUNCTION: STARFLEETOP 0x005fa8b1
void fn_005fa8b1_owner::fn_005fa8b1(int a1, int a2)
{
	if( a2 )
	{
		( (fn_005fa6cb_owner*)this )->fn_005f9f9b( std::string( "Welcome to the universe of Star Fleet Command!" ), ( (fn_005fa6cb_owner*)this )->fn_005f935d( 0x3f3 ) );
	}
	else
	{
		( (fn_005fa6cb_owner*)this )->fn_005f9f9b( std::string( "Could not connect to chat system, please try again later" ), 0xc8 );
	}
}

#include <stdlib.h>
#include "unsorted/fn_004067db_String.h"
#include "unsorted/fn_005430ad_owner.h"

// HYPOTHESIS: a C library call that changes a chat connection's nick, declared as
// unsorted/fn_005CA000.cpp declares it.
extern "C" void fn_006c2750( int chat, const char* nick );

// HYPOTHESIS: the number put behind a nick that is in use.
extern int g_00c39a0c;

// The library's operator==( const char*, const string& ) (0x005cacee) is in unsorted/fn_005CA000.cpp.
namespace std
{
bool __cdecl operator==(const char* _L, const string& _R);
}

// Tries a nick that is in use again with a number behind it, and tells the player.
// FUNCTION: STARFLEETOP 0x005fa96e
void tMetaClientChatCtlrC::fn_005fa96e( int chat, int a2, const char* nick )
{
	std::string name( nick );
	char buffer[128];
	name += std::string( _itoa( g_00c39a0c++, buffer, 10 ) );
	fn_006c2750( chat, name.c_str() );

	std::stringstream stream;
	fn_00404e8a( stream << "Chat handle in use;  your handle is now: ", name );
	( (fn_005fa6cb_owner*)this )->fn_005f9f9b( stream.str(), 0x202020 );
}

// HYPOTHESIS: the class is tMetaClientChatCtlrC, by the members it calls; the claimed caller
// 0x005faed1 has this name in its symbol.
class fn_005faabe_owner
{
public:
	void fn_005faabe(int a1, int a2, int a3, int a4, int a5);
};

// Prints a channel's message; one of type 2 on the client's own channel is a command that sets or
// clears the sender's AFK state.
// HYPOTHESIS: a2 is the channel's name, a3 the sender's and a4 the message, all C strings.
// MATCH-ONLY: the casts name the members by the classes they are claimed on.
// FUNCTION: STARFLEETOP 0x005faabe
void fn_005faabe_owner::fn_005faabe(int a1, int a2, int a3, int a4, int a5)
{
	std::stringstream stream;
	std::string player = ( (fn_005fa6cb_owner*)this )->fn_005f90ae( std::string( (const char*)a3 ) );

	switch( a5 )
	{
	default:
		fn_00404e8a( stream, player ) << "* " <<(const char*)a4;
		break;
	case 2:
		if( ( (const fn_004067db_String&)( (fn_005fa6cb_owner*)this )->fn_005fa6cb() ).fn_005bd3b9( (const char*)a2 ) == 0 )
		{
			if( (const char*)a4 == *(const std::string*)( (fn_005fa6e9_owner*)this )->fn_005fa6e9() )
			{
				( (tMetaClientChatCtlrC*)this )->fn_005fa1a4( true, std::string( (const char*)a3 ) );
			}
			else if( (const char*)a4 == *(const std::string*)( (fn_005430ad_owner*)this )->fn_005434d6() )
			{
				( (tMetaClientChatCtlrC*)this )->fn_005fa1a4( false, std::string( (const char*)a3 ) );
			}
			else if( (const char*)a4 == *(const std::string*)( (char*)this + 0x15c ) )
			{
			}
		}
		break;
	case 1:
		fn_00404e8a( stream, player ) << " " << (const char*)a4;
		break;
	case 0:
		fn_00404e8a( stream, player ) << ": " << (const char*)a4;
		break;
	}

	if( stream.str().size() != 0 )
	{
		( (fn_005fa6cb_owner*)this )->fn_005f9f9b( stream.str(), ( (fn_005fa6cb_owner*)this )->fn_005f935d( 0x3f1 ) );
	}
}

// HYPOTHESIS: three stack arguments popped by the callee; a member that ignores its object would compile the same.
// FUNCTION: STARFLEETOP 0x005fad0d
void __stdcall fn_005fad0d(int, int, int)
{
}

// HYPOTHESIS: six stack arguments popped by the callee; types unknown.
// FUNCTION: STARFLEETOP 0x005fad10
void __stdcall fn_005fad10(int, int, int, int, int, int)
{
}

// HYPOTHESIS: the class is tMetaClientChatCtlrC, by the members it calls; the claimed caller
// 0x005faf4d has this name in its symbol.
class fn_005fad13_owner
{
public:
	void fn_005fad13(int a1, int a2, int a3);
};

// Tells the player whether the channel was joined, which a2 says, and keeps its name.
// HYPOTHESIS: a3 is the channel's name, a C string.
// MATCH-ONLY: the casts name the members by the classes they are claimed on.
// FUNCTION: STARFLEETOP 0x005fad13
void fn_005fad13_owner::fn_005fad13(int a1, int a2, int a3)
{
	if( a2 )
	{
		std::stringstream stream;
		stream << "Communications channel: " << (const char*)a3 << " joined";
		( (fn_005fa6cb_owner*)this )->fn_005f9f9b( stream.str(), ( (fn_005fa6cb_owner*)this )->fn_005f935d( 0x3f3 ) );
		( (tMetaClientChatCtlrC*)this )->fn_005f9602( std::string( (const char*)a3 ) );
	}
	else
	{
		std::stringstream stream;
		stream << "Failed to join Communications channel: " << (const char*)a3;
		( (fn_005fa6cb_owner*)this )->fn_005f9f9b( stream.str(), ( (fn_005fa6cb_owner*)this )->fn_005f935d( 0x3f2 ) );
	}
}

// FUNCTION: STARFLEETOP 0x005fae90
void fn_005fae90(int a1, int a2, int a3, int a4, fn_005fa766_owner * a5)
{
	a5->fn_005fa766(a1, a2, a3, a4);
}

// FUNCTION: STARFLEETOP 0x005faea9
void fn_005faea9(int a1, int a2, fn_005fa8b1_owner * a3)
{
	a3->fn_005fa8b1(a1, a2);
}

// HYPOTHESIS: the word the chat library hands back is the controller, which 0x005f97fd passes.
// FUNCTION: STARFLEETOP 0x005faebb
void fn_005faebb( int chat, int a2, const char* nick, void* param )
{
	( (tMetaClientChatCtlrC*)param )->fn_005fa96e( chat, a2, nick );
}

// FUNCTION: STARFLEETOP 0x005faed1
void fn_005faed1(int a1, int a2, int a3, int a4, int a5, fn_005faabe_owner * a6)
{
	a6->fn_005faabe(a1, a2, a3, a4, a5);
}

// HYPOTHESIS: the original passes a4 as the object of 0x005fad0d (thiscall); that callee's class is unknown, so it is called as claimed.
// FUNCTION: STARFLEETOP 0x005faeed
void fn_005faeed(int a1, int a2, int a3, int a4)
{
	// MATCH-ONLY: the receiver is in ecx and each word stays on the stack.
	struct Word { int value; };
	typedef void (__fastcall *Callback)(int, Word, Word, Word);
	Word w1 = { a1 };
	Word w2 = { a2 };
	Word w3 = { a3 };
	((Callback)fn_005fad0d)(a4, w1, w2, w3);
}

// HYPOTHESIS: the original passes a7 as the object of 0x005fad10 (thiscall); that callee's class is unknown, so it is called as claimed.
// FUNCTION: STARFLEETOP 0x005faf03
void fn_005faf03(int a1, int a2, int a3, int a4, int a5, int a6, int a7)
{
	// MATCH-ONLY: the receiver is in ecx and each word stays on the stack.
	struct Word { int value; };
	typedef void (__fastcall *Callback)(int, Word, Word, Word, Word, Word, Word);
	Word w1 = { a1 };
	Word w2 = { a2 };
	Word w3 = { a3 };
	Word w4 = { a4 };
	Word w5 = { a5 };
	Word w6 = { a6 };
	((Callback)fn_005fad10)(a7, w1, w2, w3, w4, w5, w6);
}

// HYPOTHESIS: 0x0054814e is a three-byte body the linker shares; only its symbol and two arguments are known.
// FUNCTION: STARFLEETOP 0x005faf22
void fn_005faf22(std::stringstream * a1, bool a2, tBattles * a3)
{
	a3->tBattles::SQLFillUpdateStream(a1, a2);
}

// FUNCTION: STARFLEETOP 0x005faf34
void fn_005faf34(int a1, int a2, int a3, int a4, tEntityControlShip * a5)
{
	a5->tEntityControlShip::fn_004177c8(a1, a2, a3, a4);
}

// FUNCTION: STARFLEETOP 0x005faf4d
void fn_005faf4d(int a1, int a2, int a3, fn_005fad13_owner * a4)
{
	a4->fn_005fad13(a1, a2, a3);
}

#include <map>

#include "unsorted/fn_005fb14e_tree.h"
#include "unsorted/fn_005fb71d_insert.h"

#include "unsorted/fn_005faf63_map.h"











// FUNCTION: STARFLEETOP 0x005faf63
int& fn_005faf63_map::fn_005faf63(const std::string& key)
{
	tTree::_Pairib r = m_0x00.insert(tTree::value_type(key, 0));
	return (*r.first).second;
}

// The game's out-of-line copy of the library's tree destructor for the tree of 0x005fb14e.
// FUNCTION: STARFLEETOP 0x005fafd2
template<> std::_Tree<std::string, std::pair<const std::string, int>, std::map<std::string, int>::_Kfn, std::less<std::string>, std::allocator<int> >::~_Tree()
{
	erase( begin(), end() );
	_Freenode( _Head );
	_Head = 0, _Size = 0;
	_Freenode( _Nil );
	_Nil = 0;
}

// MATCH-ONLY: never called; makes VC6 emit the destructor above out of line.
typedef std::map<std::string, int>::_Imp fn_005fafd2_type;
#pragma inline_depth(0)
void fn_005fafd2_use( fn_005fafd2_type* tree )
{
	tree->fn_005fafd2_type::~fn_005fafd2_type();
}
#pragma inline_depth()
